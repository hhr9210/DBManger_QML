#include "sqlmodel.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QUrl>
#include <QVariantMap>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStringConverter>
#include <QTextStream>
#include <QtMath>


SqlModel::SqlModel(QObject *parent) : QSqlQueryModel(parent) {
    generateRoleNames();
}

void SqlModel::updateTable(const QString &tableName) {
    setLastError(QString());
    setLastInfo(QString());

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return;
    }
    setDatabaseOpen(true);

    setCurrentTable(tableName);
    m_offset = 0;
    m_pendingUpdatesByRowId.clear();
    m_pendingDeletesByRowId.clear();
    m_pendingInserts.clear();
    setHasPendingChanges(false);

    ensureTotalRowCount();
    refreshPage();

    if (m_currentTable.isEmpty()) return;
}



bool SqlModel::loadDatabase(const QString &filePath) {
    setLastError(QString());
    setLastInfo(QString());

    // 1. 处理 QML 传过来的路径（去掉 file:/// 前缀）
    QString localPath = QUrl(filePath).toLocalFile();
    if (localPath.isEmpty()) localPath = filePath;

    // 2. 关闭并移除旧连接（避免冲突）
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        {
            QSqlDatabase db = QSqlDatabase::database();
            if (db.isOpen()) db.close();
        }
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    }

    // 3. 建立新连接
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(localPath);

    if (db.open()) {
        setDatabaseOpen(true);
        QStringList tables = db.tables();
        emit tableListChanged(tables); // 发出信号通知 QML 更新左侧列表
        if (!tables.isEmpty()) {
            updateTable(tables.first()); // 默认加载新库的第一张表
        }
        setLastInfo("数据库已加载");
        return true;
    }
    setDatabaseOpen(false);
    setLastError(db.lastError().text());
    return false;
}

void SqlModel::generateRoleNames() {
    m_roleNames.clear();
    m_roleNames[Qt::DisplayRole] = "display";

    for (int i = 0; i < record().count(); i++) {
        m_roleNames[Qt::UserRole + i + 1] = record().fieldName(i).toUtf8();
    }
}

QHash<int, QByteArray> SqlModel::roleNames() const {
    return m_roleNames;
}

QVariant SqlModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid()) return {};

    int col = index.column();
    if (col < 0 || col >= effectiveColumnCount()) return {};

    if (role != Qt::DisplayRole) {
        if (role < Qt::UserRole + 1) return {};
        col = role - Qt::UserRole - 1;
        if (col < 0 || col >= effectiveColumnCount()) return {};
    }

    int viewRow = index.row();
    if (viewRow < 0 || viewRow >= rowCount()) return {};

    int existingRows = m_rowMap.size();
    if (viewRow >= existingRows) {
        int newRowIndex = viewRow - existingRows;
        if (newRowIndex < 0 || newRowIndex >= m_pendingInserts.size()) return {};
        const auto &row = m_pendingInserts[newRowIndex];
        if (col < 0 || col >= row.size()) return {};
        return row[col];
    }

    qint64 rowId = rowIdForViewRow(viewRow);
    auto itRow = m_pendingUpdatesByRowId.find(rowId);
    if (itRow != m_pendingUpdatesByRowId.end()) {
        auto itCol = itRow->find(col);
        if (itCol != itRow->end()) return itCol.value();
    }

    int baseRow = m_rowMap[viewRow];
    QModelIndex baseIndex = QSqlQueryModel::index(baseRow, col);
    return QSqlQueryModel::data(baseIndex, Qt::DisplayRole);
}

bool SqlModel::executeSql(const QString &sql) {
    setLastError(QString());
    setLastInfo(QString());

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return false;
    }
    setDatabaseOpen(true);

    QString trimmed = sql.trimmed();
    if (trimmed.isEmpty()) {
        setLastError("SQL 为空");
        return false;
    }

    QSqlQuery query(db);
    if (!query.exec(trimmed)) {
        setLastError(query.lastError().text());
        return false;
    }

    if (query.isSelect()) {
        setCurrentTable(QString());
        setCanEdit(false);
        m_pendingUpdatesByRowId.clear();
        m_pendingDeletesByRowId.clear();
        m_pendingInserts.clear();
        setHasPendingChanges(false);
        m_totalRows = 0;
        emit totalRowsChanged();

        this->setQuery(trimmed, db);
        generateRoleNames();

        m_baseColumnCount = record().count();
        m_hasRowId = false;
        rebuildRowMap();

        setLastInfo("查询成功");
    } else {
        this->setQuery(QSqlQuery());
        generateRoleNames();
        m_baseColumnCount = record().count();
        m_hasRowId = false;
        rebuildRowMap();
        setLastInfo(QString("执行成功，影响 %1 行").arg(query.numRowsAffected()));
    }

    emit tableListChanged(db.tables());
    return true;
}

