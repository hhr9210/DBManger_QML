/****************************************************************************
** Meta object code from reading C++ file 'sqlmodel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../sqlmodel.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'sqlmodel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN8SqlModelE_t {};
} // unnamed namespace

template <> constexpr inline auto SqlModel::qt_create_metaobjectdata<qt_meta_tag_ZN8SqlModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "SqlModel",
        "tableListChanged",
        "",
        "tables",
        "lastErrorChanged",
        "lastInfoChanged",
        "databaseOpenChanged",
        "currentTableChanged",
        "pageSizeChanged",
        "pageIndexChanged",
        "pageCountChanged",
        "totalRowsChanged",
        "hasPendingChangesChanged",
        "canEditChanged",
        "visibleColumnCountChanged",
        "updateTable",
        "tableName",
        "loadDatabase",
        "filePath",
        "executeSql",
        "sql",
        "isDatabaseOpen",
        "setCell",
        "row",
        "column",
        "QVariant",
        "value",
        "addRow",
        "deleteRow",
        "commitChanges",
        "revertChanges",
        "nextPage",
        "prevPage",
        "firstPage",
        "lastPage",
        "listDbObjects",
        "QVariantList",
        "tableColumns",
        "tableIndexes",
        "tableForeignKeys",
        "objectSql",
        "objectName",
        "addColumn",
        "columnName",
        "columnType",
        "notNull",
        "defaultValue",
        "renameColumn",
        "oldName",
        "newName",
        "dropColumn",
        "renameTable",
        "createTable",
        "dropTable",
        "getDatabaseStats",
        "QVariantMap",
        "exportCurrentToCsv",
        "exportCurrentToJson",
        "exportTableToCsv",
        "exportTableToJson",
        "dumpDatabaseToSql",
        "lastError",
        "lastInfo",
        "databaseOpen",
        "currentTable",
        "pageSize",
        "pageIndex",
        "pageCount",
        "totalRows",
        "hasPendingChanges",
        "canEdit",
        "visibleColumnCount"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'tableListChanged'
        QtMocHelpers::SignalData<void(const QStringList &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QStringList, 3 },
        }}),
        // Signal 'lastErrorChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'lastInfoChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'databaseOpenChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'currentTableChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pageSizeChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pageIndexChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pageCountChanged'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'totalRowsChanged'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'hasPendingChangesChanged'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'canEditChanged'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'visibleColumnCountChanged'
        QtMocHelpers::SignalData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'updateTable'
        QtMocHelpers::MethodData<void(const QString &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'loadDatabase'
        QtMocHelpers::MethodData<bool(const QString &)>(17, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 18 },
        }}),
        // Method 'executeSql'
        QtMocHelpers::MethodData<bool(const QString &)>(19, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 20 },
        }}),
        // Method 'isDatabaseOpen'
        QtMocHelpers::MethodData<bool() const>(21, 2, QMC::AccessPublic, QMetaType::Bool),
        // Method 'setCell'
        QtMocHelpers::MethodData<bool(int, int, const QVariant &)>(22, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 23 }, { QMetaType::Int, 24 }, { 0x80000000 | 25, 26 },
        }}),
        // Method 'addRow'
        QtMocHelpers::MethodData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'deleteRow'
        QtMocHelpers::MethodData<void(int)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 23 },
        }}),
        // Method 'commitChanges'
        QtMocHelpers::MethodData<bool()>(29, 2, QMC::AccessPublic, QMetaType::Bool),
        // Method 'revertChanges'
        QtMocHelpers::MethodData<void()>(30, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'nextPage'
        QtMocHelpers::MethodData<void()>(31, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'prevPage'
        QtMocHelpers::MethodData<void()>(32, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'firstPage'
        QtMocHelpers::MethodData<void()>(33, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'lastPage'
        QtMocHelpers::MethodData<void()>(34, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'listDbObjects'
        QtMocHelpers::MethodData<QVariantList() const>(35, 2, QMC::AccessPublic, 0x80000000 | 36),
        // Method 'tableColumns'
        QtMocHelpers::MethodData<QVariantList(const QString &) const>(37, 2, QMC::AccessPublic, 0x80000000 | 36, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'tableIndexes'
        QtMocHelpers::MethodData<QVariantList(const QString &) const>(38, 2, QMC::AccessPublic, 0x80000000 | 36, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'tableForeignKeys'
        QtMocHelpers::MethodData<QVariantList(const QString &) const>(39, 2, QMC::AccessPublic, 0x80000000 | 36, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'objectSql'
        QtMocHelpers::MethodData<QString(const QString &) const>(40, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 41 },
        }}),
        // Method 'addColumn'
        QtMocHelpers::MethodData<bool(const QString &, const QString &, const QString &, bool, const QVariant &)>(42, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 }, { QMetaType::QString, 43 }, { QMetaType::QString, 44 }, { QMetaType::Bool, 45 },
            { 0x80000000 | 25, 46 },
        }}),
        // Method 'renameColumn'
        QtMocHelpers::MethodData<bool(const QString &, const QString &, const QString &)>(47, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 }, { QMetaType::QString, 48 }, { QMetaType::QString, 49 },
        }}),
        // Method 'dropColumn'
        QtMocHelpers::MethodData<bool(const QString &, const QString &)>(50, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 }, { QMetaType::QString, 43 },
        }}),
        // Method 'renameTable'
        QtMocHelpers::MethodData<bool(const QString &, const QString &)>(51, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 48 }, { QMetaType::QString, 49 },
        }}),
        // Method 'createTable'
        QtMocHelpers::MethodData<bool(const QString &)>(52, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'dropTable'
        QtMocHelpers::MethodData<bool(const QString &)>(53, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'getDatabaseStats'
        QtMocHelpers::MethodData<QVariantMap() const>(54, 2, QMC::AccessPublic, 0x80000000 | 55),
        // Method 'exportCurrentToCsv'
        QtMocHelpers::MethodData<bool(const QString &) const>(56, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 18 },
        }}),
        // Method 'exportCurrentToJson'
        QtMocHelpers::MethodData<bool(const QString &) const>(57, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 18 },
        }}),
        // Method 'exportTableToCsv'
        QtMocHelpers::MethodData<bool(const QString &, const QString &) const>(58, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 }, { QMetaType::QString, 18 },
        }}),
        // Method 'exportTableToJson'
        QtMocHelpers::MethodData<bool(const QString &, const QString &) const>(59, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 16 }, { QMetaType::QString, 18 },
        }}),
        // Method 'dumpDatabaseToSql'
        QtMocHelpers::MethodData<bool(const QString &) const>(60, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 18 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'lastError'
        QtMocHelpers::PropertyData<QString>(61, QMetaType::QString, QMC::DefaultPropertyFlags, 1),
        // property 'lastInfo'
        QtMocHelpers::PropertyData<QString>(62, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'databaseOpen'
        QtMocHelpers::PropertyData<bool>(63, QMetaType::Bool, QMC::DefaultPropertyFlags, 3),
        // property 'currentTable'
        QtMocHelpers::PropertyData<QString>(64, QMetaType::QString, QMC::DefaultPropertyFlags, 4),
        // property 'pageSize'
        QtMocHelpers::PropertyData<int>(65, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'pageIndex'
        QtMocHelpers::PropertyData<int>(66, QMetaType::Int, QMC::DefaultPropertyFlags, 6),
        // property 'pageCount'
        QtMocHelpers::PropertyData<int>(67, QMetaType::Int, QMC::DefaultPropertyFlags, 7),
        // property 'totalRows'
        QtMocHelpers::PropertyData<int>(68, QMetaType::Int, QMC::DefaultPropertyFlags, 8),
        // property 'hasPendingChanges'
        QtMocHelpers::PropertyData<bool>(69, QMetaType::Bool, QMC::DefaultPropertyFlags, 9),
        // property 'canEdit'
        QtMocHelpers::PropertyData<bool>(70, QMetaType::Bool, QMC::DefaultPropertyFlags, 10),
        // property 'visibleColumnCount'
        QtMocHelpers::PropertyData<int>(71, QMetaType::Int, QMC::DefaultPropertyFlags, 11),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<SqlModel, qt_meta_tag_ZN8SqlModelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject SqlModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QSqlQueryModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8SqlModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8SqlModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN8SqlModelE_t>.metaTypes,
    nullptr
} };

void SqlModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SqlModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->tableListChanged((*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 1: _t->lastErrorChanged(); break;
        case 2: _t->lastInfoChanged(); break;
        case 3: _t->databaseOpenChanged(); break;
        case 4: _t->currentTableChanged(); break;
        case 5: _t->pageSizeChanged(); break;
        case 6: _t->pageIndexChanged(); break;
        case 7: _t->pageCountChanged(); break;
        case 8: _t->totalRowsChanged(); break;
        case 9: _t->hasPendingChangesChanged(); break;
        case 10: _t->canEditChanged(); break;
        case 11: _t->visibleColumnCountChanged(); break;
        case 12: _t->updateTable((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: { bool _r = _t->loadDatabase((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 14: { bool _r = _t->executeSql((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 15: { bool _r = _t->isDatabaseOpen();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 16: { bool _r = _t->setCell((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QVariant>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 17: _t->addRow(); break;
        case 18: _t->deleteRow((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 19: { bool _r = _t->commitChanges();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 20: _t->revertChanges(); break;
        case 21: _t->nextPage(); break;
        case 22: _t->prevPage(); break;
        case 23: _t->firstPage(); break;
        case 24: _t->lastPage(); break;
        case 25: { QVariantList _r = _t->listDbObjects();
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 26: { QVariantList _r = _t->tableColumns((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 27: { QVariantList _r = _t->tableIndexes((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 28: { QVariantList _r = _t->tableForeignKeys((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 29: { QString _r = _t->objectSql((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 30: { bool _r = _t->addColumn((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<QVariant>>(_a[5])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 31: { bool _r = _t->renameColumn((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 32: { bool _r = _t->dropColumn((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 33: { bool _r = _t->renameTable((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 34: { bool _r = _t->createTable((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 35: { bool _r = _t->dropTable((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 36: { QVariantMap _r = _t->getDatabaseStats();
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 37: { bool _r = _t->exportCurrentToCsv((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 38: { bool _r = _t->exportCurrentToJson((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 39: { bool _r = _t->exportTableToCsv((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 40: { bool _r = _t->exportTableToJson((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 41: { bool _r = _t->dumpDatabaseToSql((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)(const QStringList & )>(_a, &SqlModel::tableListChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::lastErrorChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::lastInfoChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::databaseOpenChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::currentTableChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::pageSizeChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::pageIndexChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::pageCountChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::totalRowsChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::hasPendingChangesChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::canEditChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (SqlModel::*)()>(_a, &SqlModel::visibleColumnCountChanged, 11))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->lastError(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->lastInfo(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->databaseOpen(); break;
        case 3: *reinterpret_cast<QString*>(_v) = _t->currentTable(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->pageSize(); break;
        case 5: *reinterpret_cast<int*>(_v) = _t->pageIndex(); break;
        case 6: *reinterpret_cast<int*>(_v) = _t->pageCount(); break;
        case 7: *reinterpret_cast<int*>(_v) = _t->totalRows(); break;
        case 8: *reinterpret_cast<bool*>(_v) = _t->hasPendingChanges(); break;
        case 9: *reinterpret_cast<bool*>(_v) = _t->canEdit(); break;
        case 10: *reinterpret_cast<int*>(_v) = _t->visibleColumnCount(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 4: _t->setPageSize(*reinterpret_cast<int*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *SqlModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SqlModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8SqlModelE_t>.strings))
        return static_cast<void*>(this);
    return QSqlQueryModel::qt_metacast(_clname);
}

int SqlModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QSqlQueryModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 42)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 42;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 42)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 42;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void SqlModel::tableListChanged(const QStringList & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void SqlModel::lastErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void SqlModel::lastInfoChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void SqlModel::databaseOpenChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void SqlModel::currentTableChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void SqlModel::pageSizeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void SqlModel::pageIndexChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void SqlModel::pageCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void SqlModel::totalRowsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void SqlModel::hasPendingChangesChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void SqlModel::canEditChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void SqlModel::visibleColumnCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}
QT_WARNING_POP
