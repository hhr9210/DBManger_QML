#ifndef SQLMODEL_H
#define SQLMODEL_H

#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QSqlField>
#include <QVariantList>
#include <QSet>

class SqlModel : public QSqlQueryModel
{
    Q_OBJECT
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString lastInfo READ lastInfo NOTIFY lastInfoChanged)
    Q_PROPERTY(bool databaseOpen READ databaseOpen NOTIFY databaseOpenChanged)
    Q_PROPERTY(QString currentTable READ currentTable NOTIFY currentTableChanged)
    Q_PROPERTY(int pageSize READ pageSize WRITE setPageSize NOTIFY pageSizeChanged)
    Q_PROPERTY(int pageIndex READ pageIndex NOTIFY pageIndexChanged)
    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageCountChanged)
    Q_PROPERTY(int totalRows READ totalRows NOTIFY totalRowsChanged)
    Q_PROPERTY(bool hasPendingChanges READ hasPendingChanges NOTIFY hasPendingChangesChanged)
    Q_PROPERTY(bool canEdit READ canEdit NOTIFY canEditChanged)
    Q_PROPERTY(int visibleColumnCount READ visibleColumnCount NOTIFY visibleColumnCountChanged)

public:
    explicit SqlModel(QObject *parent = nullptr);

    // 必须重写：将数据库列名映射给 QML 的变量名
    QHash<int, QByteArray> roleNames() const override;

    // 必须重写：根据角色名返回对应的单元格数据
    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    // 暴露给 QML：切换当前查询的表
    Q_INVOKABLE void updateTable(const QString &tableName);

    Q_INVOKABLE bool loadDatabase(const QString &filePath);

    Q_INVOKABLE bool executeSql(const QString &sql);
    Q_INVOKABLE bool isDatabaseOpen() const;

    Q_INVOKABLE bool setCell(int row, int column, const QVariant &value);
    Q_INVOKABLE void addRow();
    Q_INVOKABLE void deleteRow(int row);
    Q_INVOKABLE bool commitChanges();
    Q_INVOKABLE void revertChanges();

    Q_INVOKABLE void nextPage();
    Q_INVOKABLE void prevPage();
    Q_INVOKABLE void firstPage();
    Q_INVOKABLE void lastPage();

    Q_INVOKABLE QVariantList listDbObjects() const;
    Q_INVOKABLE QVariantList tableColumns(const QString &tableName) const;
    Q_INVOKABLE QVariantList tableIndexes(const QString &tableName) const;
    Q_INVOKABLE QVariantList tableForeignKeys(const QString &tableName) const;
    Q_INVOKABLE QString objectSql(const QString &objectName) const;

    Q_INVOKABLE bool addColumn(const QString &tableName, const QString &columnName, const QString &columnType, bool notNull, const QVariant &defaultValue);
    Q_INVOKABLE bool renameColumn(const QString &tableName, const QString &oldName, const QString &newName);
    Q_INVOKABLE bool dropColumn(const QString &tableName, const QString &columnName);
    Q_INVOKABLE bool renameTable(const QString &oldName, const QString &newName);
    Q_INVOKABLE bool createTable(const QString &tableName);
    Q_INVOKABLE bool dropTable(const QString &tableName);
    Q_INVOKABLE QVariantMap getDatabaseStats() const;

    Q_INVOKABLE bool exportCurrentToCsv(const QString &filePath) const;
    Q_INVOKABLE bool exportCurrentToJson(const QString &filePath) const;
    Q_INVOKABLE bool exportTableToCsv(const QString &tableName, const QString &filePath) const;
    Q_INVOKABLE bool exportTableToJson(const QString &tableName, const QString &filePath) const;
    Q_INVOKABLE bool dumpDatabaseToSql(const QString &filePath) const;

    QString lastError() const;
    QString lastInfo() const;
    bool databaseOpen() const;
    QString currentTable() const;
    int pageSize() const;
    int pageIndex() const;
    int pageCount() const;
    int totalRows() const;
    bool hasPendingChanges() const;
    bool canEdit() const;
    int visibleColumnCount() const;

    void setPageSize(int size);

private:
    void generateRoleNames();
    void setLastError(const QString &errorText);
    void setLastInfo(const QString &infoText);
    void setDatabaseOpen(bool open);
    void setCurrentTable(const QString &tableName);
    void setTotalRows(int total);
    void setCanEdit(bool canEdit);
    void setHasPendingChanges(bool hasChanges);
    void rebuildRowMap();
    bool refreshPage();
    bool supportsRowId(const QString &tableName) const;
    bool ensureTotalRowCount();
    int baseRowCount() const;
    int effectiveColumnCount() const;
    int rowIdColumn() const;
    qint64 rowIdForViewRow(int viewRow) const;
    QString quotedIdentifier(const QString &name) const;
    QString sqlLiteral(const QVariant &v) const;

    bool commitDeletes(QSqlDatabase &db);
    bool commitUpdates(QSqlDatabase &db);
    bool commitInserts(QSqlDatabase &db);

    QHash<int, QByteArray> m_roleNames;
    QString m_lastError;
    QString m_lastInfo;
    bool m_databaseOpen = false;

    QString m_currentTable;
    int m_pageSize = 200;
    int m_offset = 0;
    int m_totalRows = 0;

    bool m_hasRowId = false;
    bool m_canEdit = false;
    bool m_hasPendingChanges = false;
    int m_baseColumnCount = 0;

    QVector<int> m_rowMap;
    QHash<qint64, QHash<int, QVariant>> m_pendingUpdatesByRowId;
    QSet<qint64> m_pendingDeletesByRowId;
    QVector<QVector<QVariant>> m_pendingInserts;

signals:
    void tableListChanged(const QStringList &tables);
    void lastErrorChanged();
    void lastInfoChanged();
    void databaseOpenChanged();
    void currentTableChanged();
    void pageSizeChanged();
    void pageIndexChanged();
    void pageCountChanged();
    void totalRowsChanged();
    void hasPendingChangesChanged();
    void canEditChanged();
    void visibleColumnCountChanged();

};

#endif // SQLMODEL_H