bool SqlModel::isDatabaseOpen() const {
    QSqlDatabase db = QSqlDatabase::database();
    return db.isValid() && db.isOpen();
}

bool SqlModel::databaseOpen() const {
    return m_databaseOpen;
}

QString SqlModel::currentTable() const {
    return m_currentTable;
}

int SqlModel::pageSize() const {
    return m_pageSize;
}

int SqlModel::pageIndex() const {
    if (m_pageSize <= 0) return 0;
    return m_offset / m_pageSize;
}

int SqlModel::pageCount() const {
    if (m_pageSize <= 0) return 0;
    return (m_totalRows + m_pageSize - 1) / m_pageSize;
}

int SqlModel::totalRows() const {
    return m_totalRows;
}

bool SqlModel::hasPendingChanges() const {
    return m_hasPendingChanges;
}

bool SqlModel::canEdit() const {
    return m_canEdit;
}

void SqlModel::setPageSize(int size) {
    int clamped = qMax(1, size);
    if (m_pageSize == clamped) return;
    m_pageSize = clamped;
    emit pageSizeChanged();
    m_offset = pageIndex() * m_pageSize;
    emit pageIndexChanged();
    refreshPage();
}

bool SqlModel::setCell(int row, int column, const QVariant &value) {
    return setData(index(row, column), value, Qt::EditRole);
}

void SqlModel::addRow() {
    if (!m_canEdit) return;
    int cols = effectiveColumnCount();
    QVector<QVariant> row;
    row.resize(cols);

    int insertAt = rowCount();
    beginInsertRows(QModelIndex(), insertAt, insertAt);
    m_pendingInserts.push_back(row);
    endInsertRows();
    setHasPendingChanges(true);
}

void SqlModel::deleteRow(int row) {
    if (!m_canEdit) return;
    if (row < 0 || row >= rowCount()) return;

    int existingRows = m_rowMap.size();
    if (row >= existingRows) {
        int idx = row - existingRows;
        if (idx < 0 || idx >= m_pendingInserts.size()) return;
        beginRemoveRows(QModelIndex(), row, row);
        m_pendingInserts.removeAt(idx);
        endRemoveRows();
        setHasPendingChanges(!m_pendingUpdatesByRowId.isEmpty() || !m_pendingDeletesByRowId.isEmpty() || !m_pendingInserts.isEmpty());
        return;
    }

    qint64 rowId = rowIdForViewRow(row);
    beginRemoveRows(QModelIndex(), row, row);
    m_pendingDeletesByRowId.insert(rowId);
    m_pendingUpdatesByRowId.remove(rowId);
    m_rowMap.removeAt(row);
    endRemoveRows();
    setHasPendingChanges(true);
}

bool SqlModel::commitChanges() {
    setLastError(QString());
    setLastInfo(QString());

    if (!m_canEdit) {
        setLastError("当前数据不可编辑");
        return false;
    }
    if (!m_hasPendingChanges) return true;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return false;
    }
    setDatabaseOpen(true);

    if (!db.transaction()) {
        setLastError(db.lastError().text());
        return false;
    }

    bool ok = commitDeletes(db) && commitUpdates(db) && commitInserts(db);
    if (!ok) {
        db.rollback();
        return false;
    }
    if (!db.commit()) {
        setLastError(db.lastError().text());
        return false;
    }

    m_pendingDeletesByRowId.clear();
    m_pendingUpdatesByRowId.clear();
    m_pendingInserts.clear();
    setHasPendingChanges(false);
    ensureTotalRowCount();
    refreshPage();
    setLastInfo("已提交");
    return true;
}

void SqlModel::revertChanges() {
    if (!m_hasPendingChanges) return;
    beginResetModel();
    m_pendingDeletesByRowId.clear();
    m_pendingUpdatesByRowId.clear();
    m_pendingInserts.clear();
    endResetModel();
    setHasPendingChanges(false);
    refreshPage();
    setLastInfo("已回滚");
}

void SqlModel::nextPage() {
    if (m_currentTable.isEmpty()) return;
    if (pageIndex() + 1 >= pageCount()) return;
    m_offset += m_pageSize;
    emit pageIndexChanged();
    refreshPage();
}

void SqlModel::prevPage() {
    if (m_currentTable.isEmpty()) return;
    if (pageIndex() <= 0) return;
    m_offset -= m_pageSize;
    if (m_offset < 0) m_offset = 0;
    emit pageIndexChanged();
    refreshPage();
}

void SqlModel::firstPage() {
    if (m_currentTable.isEmpty()) return;
    if (m_offset == 0) return;
    m_offset = 0;
    emit pageIndexChanged();
    refreshPage();
}

void SqlModel::lastPage() {
    if (m_currentTable.isEmpty()) return;
    int pc = pageCount();
    if (pc <= 0) return;
    int lastOffset = (pc - 1) * m_pageSize;
    if (m_offset == lastOffset) return;
    m_offset = lastOffset;
    emit pageIndexChanged();
    refreshPage();
}

QVariantList SqlModel::listDbObjects() const {
    QVariantList result;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return result;

    QSqlQuery q(db);
    q.prepare(
        "SELECT type, name, tbl_name, sql "
        "FROM sqlite_master "
        "WHERE type IN ('table','view','index','trigger') "
        "AND name NOT LIKE 'sqlite_%' "
        "ORDER BY CASE type "
        "WHEN 'table' THEN 1 "
        "WHEN 'view' THEN 2 "
        "WHEN 'index' THEN 3 "
        "WHEN 'trigger' THEN 4 "
        "ELSE 5 END, name"
    );

    if (!q.exec()) return result;

    while (q.next()) {
        QVariantMap m;
        m["type"] = q.value(0).toString();
        m["name"] = q.value(1).toString();
        m["table"] = q.value(2).toString();
        m["sql"] = q.value(3).toString();
        result.append(m);
    }
    return result;
}

QVariantList SqlModel::tableColumns(const QString &tableName) const {
    QVariantList result;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return result;

    QHash<QString, QVariantMap> fkByColumn;
    {
        QSqlQuery fk(db);
        fk.prepare("PRAGMA foreign_key_list(" + quotedIdentifier(tableName) + ")");
        if (fk.exec()) {
            while (fk.next()) {
                QVariantMap fm;
                fm["table"] = fk.value(2).toString();
                fm["from"] = fk.value(3).toString();
                fm["to"] = fk.value(4).toString();
                fkByColumn[fm["from"].toString()] = fm;
            }
        }
    }

    QSqlQuery q(db);
    q.prepare("PRAGMA table_info(" + quotedIdentifier(tableName) + ")");
    if (!q.exec()) return result;

    while (q.next()) {
        QVariantMap m;
        m["cid"] = q.value(0);
        m["name"] = q.value(1).toString();
        m["type"] = q.value(2).toString();
        m["notnull"] = q.value(3).toInt();
        m["defaultValue"] = q.value(4);
        m["pk"] = q.value(5).toInt();

        auto it = fkByColumn.find(m["name"].toString());
        if (it != fkByColumn.end()) {
            m["fkTable"] = it.value().value("table").toString();
            m["fkColumn"] = it.value().value("to").toString();
        } else {
            m["fkTable"] = QString();
            m["fkColumn"] = QString();
        }

        result.append(m);
    }
    return result;
}

QVariantList SqlModel::tableIndexes(const QString &tableName) const {
    QVariantList result;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return result;

    QSqlQuery idxList(db);
    idxList.prepare("PRAGMA index_list(\"" + tableName + "\")");
    if (!idxList.exec()) return result;

    while (idxList.next()) {
        QString indexName = idxList.value(1).toString();

        QVariantMap m;
        m["seq"] = idxList.value(0);
        m["name"] = indexName;
        m["unique"] = idxList.value(2).toInt();
        m["origin"] = idxList.value(3).toString();
        m["partial"] = idxList.value(4).toInt();

        QVariantList cols;
        QSqlQuery idxInfo(db);
        idxInfo.prepare("PRAGMA index_info(\"" + indexName + "\")");
        if (idxInfo.exec()) {
            while (idxInfo.next()) {
                QVariantMap cm;
                cm["seqno"] = idxInfo.value(0);
                cm["cid"] = idxInfo.value(1);
                cm["name"] = idxInfo.value(2).toString();
                cols.append(cm);
            }
        }
        m["columns"] = cols;

        QSqlQuery master(db);
        master.prepare("SELECT sql FROM sqlite_master WHERE name = :name LIMIT 1");
        master.bindValue(":name", indexName);
        if (master.exec() && master.next()) {
            m["sql"] = master.value(0).toString();
        } else {
            m["sql"] = QString();
        }

        result.append(m);
    }

    return result;
}

QString SqlModel::objectSql(const QString &objectName) const {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return QString();

    QSqlQuery q(db);
    q.prepare("SELECT sql FROM sqlite_master WHERE name = :name LIMIT 1");
    q.bindValue(":name", objectName);
    if (!q.exec()) return QString();
    if (!q.next()) return QString();
    return q.value(0).toString();
}

QString SqlModel::lastError() const {
    return m_lastError;
}

QString SqlModel::lastInfo() const {
    return m_lastInfo;
}

void SqlModel::setLastError(const QString &errorText) {
    if (m_lastError == errorText) return;
    m_lastError = errorText;
    emit lastErrorChanged();
}

void SqlModel::setLastInfo(const QString &infoText) {
    if (m_lastInfo == infoText) return;
    m_lastInfo = infoText;
    emit lastInfoChanged();
}

void SqlModel::setDatabaseOpen(bool open) {
    if (m_databaseOpen == open) return;
    m_databaseOpen = open;
    emit databaseOpenChanged();
}

void SqlModel::setCurrentTable(const QString &tableName) {
    if (m_currentTable == tableName) return;
    m_currentTable = tableName;
    emit currentTableChanged();
    emit pageIndexChanged();
    emit pageCountChanged();
}

void SqlModel::setTotalRows(int total) {
    if (m_totalRows == total) return;
    m_totalRows = total;
    emit totalRowsChanged();
    emit pageCountChanged();
}

void SqlModel::setCanEdit(bool canEdit) {
    if (m_canEdit == canEdit) return;
    m_canEdit = canEdit;
    emit canEditChanged();
}

void SqlModel::setHasPendingChanges(bool hasChanges) {
    if (m_hasPendingChanges == hasChanges) return;
    m_hasPendingChanges = hasChanges;
    emit hasPendingChangesChanged();
}

Qt::ItemFlags SqlModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags f = QSqlQueryModel::flags(index);
    if (!index.isValid()) return f;
    if (!m_canEdit) return f;
    if (index.row() < 0 || index.row() >= rowCount()) return f;
    if (index.column() < 0 || index.column() >= effectiveColumnCount()) return f;
    return f | Qt::ItemIsEditable;
}

bool SqlModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (!index.isValid()) return false;
    if (!m_canEdit) return false;
    if (role != Qt::EditRole && role != Qt::DisplayRole) return false;

    int row = index.row();
    int col = index.column();
    if (row < 0 || row >= rowCount()) return false;
    if (col < 0 || col >= effectiveColumnCount()) return false;

    int existingRows = m_rowMap.size();
    if (row >= existingRows) {
        int newRowIndex = row - existingRows;
        if (newRowIndex < 0 || newRowIndex >= m_pendingInserts.size()) return false;
        if (col >= m_pendingInserts[newRowIndex].size()) return false;
        m_pendingInserts[newRowIndex][col] = value;
        emit dataChanged(index, index, {Qt::DisplayRole});
        setHasPendingChanges(true);
        return true;
    }

    qint64 rowId = rowIdForViewRow(row);
    m_pendingUpdatesByRowId[rowId][col] = value;
    emit dataChanged(index, index, {Qt::DisplayRole});
    setHasPendingChanges(true);
    return true;
}

int SqlModel::baseRowCount() const {
    return QSqlQueryModel::rowCount();
}

int SqlModel::effectiveColumnCount() const {
    int cols = m_baseColumnCount;
    if (m_hasRowId) cols -= 1;
    if (cols < 0) cols = 0;
    return cols;
}

int SqlModel::rowIdColumn() const {
    if (!m_hasRowId) return -1;
    return m_baseColumnCount - 1;
}

int SqlModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_rowMap.size() + m_pendingInserts.size();
}

int SqlModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return effectiveColumnCount();
}

QVariant SqlModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return {};
    if (orientation == Qt::Horizontal) {
        if (section < 0 || section >= effectiveColumnCount()) return {};
        return QSqlQueryModel::headerData(section, orientation, role);
    }
    return QSqlQueryModel::headerData(section, orientation, role);
}

void SqlModel::rebuildRowMap() {
    beginResetModel();
    m_baseColumnCount = record().count();
    m_rowMap.clear();
    int rows = baseRowCount();
    if (rows > 0) {
        if (m_hasRowId) {
            int ridCol = rowIdColumn();
            for (int r = 0; r < rows; r++) {
                QModelIndex idx = QSqlQueryModel::index(r, ridCol);
                qint64 rid = QSqlQueryModel::data(idx, Qt::DisplayRole).toLongLong();
                if (m_pendingDeletesByRowId.contains(rid)) continue;
                m_rowMap.push_back(r);
            }
        } else {
            for (int r = 0; r < rows; r++) m_rowMap.push_back(r);
        }
    }
    endResetModel();
}

qint64 SqlModel::rowIdForViewRow(int viewRow) const {
    if (!m_hasRowId) return -1;
    if (viewRow < 0 || viewRow >= m_rowMap.size()) return -1;
    int baseRow = m_rowMap[viewRow];
    QModelIndex idx = QSqlQueryModel::index(baseRow, rowIdColumn());
    return QSqlQueryModel::data(idx, Qt::DisplayRole).toLongLong();
}

QString SqlModel::quotedIdentifier(const QString &name) const {
    QString n = name;
    n.replace("\"", "\"\"");
    return "\"" + n + "\"";
}

bool SqlModel::supportsRowId(const QString &tableName) const {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;
    QSqlQuery q(db);
    QString sql = "SELECT rowid FROM " + quotedIdentifier(tableName) + " LIMIT 1";
    return q.exec(sql);
}

bool SqlModel::ensureTotalRowCount() {
    if (m_currentTable.isEmpty()) {
        setTotalRows(0);
        return true;
    }
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;
    QSqlQuery q(db);
    QString sql = "SELECT COUNT(*) FROM " + quotedIdentifier(m_currentTable);
    if (!q.exec(sql)) return false;
    if (!q.next()) return false;
    setTotalRows(q.value(0).toInt());
    return true;
}

bool SqlModel::refreshPage() {
    if (m_currentTable.isEmpty()) {
        m_hasRowId = false;
        setCanEdit(false);
        this->setQuery(QSqlQuery());
        generateRoleNames();
        rebuildRowMap();
        return true;
    }

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return false;
    }

    if (m_offset < 0) m_offset = 0;
    int pc = pageCount();
    if (pc > 0) {
        int lastOffset = (pc - 1) * m_pageSize;
        if (m_offset > lastOffset) {
            m_offset = lastOffset;
            emit pageIndexChanged();
        }
    }

    bool hasRowId = supportsRowId(m_currentTable);
    m_hasRowId = hasRowId;
    setCanEdit(hasRowId);

    QString sql;
    if (hasRowId) {
        sql = "SELECT *, rowid AS __rowid__ FROM " + quotedIdentifier(m_currentTable)
            + " LIMIT " + QString::number(m_pageSize)
            + " OFFSET " + QString::number(m_offset);
    } else {
        sql = "SELECT * FROM " + quotedIdentifier(m_currentTable)
            + " LIMIT " + QString::number(m_pageSize)
            + " OFFSET " + QString::number(m_offset);
    }

    this->setQuery(sql, db);
    QSqlError err = QSqlQueryModel::lastError();
    if (err.isValid()) {
        setLastError(err.text());
        return false;
    }

    generateRoleNames();
    rebuildRowMap();
    emit visibleColumnCountChanged();
    return true;
}

int SqlModel::visibleColumnCount() const {
    return columnCount();
}

bool SqlModel::commitDeletes(QSqlDatabase &db) {
    if (m_pendingDeletesByRowId.isEmpty()) return true;
    QSqlQuery q(db);
    QString sql = "DELETE FROM " + quotedIdentifier(m_currentTable) + " WHERE rowid = ?";
    if (!q.prepare(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    for (qint64 rid : m_pendingDeletesByRowId) {
        q.addBindValue(rid);
        if (!q.exec()) {
            setLastError(q.lastError().text());
            return false;
        }
        q.finish();
    }
    return true;
}

bool SqlModel::commitUpdates(QSqlDatabase &db) {
    if (m_pendingUpdatesByRowId.isEmpty()) return true;
    for (auto it = m_pendingUpdatesByRowId.begin(); it != m_pendingUpdatesByRowId.end(); ++it) {
        qint64 rid = it.key();
        const auto &colMap = it.value();
        if (colMap.isEmpty()) continue;

        QStringList sets;
        QList<QVariant> binds;
        for (auto itCol = colMap.begin(); itCol != colMap.end(); ++itCol) {
            int col = itCol.key();
            QString colName = record().fieldName(col);
            sets << (quotedIdentifier(colName) + " = ?");
            binds << itCol.value();
        }

        QString sql = "UPDATE " + quotedIdentifier(m_currentTable) + " SET " + sets.join(", ") + " WHERE rowid = ?";
        QSqlQuery q(db);
        if (!q.prepare(sql)) {
            setLastError(q.lastError().text());
            return false;
        }
        for (const QVariant &v : binds) q.addBindValue(v);
        q.addBindValue(rid);
        if (!q.exec()) {
            setLastError(q.lastError().text());
            return false;
        }
    }
    return true;
}

bool SqlModel::commitInserts(QSqlDatabase &db) {
    if (m_pendingInserts.isEmpty()) return true;
    int cols = effectiveColumnCount();
    if (cols <= 0) return true;

    QStringList names;
    QStringList placeholders;
    for (int c = 0; c < cols; c++) {
        names << quotedIdentifier(record().fieldName(c));
        placeholders << "?";
    }
    QString sql = "INSERT INTO " + quotedIdentifier(m_currentTable) + " (" + names.join(", ") + ") VALUES (" + placeholders.join(", ") + ")";

    QSqlQuery q(db);
    if (!q.prepare(sql)) {
        setLastError(q.lastError().text());
        return false;
    }

    for (const auto &row : m_pendingInserts) {
        q.clear();
        q.prepare(sql);
        for (int c = 0; c < cols; c++) {
            QVariant v = c < row.size() ? row[c] : QVariant();
            q.addBindValue(v);
        }
        if (!q.exec()) {
            setLastError(q.lastError().text());
            return false;
        }
    }
    return true;
}

QVariantList SqlModel::tableForeignKeys(const QString &tableName) const {
    QVariantList result;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return result;

    QSqlQuery q(db);
    q.prepare("PRAGMA foreign_key_list(" + quotedIdentifier(tableName) + ")");
    if (!q.exec()) return result;

    while (q.next()) {
        QVariantMap m;
        m["id"] = q.value(0);
        m["seq"] = q.value(1);
        m["table"] = q.value(2).toString();
        m["from"] = q.value(3).toString();
        m["to"] = q.value(4).toString();
        m["onUpdate"] = q.value(5).toString();
        m["onDelete"] = q.value(6).toString();
        m["match"] = q.value(7).toString();
        result.append(m);
    }
    return result;
}

bool SqlModel::addColumn(const QString &tableName, const QString &columnName, const QString &columnType, bool notNull, const QVariant &defaultValue) {
    setLastError(QString());
    setLastInfo(QString());

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return false;
    }
    setDatabaseOpen(true);

    QString sql = "ALTER TABLE " + quotedIdentifier(tableName) + " ADD COLUMN " + quotedIdentifier(columnName);
    if (!columnType.trimmed().isEmpty()) sql += " " + columnType.trimmed();
    if (!defaultValue.isNull() && defaultValue.isValid()) sql += " DEFAULT " + sqlLiteral(defaultValue);
    if (notNull) sql += " NOT NULL";

    QSqlQuery q(db);
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    emit tableListChanged(db.tables());
    setLastInfo("列 " + columnName + " 已添加");
    if (m_currentTable == tableName) {
        refreshPage();
    }
    return true;
}

bool SqlModel::renameColumn(const QString &tableName, const QString &oldName, const QString &newName) {
    setLastError(QString());
    setLastInfo(QString());
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;
    
    QSqlQuery q(db);
    // SQLite 3.25+ supports RENAME COLUMN
    QString sql = "ALTER TABLE " + quotedIdentifier(tableName) + " RENAME COLUMN " + quotedIdentifier(oldName) + " TO " + quotedIdentifier(newName);
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    
    if (m_currentTable == tableName) {
        updateTable(tableName);
    }
    setLastInfo("列已重命名");
    return true;
}

bool SqlModel::dropColumn(const QString &tableName, const QString &columnName) {
    setLastError(QString());
    setLastInfo(QString());
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;
    
    QSqlQuery q(db);
    // SQLite 3.35+ supports DROP COLUMN
    QString sql = "ALTER TABLE " + quotedIdentifier(tableName) + " DROP COLUMN " + quotedIdentifier(columnName);
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    
    if (m_currentTable == tableName) {
        updateTable(tableName);
    }
    setLastInfo("列 " + columnName + " 已删除");
    return true;
}

bool SqlModel::renameTable(const QString &oldName, const QString &newName) {
    setLastError(QString());
    setLastInfo(QString());

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setDatabaseOpen(false);
        setLastError("数据库未打开");
        return false;
    }
    setDatabaseOpen(true);

    QString sql = "ALTER TABLE " + quotedIdentifier(oldName) + " RENAME TO " + quotedIdentifier(newName);
    QSqlQuery q(db);
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    emit tableListChanged(db.tables());
    setLastInfo("已重命名表");
    if (m_currentTable == oldName) {
        setCurrentTable(newName);
        ensureTotalRowCount();
        refreshPage();
    }
    return true;
}

QString SqlModel::sqlLiteral(const QVariant &v) const {
    if (!v.isValid() || v.isNull()) return "NULL";
    switch (v.typeId()) {
        case QMetaType::Int:
        case QMetaType::LongLong:
        case QMetaType::UInt:
        case QMetaType::ULongLong:
        case QMetaType::Double:
        case QMetaType::Float:
        case QMetaType::Bool:
            return v.toString();
        default:
            break;
    }
    QString s = v.toString();
    s.replace("'", "''");
    return "'" + s + "'";
}

bool SqlModel::exportCurrentToCsv(const QString &filePath) const {
    QFile f(QUrl(filePath).toLocalFile().isEmpty() ? filePath : QUrl(filePath).toLocalFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);

    QStringList headers;
    for (int c = 0; c < columnCount(); c++) headers << headerData(c, Qt::Horizontal, Qt::DisplayRole).toString();
    out << headers.join(",") << "\n";

    for (int r = 0; r < rowCount(); r++) {
        QStringList fields;
        for (int c = 0; c < columnCount(); c++) {
            QString s = data(index(r, c), Qt::DisplayRole).toString();
            if (s.contains("\"") || s.contains(",") || s.contains("\n") || s.contains("\r")) {
                s.replace("\"", "\"\"");
                s = "\"" + s + "\"";
            }
            fields << s;
        }
        out << fields.join(",") << "\n";
    }
    return true;
}

bool SqlModel::exportCurrentToJson(const QString &filePath) const {
    QFile f(QUrl(filePath).toLocalFile().isEmpty() ? filePath : QUrl(filePath).toLocalFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;

    QJsonArray arr;
    for (int r = 0; r < rowCount(); r++) {
        QJsonObject obj;
        for (int c = 0; c < columnCount(); c++) {
            QString key = headerData(c, Qt::Horizontal, Qt::DisplayRole).toString();
            obj.insert(key, QJsonValue::fromVariant(data(index(r, c), Qt::DisplayRole)));
        }
        arr.append(obj);
    }
    QJsonDocument doc(arr);
    f.write(doc.toJson(QJsonDocument::Indented));
    return true;
}

bool SqlModel::exportTableToCsv(const QString &tableName, const QString &filePath) const {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;

    QFile f(QUrl(filePath).toLocalFile().isEmpty() ? filePath : QUrl(filePath).toLocalFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);

    QSqlQuery q(db);
    QString sql = "SELECT * FROM " + quotedIdentifier(tableName);
    if (!q.exec(sql)) return false;

    QSqlRecord rec = q.record();
    QStringList headers;
    for (int i = 0; i < rec.count(); i++) headers << rec.fieldName(i);
    out << headers.join(",") << "\n";

    while (q.next()) {
        QStringList fields;
        for (int i = 0; i < rec.count(); i++) {
            QString s = q.value(i).toString();
            if (s.contains("\"") || s.contains(",") || s.contains("\n") || s.contains("\r")) {
                s.replace("\"", "\"\"");
                s = "\"" + s + "\"";
            }
            fields << s;
        }
        out << fields.join(",") << "\n";
    }
    return true;
}

bool SqlModel::exportTableToJson(const QString &tableName, const QString &filePath) const {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;

    QFile f(QUrl(filePath).toLocalFile().isEmpty() ? filePath : QUrl(filePath).toLocalFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;

    QSqlQuery q(db);
    QString sql = "SELECT * FROM " + quotedIdentifier(tableName);
    if (!q.exec(sql)) return false;

    QSqlRecord rec = q.record();
    QJsonArray arr;
    while (q.next()) {
        QJsonObject obj;
        for (int i = 0; i < rec.count(); i++) {
            obj.insert(rec.fieldName(i), QJsonValue::fromVariant(q.value(i)));
        }
        arr.append(obj);
    }
    QJsonDocument doc(arr);
    f.write(doc.toJson(QJsonDocument::Indented));
    return true;
}

bool SqlModel::dumpDatabaseToSql(const QString &filePath) const {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return false;

    QFile f(QUrl(filePath).toLocalFile().isEmpty() ? filePath : QUrl(filePath).toLocalFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);

    out << "PRAGMA foreign_keys=OFF;\n";
    out << "BEGIN TRANSACTION;\n";

    {
        QSqlQuery q(db);
        q.prepare("SELECT type, name, tbl_name, sql FROM sqlite_master WHERE sql IS NOT NULL AND name NOT LIKE 'sqlite_%' ORDER BY type='table' DESC, type, name");
        if (q.exec()) {
            while (q.next()) {
                QString sql = q.value(3).toString();
                if (!sql.trimmed().isEmpty()) out << sql.trimmed() << ";\n";
            }
        }
    }

    QStringList tables = db.tables(QSql::Tables);
    for (const QString &t : tables) {
        if (t.startsWith("sqlite_", Qt::CaseInsensitive)) continue;
        QSqlQuery q(db);
        QString sql = "SELECT * FROM " + quotedIdentifier(t);
        if (!q.exec(sql)) continue;
        QSqlRecord rec = q.record();
        int cols = rec.count();
        if (cols <= 0) continue;

        QStringList names;
        for (int i = 0; i < cols; i++) names << quotedIdentifier(rec.fieldName(i));
        QString insertPrefix = "INSERT INTO " + quotedIdentifier(t) + " (" + names.join(", ") + ") VALUES (";

        while (q.next()) {
            QStringList vals;
            for (int i = 0; i < cols; i++) vals << sqlLiteral(q.value(i));
            out << insertPrefix << vals.join(", ") << ");\n";
        }
    }

    out << "COMMIT;\n";
    out << "PRAGMA foreign_keys=ON;\n";
    return true;
}

bool SqlModel::createTable(const QString &tableName) {
    setLastError(QString());
    setLastInfo(QString());
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setLastError("数据库未打开");
        return false;
    }
    if (tableName.isEmpty()) {
        setLastError("表名不能为空");
        return false;
    }
    QSqlQuery q(db);
    QString sql = "CREATE TABLE " + quotedIdentifier(tableName) + " (id INTEGER PRIMARY KEY AUTOINCREMENT)";
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    emit tableListChanged(db.tables());
    setLastInfo("表 " + tableName + " 已创建");
    return true;
}

bool SqlModel::dropTable(const QString &tableName) {
    setLastError(QString());
    setLastInfo(QString());
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        setLastError("数据库未打开");
        return false;
    }
    QSqlQuery q(db);
    QString sql = "DROP TABLE " + quotedIdentifier(tableName);
    if (!q.exec(sql)) {
        setLastError(q.lastError().text());
        return false;
    }
    emit tableListChanged(db.tables());
    if (m_currentTable == tableName) {
        updateTable("");
    }
    setLastInfo("表 " + tableName + " 已删除");
    return true;
}

QVariantMap SqlModel::getDatabaseStats() const {
    QVariantMap stats;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) return stats;

    stats["path"] = db.databaseName();
    QFile f(db.databaseName());
    if (f.exists()) {
        stats["size"] = f.size();
    } else {
        stats["size"] = 0;
    }

    QSqlQuery q(db);
    q.exec("SELECT type, COUNT(*) FROM sqlite_master WHERE name NOT LIKE 'sqlite_%' GROUP BY type");
    int tableCount = 0;
    int viewCount = 0;
    int indexCount = 0;
    int triggerCount = 0;
    while(q.next()) {
        QString type = q.value(0).toString();
        int count = q.value(1).toInt();
        if (type == "table") tableCount = count;
        else if (type == "view") viewCount = count;
        else if (type == "index") indexCount = count;
        else if (type == "trigger") triggerCount = count;
    }
    stats["tableCount"] = tableCount;
    stats["viewCount"] = viewCount;
    stats["indexCount"] = indexCount;
    stats["triggerCount"] = triggerCount;

    QVariantList tableStats;
    QStringList tables = db.tables();
    for (const QString &t : tables) {
        QSqlQuery qc(db);
        qc.exec("SELECT COUNT(*) FROM " + quotedIdentifier(t));
        int rows = 0;
        if (qc.next()) rows = qc.value(0).toInt();

        QSqlRecord rec = db.record(t);
        int cols = rec.count();

        QVariantMap tm;
        tm["name"] = t;
        tm["rows"] = rows;
        tm["columns"] = cols;
        tableStats.append(tm);
    }
    stats["tables"] = tableStats;

    return stats;
}
