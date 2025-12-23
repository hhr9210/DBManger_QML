import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import QtQuick.Controls.Material

ApplicationWindow {
    id: window
    width: 1000; height: 700; visible: true
    title: "SQL 管理器 - " + (dbDialog.selectedFile || "未加载")
    Material.theme: Material.Light
    Material.primary: "#1677ff"
    Material.accent: "#1677ff"

    menuBar: MenuBar {
        Menu {
            title: "文件"
            Action {
                text: "打开数据库..."
                shortcut: "Ctrl+O"
                onTriggered: dbDialog.open()
            }
            Action {
                text: "导出转储(.sql)..."
                enabled: myBackendModel.databaseOpen
                onTriggered: dumpDialog.open()
            }
            MenuSeparator { }
            Action { text: "退出"; onTriggered: Qt.quit() }
        }
        Menu {
            title: "编辑"
            Action {
                text: "新建表..."
                enabled: myBackendModel.databaseOpen
                onTriggered: createTableDialog.open()
            }
            Action {
                text: "删除表..."
                enabled: myBackendModel.databaseOpen && window.selectedStructureType === "table"
                onTriggered: dropTableDialog.open()
            }
        }
        Menu {
            title: "可视化"
            Action {
                text: "数据库概览"
                enabled: myBackendModel.databaseOpen
                onTriggered: {
                    analysisDialog.loadStats()
                    analysisDialog.open()
                }
            }
        }
        Menu {
            title: "关于"
            Action {
                text: "关于软件"
                onTriggered: aboutDialog.open()
            }
        }
    }

    FileDialog {
        id: dbDialog
        title: "请选择一个 SQLite 数据库"
        nameFilters: ["SQLite 数据库 (*.db *.sqlite)", "所有文件 (*)"]
        onAccepted: {
            myBackendModel.loadDatabase(selectedFile)
            topTabs.currentIndex = 0
        }
    }

    property variant currentTables: tableListModel
    property string selectedBrowseTable: ""
    property string selectedStructureName: ""
    property string selectedStructureType: ""
    property int editingRow: -1
    property int editingColumn: -1

    FileDialog {
        id: dumpDialog
        title: "导出数据库转储（.sql）"
        fileMode: FileDialog.SaveFile
        nameFilters: ["SQL 脚本 (*.sql)", "所有文件 (*)"]
        onAccepted: myBackendModel.dumpDatabaseToSql(selectedFile)
    }

    FileDialog {
        id: exportCsvDialog
        title: "导出 CSV"
        fileMode: FileDialog.SaveFile
        nameFilters: ["CSV (*.csv)", "所有文件 (*)"]
        property string mode: ""
        onAccepted: {
            if (mode === "table") myBackendModel.exportTableToCsv(window.selectedBrowseTable, selectedFile)
            else myBackendModel.exportCurrentToCsv(selectedFile)
        }
    }

    FileDialog {
        id: exportJsonDialog
        title: "导出 JSON"
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON (*.json)", "所有文件 (*)"]
        property string mode: ""
        onAccepted: {
            if (mode === "table") myBackendModel.exportTableToJson(window.selectedBrowseTable, selectedFile)
            else myBackendModel.exportCurrentToJson(selectedFile)
        }
    }

    Dialog {
        id: addColumnDialog
        title: "添加列"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12

            TextField {
                id: newColumnName
                Layout.fillWidth: true
                placeholderText: "列名"
            }
            TextField {
                id: newColumnType
                Layout.fillWidth: true
                placeholderText: "类型（例如 TEXT / INTEGER / REAL）"
            }
            TextField {
                id: newColumnDefault
                Layout.fillWidth: true
                placeholderText: "默认值（可选）"
            }
            CheckBox {
                id: newColumnNotNull
                text: "NOT NULL"
            }
        }

        onAccepted: {
            var def = newColumnDefault.text.length ? newColumnDefault.text : null
            myBackendModel.addColumn(window.selectedStructureName, newColumnName.text, newColumnType.text, newColumnNotNull.checked, def)
            window.loadStructureFor({ type: "table", name: window.selectedStructureName })
            newColumnName.text = ""
            newColumnType.text = ""
            newColumnDefault.text = ""
            newColumnNotNull.checked = false
        }
    }

    Dialog {
        id: renameTableDialog
        title: "重命名表"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12
            Label { text: "原表名：" + window.selectedStructureName }
            TextField {
                id: newTableName
                Layout.fillWidth: true
                placeholderText: "新表名"
            }
        }

        onAccepted: {
            myBackendModel.renameTable(window.selectedStructureName, newTableName.text)
            window.selectedStructureName = newTableName.text
            window.reloadDbObjects()
            newTableName.text = ""
        }
    }

    Dialog {
        id: createTableDialog
        title: "新建表"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12
            Label { text: "将创建一个带自增主键 (id) 的表" }
            TextField {
                id: createTableNameInput
                Layout.fillWidth: true
                placeholderText: "表名"
            }
        }

        onAccepted: {
            if (createTableNameInput.text.length > 0) {
                myBackendModel.createTable(createTableNameInput.text)
                window.reloadDbObjects()
                createTableNameInput.text = ""
            }
        }
    }

    Dialog {
        id: dropTableDialog
        title: "删除表"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12
            Label { text: "确定要删除表 \"" + window.selectedStructureName + "\" 吗？\n此操作不可恢复！" }
        }

        onAccepted: {
            myBackendModel.dropTable(window.selectedStructureName)
            window.selectedStructureName = ""
            window.reloadDbObjects()
        }
    }

    Dialog {
        id: renameColumnDialog
        title: "重命名列"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel
        property string tableName: ""
        property string oldColName: ""

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12
            Label { text: "将列 \"" + renameColumnDialog.oldColName + "\" 重命名为：" }
            TextField {
                id: newColumnNameInput
                Layout.fillWidth: true
                text: renameColumnDialog.oldColName
                selectByMouse: true
            }
        }
        onOpened: {
            newColumnNameInput.text = renameColumnDialog.oldColName
            newColumnNameInput.forceActiveFocus()
        }
        onAccepted: {
            myBackendModel.renameColumn(renameColumnDialog.tableName, renameColumnDialog.oldColName, newColumnNameInput.text)
            window.loadStructureFor({ type: "table", name: renameColumnDialog.tableName })
        }
    }

    Dialog {
        id: dropColumnDialog
        title: "删除列"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel
        property string tableName: ""
        property string colName: ""

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12
            Label { text: "确定要删除列 \"" + dropColumnDialog.colName + "\" 吗？\n此操作将删除该列所有数据且不可恢复！" }
        }

        onAccepted: {
            myBackendModel.dropColumn(dropColumnDialog.tableName, dropColumnDialog.colName)
            window.loadStructureFor({ type: "table", name: dropColumnDialog.tableName })
        }
    }

    Dialog {
        id: aboutDialog
        title: "关于"
        modal: true
        standardButtons: Dialog.Ok

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 20
            Label {
                text: "DB Manager"
                font.bold: true
                font.pixelSize: 20
                Layout.alignment: Qt.AlignHCenter
            }
            Label {
                text: "版本 1.0"
                Layout.alignment: Qt.AlignHCenter
            }
            Label {
                text: "基于 Qt 6 + QML + C++ 构建的轻量级 SQLite 管理工具。\n\n功能包括：\n- 数据库结构查看与修改\n- 数据浏览、编辑、分页与导出\n- SQL 执行与结果导出\n- 数据库转储与可视化概览"
                wrapMode: Text.WordWrap
                Layout.preferredWidth: 300
            }
        }
    }

    Dialog {
        id: analysisDialog
        title: "数据库概览"
        modal: true
        width: 600
        height: 500
        standardButtons: Dialog.Close

        property var stats: ({})

        function loadStats() {
            stats = myBackendModel.getDatabaseStats()
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            anchors.margins: 12

            Label {
                text: "文件路径: " + (analysisDialog.stats.path || "")
                wrapMode: Text.WrapAnywhere
                Layout.fillWidth: true
            }
            Label {
                text: "文件大小: " + (analysisDialog.stats.size ? (analysisDialog.stats.size / 1024).toFixed(2) + " KB" : "0 KB")
            }

            GridLayout {
                columns: 2
                columnSpacing: 20
                rowSpacing: 10

                Label { text: "表 (Tables):"; font.bold: true }
                Label { text: analysisDialog.stats.tableCount || "0" }

                Label { text: "视图 (Views):"; font.bold: true }
                Label { text: analysisDialog.stats.viewCount || "0" }

                Label { text: "索引 (Indexes):"; font.bold: true }
                Label { text: analysisDialog.stats.indexCount || "0" }

                Label { text: "触发器 (Triggers):"; font.bold: true }
                Label { text: analysisDialog.stats.triggerCount || "0" }
            }

            TabBar {
                id: chartTabs
                Layout.fillWidth: true
                TabButton { text: "行数统计 (柱状图)" }
                TabButton { text: "列数统计 (柱状图)" }
                TabButton { text: "数据占比 (饼图)" }
            }

            StackLayout {
                currentIndex: chartTabs.currentIndex
                Layout.fillWidth: true
                Layout.fillHeight: true

                // 1. Rows Bar Chart
                Item {
                    RowLayout {
                        anchors.fill: parent
                        spacing: 4
                        Repeater {
                            model: analysisDialog.stats.tables || []
                            delegate: ColumnLayout {
                                Layout.fillHeight: true
                                Layout.preferredWidth: Math.max(40, (parent.width / (analysisDialog.stats.tables ? analysisDialog.stats.tables.length : 1)) - 4)
                                spacing: 4
                                property int maxRows: {
                                    var m = 0;
                                    var t = analysisDialog.stats.tables || [];
                                    for(var i=0; i<t.length; i++) if(t[i].rows > m) m = t[i].rows;
                                    return m > 0 ? m : 1; 
                                }
                                property real barHeightRatio: modelData.rows / maxRows
                                Item { Layout.fillHeight: true } 
                                Rectangle {
                                    Layout.preferredWidth: parent.width
                                    Layout.preferredHeight: Math.max(2, parent.height * 0.7 * barHeightRatio)
                                    color: "#3498db"
                                    radius: 2
                                    ToolTip.visible: hoverHandler.hovered
                                    ToolTip.text: modelData.name + ": " + modelData.rows + " 行"
                                    HoverHandler { id: hoverHandler }
                                }
                                Label { text: modelData.rows; Layout.alignment: Qt.AlignHCenter; font.pixelSize: 10 }
                                Label { text: modelData.name; Layout.alignment: Qt.AlignHCenter; font.pixelSize: 10; elide: Text.ElideRight; Layout.fillWidth: true; horizontalAlignment: Text.AlignHCenter }
                            }
                        }
                    }
                }

                // 2. Columns Bar Chart
                Item {
                    RowLayout {
                        anchors.fill: parent
                        spacing: 4
                        Repeater {
                            model: analysisDialog.stats.tables || []
                            delegate: ColumnLayout {
                                Layout.fillHeight: true
                                Layout.preferredWidth: Math.max(40, (parent.width / (analysisDialog.stats.tables ? analysisDialog.stats.tables.length : 1)) - 4)
                                spacing: 4
                                property int maxCols: {
                                    var m = 0;
                                    var t = analysisDialog.stats.tables || [];
                                    for(var i=0; i<t.length; i++) if(t[i].columns > m) m = t[i].columns;
                                    return m > 0 ? m : 1; 
                                }
                                property real barHeightRatio: modelData.columns / maxCols
                                Item { Layout.fillHeight: true } 
                                Rectangle {
                                    Layout.preferredWidth: parent.width
                                    Layout.preferredHeight: Math.max(2, parent.height * 0.7 * barHeightRatio)
                                    color: "#e67e22"
                                    radius: 2
                                    ToolTip.visible: hoverHandlerCol.hovered
                                    ToolTip.text: modelData.name + ": " + modelData.columns + " 列"
                                    HoverHandler { id: hoverHandlerCol }
                                }
                                Label { text: modelData.columns; Layout.alignment: Qt.AlignHCenter; font.pixelSize: 10 }
                                Label { text: modelData.name; Layout.alignment: Qt.AlignHCenter; font.pixelSize: 10; elide: Text.ElideRight; Layout.fillWidth: true; horizontalAlignment: Text.AlignHCenter }
                            }
                        }
                    }
                }

                // 3. Row Share Pie Chart (Simulated with Canvas)
                Item {
                    Canvas {
                        id: pieCanvas
                        anchors.centerIn: parent
                        width: Math.min(parent.width, parent.height) * 0.8
                        height: width
                        property var tables: analysisDialog.stats.tables || []
                        
                        onTablesChanged: requestPaint()
                        onPaint: {
                            var ctx = getContext("2d");
                            ctx.reset();
                            var total = 0;
                            for(var i=0; i<tables.length; i++) total += tables[i].rows;
                            if(total === 0) return;

                            var startAngle = 0;
                            var colors = ["#3498db", "#e74c3c", "#2ecc71", "#f1c40f", "#9b59b6", "#1abc9c", "#e67e22", "#34495e"];

                            for(var i=0; i<tables.length; i++) {
                                var portion = tables[i].rows / total;
                                var endAngle = startAngle + portion * Math.PI * 2;
                                
                                ctx.beginPath();
                                ctx.moveTo(width/2, height/2);
                                ctx.arc(width/2, height/2, width/2, startAngle, endAngle);
                                ctx.closePath();
                                ctx.fillStyle = colors[i % colors.length];
                                ctx.fill();
                                
                                startAngle = endAngle;
                            }
                        }
                    }
                    // Legend
                    ColumnLayout {
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        spacing: 5
                        Repeater {
                            model: analysisDialog.stats.tables || []
                            delegate: RowLayout {
                                Rectangle {
                                    width: 12; height: 12
                                    color: ["#3498db", "#e74c3c", "#2ecc71", "#f1c40f", "#9b59b6", "#1abc9c", "#e67e22", "#34495e"][index % 8]
                                }
                                Label { text: modelData.name + " (" + modelData.rows + ")"; font.pixelSize: 10 }
                            }
                        }
                    }
                }
            }
        }
    }

    Connections {
        target: myBackendModel
        function onTableListChanged(tables) {
            window.currentTables = tables
            if (!window.selectedBrowseTable && tables && tables.length > 0) {
                window.selectedBrowseTable = tables[0]
                myBackendModel.updateTable(window.selectedBrowseTable)
            }
            window.reloadDbObjects()
        }
    }

    ListModel { id: dbObjectsModel }
    ListModel { id: columnsModel }
    ListModel { id: indexesModel }

    function reloadDbObjects() {
        dbObjectsModel.clear()
        if (!myBackendModel.databaseOpen) return
        var objs = myBackendModel.listDbObjects()
        for (var i = 0; i < objs.length; i++) {
            dbObjectsModel.append(objs[i])
        }

        if (!window.selectedStructureName && dbObjectsModel.count > 0) {
            var first = null
            var firstIndex = 0
            for (var j = 0; j < dbObjectsModel.count; j++) {
                var it = dbObjectsModel.get(j)
                if (it.type === "table" || it.type === "view") {
                    first = it
                    firstIndex = j
                    break
                }
            }
            if (first === null) {
                first = dbObjectsModel.get(0)
                firstIndex = 0
            }
            structureList.currentIndex = firstIndex
            window.selectedStructureName = first.name
            window.selectedStructureType = first.type
            window.loadStructureFor(first)
        }
    }

    function loadStructureFor(item) {
        columnsModel.clear()
        indexesModel.clear()
        if (!item || (item.type !== "table" && item.type !== "view")) return

        var cols = myBackendModel.tableColumns(item.name)
        for (var i = 0; i < cols.length; i++) {
            columnsModel.append(cols[i])
        }

        if (item.type === "table") {
            var idxs = myBackendModel.tableIndexes(item.name)
            for (var j = 0; j < idxs.length; j++) {
                indexesModel.append(idxs[j])
            }
        }
    }

    function enterDataPage() {
        if (!myBackendModel.databaseOpen) return
        if (!window.selectedBrowseTable && window.currentTables && window.currentTables.length > 0) {
            window.selectedBrowseTable = window.currentTables[0]
        }
        if (window.selectedBrowseTable) {
            myBackendModel.updateTable(window.selectedBrowseTable)
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TabBar {
            id: topTabs
            Layout.fillWidth: true
            currentIndex: 0

            TabButton { text: "结构" }
            TabButton { text: "数据" }
            TabButton { text: "SQL" }

            onCurrentIndexChanged: {
                if (currentIndex === 1) window.enterDataPage()
                if (currentIndex === 0) window.reloadDbObjects()
            }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: topTabs.currentIndex

            Item {
                RowLayout {
                    anchors.fill: parent
                    spacing: 0

                    Rectangle {
                        Layout.preferredWidth: 320
                        Layout.fillHeight: true
                        color: "#2c3e50"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 12

                            Label {
                                text: "数据库对象"
                                color: "white"
                                font.bold: true
                            }

                            ListView {
                                id: structureList
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                model: dbObjectsModel
                                delegate: ItemDelegate {
                                    width: ListView.view.width
                                    contentItem: Text {
                                        text: (model.type ? model.type.toUpperCase() : "") + "  " + model.name
                                        color: highlighted ? "white" : "#bdc3c7"
                                        elide: Text.ElideRight
                                    }
                                    highlighted: ListView.isCurrentItem
                                    background: Rectangle {
                                        color: highlighted ? "#3498db" : "transparent"
                                    }
                                    onClicked: {
                                        structureList.currentIndex = index
                                        window.selectedStructureName = model.name
                                        window.selectedStructureType = model.type
                                        window.loadStructureFor(model)
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        acceptedButtons: Qt.RightButton
                                        onClicked: {
                                            structureList.currentIndex = index
                                            window.selectedStructureName = model.name
                                            window.selectedStructureType = model.type
                                            window.loadStructureFor(model)
                                            structureContextMenu.objName = model.name
                                            structureContextMenu.objType = model.type
                                            structureContextMenu.popup()
                                        }
                                    }
                                }

                                Menu {
                                    id: structureContextMenu
                                    property string objName: ""
                                    property string objType: ""

                                    Action {
                                        text: "浏览数据"
                                        enabled: structureContextMenu.objType === "table" || structureContextMenu.objType === "view"
                                        onTriggered: {
                                            window.selectedBrowseTable = structureContextMenu.objName
                                            myBackendModel.updateTable(structureContextMenu.objName)
                                            topTabs.currentIndex = 1
                                        }
                                    }
                                    MenuSeparator { }
                                    Action {
                                        text: "导出结构 SQL..."
                                        onTriggered: {
                                            ddlArea.text = myBackendModel.objectSql(structureContextMenu.objName)
                                            ddlArea.selectAll()
                                            ddlArea.copy()
                                            ddlArea.deselect()
                                        }
                                    }
                                    Action {
                                        text: "重命名..."
                                        enabled: structureContextMenu.objType === "table"
                                        onTriggered: {
                                            window.selectedStructureName = structureContextMenu.objName
                                            renameTableDialog.open()
                                        }
                                    }
                                    Action {
                                        text: "删除..."
                                        enabled: structureContextMenu.objType === "table"
                                        onTriggered: {
                                            window.selectedStructureName = structureContextMenu.objName
                                            dropTableDialog.open()
                                        }
                                    }
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        color: "white"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 12

                            RowLayout {
                                Layout.fillWidth: true
                                Label {
                                    Layout.fillWidth: true
                                    text: window.selectedStructureName
                                        ? (window.selectedStructureType.toUpperCase() + "  " + window.selectedStructureName)
                                        : "未选择对象"
                                    font.bold: true
                                }
                                Button {
                                    text: "复制 DDL"
                                    enabled: window.selectedStructureName && window.selectedStructureName.length > 0
                                    onClicked: {
                                        ddlArea.selectAll()
                                        ddlArea.copy()
                                        ddlArea.deselect()
                                    }
                                }
                                Button {
                                    text: "添加列"
                                    enabled: myBackendModel.databaseOpen && window.selectedStructureType === "table"
                                    onClicked: addColumnDialog.open()
                                }
                                Button {
                                    text: "重命名表"
                                    enabled: myBackendModel.databaseOpen && window.selectedStructureType === "table"
                                    onClicked: renameTableDialog.open()
                                }
                                Button {
                                    text: "刷新"
                                    enabled: myBackendModel.databaseOpen
                                    onClicked: window.reloadDbObjects()
                                }
                            }

                            SplitView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                orientation: Qt.Vertical
                                visible: myBackendModel.databaseOpen

                                GroupBox {
                                    title: "列"
                                    SplitView.fillHeight: true
                                    SplitView.preferredHeight: 260

                                    ColumnLayout {
                                        anchors.fill: parent
                                        spacing: 6

                                        RowLayout {
                                            Layout.fillWidth: true
                                            spacing: 12
                                            Label { text: "名称"; Layout.preferredWidth: 220; font.bold: true }
                                            Label { text: "类型"; Layout.preferredWidth: 140; font.bold: true }
                                            Label { text: "NN"; Layout.preferredWidth: 40; font.bold: true }
                                            Label { text: "PK"; Layout.preferredWidth: 40; font.bold: true }
                                            Label { text: "默认值"; Layout.fillWidth: true; font.bold: true }
                                        }

                                        ListView {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            clip: true
                                            model: columnsModel
                                            delegate: Rectangle {
                                                width: ListView.view.width
                                                height: model.fkTable && model.fkTable.length > 0 ? 48 : 34
                                                color: index % 2 === 0 ? "#ffffff" : "#f7f7f7"
                                                
                                                MouseArea {
                                                    anchors.fill: parent
                                                    acceptedButtons: Qt.RightButton
                                                    onClicked: {
                                                        columnContextMenu.colName = model.name
                                                        columnContextMenu.popup()
                                                    }
                                                }
                                                
                                                RowLayout {
                                                    anchors.fill: parent
                                                    anchors.leftMargin: 6
                                                    anchors.rightMargin: 6
                                                    spacing: 12
                                                    ColumnLayout {
                                                        Layout.preferredWidth: 220
                                                        spacing: 2
                                                        Label { text: model.name; elide: Text.ElideRight }
                                                        Label {
                                                            text: model.fkTable && model.fkTable.length > 0 ? ("FK → " + model.fkTable + "." + model.fkColumn) : ""
                                                            visible: model.fkTable && model.fkTable.length > 0
                                                            color: Material.primary
                                                            font.underline: true
                                                            elide: Text.ElideRight
                                                            MouseArea {
                                                                anchors.fill: parent
                                                                cursorShape: Qt.PointingHandCursor
                                                                onClicked: {
                                                                    topTabs.currentIndex = 1
                                                                    window.selectedBrowseTable = model.fkTable
                                                                    myBackendModel.updateTable(model.fkTable)
                                                                }
                                                            }
                                                        }
                                                    }
                                                    Label { text: model.type; Layout.preferredWidth: 140; elide: Text.ElideRight }
                                                    Label { text: model.notnull ? "1" : "0"; Layout.preferredWidth: 40; horizontalAlignment: Text.AlignHCenter }
                                                    Label { text: model.pk ? "1" : "0"; Layout.preferredWidth: 40; horizontalAlignment: Text.AlignHCenter }
                                                    Label { text: model.defaultValue === null ? "" : model.defaultValue; Layout.fillWidth: true; elide: Text.ElideRight }
                                                }
                                            }
                                        }
                                    }

                                    Menu {
                                        id: columnContextMenu
                                        property string colName: ""
                                        Action {
                                            text: "重命名列..."
                                            enabled: window.selectedStructureType === "table"
                                            onTriggered: {
                                                renameColumnDialog.tableName = window.selectedStructureName
                                                renameColumnDialog.oldColName = columnContextMenu.colName
                                                renameColumnDialog.open()
                                            }
                                        }
                                        Action {
                                            text: "删除列..."
                                            enabled: window.selectedStructureType === "table"
                                            onTriggered: {
                                                dropColumnDialog.tableName = window.selectedStructureName
                                                dropColumnDialog.colName = columnContextMenu.colName
                                                dropColumnDialog.open()
                                            }
                                        }
                                    }
                                }

                                GroupBox {
                                    title: "索引"
                                    SplitView.fillHeight: true

                                    ListView {
                                        anchors.fill: parent
                                        clip: true
                                        model: indexesModel
                                        delegate: Rectangle {
                                            width: ListView.view.width
                                            height: 56
                                            color: index % 2 === 0 ? "#ffffff" : "#f7f7f7"
                                            ColumnLayout {
                                                anchors.fill: parent
                                                anchors.leftMargin: 8
                                                anchors.rightMargin: 8
                                                spacing: 2
                                                Label {
                                                    text: model.name + (model.unique ? "  (UNIQUE)" : "")
                                                    font.bold: true
                                                    elide: Text.ElideRight
                                                }
                                                Label {
                                                    text: {
                                                        var cols = []
                                                        if (model.columns) {
                                                            for (var i = 0; i < model.columns.length; i++) cols.push(model.columns[i].name)
                                                        }
                                                        return cols.length ? cols.join(", ") : ""
                                                    }
                                                    elide: Text.ElideRight
                                                    color: "#666666"
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            GroupBox {
                                title: "SQL"
                                Layout.fillWidth: true
                                Layout.preferredHeight: 160
                                visible: myBackendModel.databaseOpen

                                TextArea {
                                    id: ddlArea
                                    anchors.fill: parent
                                    readOnly: true
                                    wrapMode: TextArea.Wrap
                                    text: window.selectedStructureName ? myBackendModel.objectSql(window.selectedStructureName) : ""
                                }
                            }

                            Label {
                                Layout.fillWidth: true
                                visible: !myBackendModel.databaseOpen
                                text: "未加载数据库：使用“文件 → 打开数据库...”选择一个 SQLite 文件。"
                                color: "#666666"
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }
            }

            Item {
                RowLayout {
                    anchors.fill: parent
                    spacing: 0

                    Rectangle {
                        Layout.preferredWidth: 260
                        Layout.fillHeight: true
                        color: "#2c3e50"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 12

                            Label {
                                text: "数据表"
                                color: "white"
                                font.bold: true
                            }

                            ListView {
                                id: tableList
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                model: window.currentTables
                                clip: true
                                delegate: ItemDelegate {
                                    width: ListView.view.width
                                    contentItem: Text {
                                        text: modelData
                                        color: highlighted ? "white" : "#bdc3c7"
                                        elide: Text.ElideRight
                                    }
                                    highlighted: modelData === window.selectedBrowseTable
                                    background: Rectangle {
                                        color: highlighted ? "#3498db" : "transparent"
                                    }
                                    onClicked: {
                                        window.selectedBrowseTable = modelData
                                        window.editingRow = -1
                                        window.editingColumn = -1
                                        myBackendModel.updateTable(modelData)
                                    }
                                    
                                    MouseArea {
                                        anchors.fill: parent
                                        acceptedButtons: Qt.RightButton
                                        onClicked: {
                                            tableContextMenu.tableName = modelData
                                            tableContextMenu.popup()
                                        }
                                    }
                                }

                                Menu {
                                    id: tableContextMenu
                                    property string tableName: ""
                                    Action {
                                        text: "浏览数据"
                                        onTriggered: {
                                            window.selectedBrowseTable = tableContextMenu.tableName
                                            myBackendModel.updateTable(tableContextMenu.tableName)
                                            topTabs.currentIndex = 1
                                        }
                                    }
                                    Action {
                                        text: "查看结构"
                                        onTriggered: {
                                            window.selectedStructureType = "table"
                                            window.selectedStructureName = tableContextMenu.tableName
                                            window.loadStructureFor({type: "table", name: tableContextMenu.tableName})
                                            topTabs.currentIndex = 0
                                        }
                                    }
                                    MenuSeparator { }
                                    Action {
                                        text: "导出 CSV..."
                                        onTriggered: {
                                            window.selectedBrowseTable = tableContextMenu.tableName
                                            exportCsvDialog.mode = "table"
                                            exportCsvDialog.open()
                                        }
                                    }
                                    Action {
                                        text: "导出 JSON..."
                                        onTriggered: {
                                            window.selectedBrowseTable = tableContextMenu.tableName
                                            exportJsonDialog.mode = "table"
                                            exportJsonDialog.open()
                                        }
                                    }
                                    MenuSeparator { }
                                    Action {
                                        text: "重命名..."
                                        onTriggered: {
                                            window.selectedStructureName = tableContextMenu.tableName
                                            renameTableDialog.open()
                                        }
                                    }
                                    Action {
                                        text: "删除表..."
                                        onTriggered: {
                                            window.selectedStructureName = tableContextMenu.tableName
                                            dropTableDialog.open()
                                        }
                                    }
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        color: "white"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 10

                            Flickable {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 50
                                contentWidth: toolbarRow.implicitWidth
                                contentHeight: 50
                                clip: true
                                ScrollBar.horizontal: ScrollBar {}

                                RowLayout {
                                    id: toolbarRow
                                    height: 50
                                    spacing: 10

                                    Button {
                                        text: "+"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.canEdit
                                        onClicked: myBackendModel.addRow()
                                    }
                                    Button {
                                        text: "-"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.canEdit && browseTableView.selectionRow >= 0
                                        onClicked: myBackendModel.deleteRow(browseTableView.selectionRow)
                                    }
                                    Button {
                                        text: "提交"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.canEdit && myBackendModel.hasPendingChanges
                                        onClicked: myBackendModel.commitChanges()
                                    }
                                    Button {
                                        text: "回滚"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.canEdit && myBackendModel.hasPendingChanges
                                        onClicked: {
                                            window.editingRow = -1
                                            window.editingColumn = -1
                                            myBackendModel.revertChanges()
                                        }
                                    }

                                    Button {
                                        text: "导出整表 CSV"
                                        enabled: myBackendModel.databaseOpen && window.selectedBrowseTable.length > 0
                                        onClicked: { exportCsvDialog.mode = "table"; exportCsvDialog.open() }
                                    }
                                    Button {
                                        text: "导出整表 JSON"
                                        enabled: myBackendModel.databaseOpen && window.selectedBrowseTable.length > 0
                                        onClicked: { exportJsonDialog.mode = "table"; exportJsonDialog.open() }
                                    }

                                    Item { width: 20 }

                                    Button {
                                        text: "首页"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.currentTable.length > 0 && myBackendModel.pageIndex > 0
                                        onClicked: myBackendModel.firstPage()
                                    }
                                    Button {
                                        text: "上一页"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.currentTable.length > 0 && myBackendModel.pageIndex > 0
                                        onClicked: myBackendModel.prevPage()
                                    }
                                    Button {
                                        text: "下一页"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.currentTable.length > 0 && (myBackendModel.pageIndex + 1) < myBackendModel.pageCount
                                        onClicked: myBackendModel.nextPage()
                                    }
                                    Button {
                                        text: "末页"
                                        enabled: myBackendModel.databaseOpen && myBackendModel.currentTable.length > 0 && (myBackendModel.pageIndex + 1) < myBackendModel.pageCount
                                        onClicked: myBackendModel.lastPage()
                                    }

                                    Label {
                                        text: myBackendModel.currentTable.length > 0
                                            ? ((myBackendModel.pageIndex + 1) + " / " + myBackendModel.pageCount + "  共 " + myBackendModel.totalRows + " 行")
                                            : ""
                                        color: "#666666"
                                    }

                                    ComboBox {
                                        id: pageSizeBox
                                        model: [50, 200, 1000, 5000]
                                        currentIndex: 1
                                        onActivated: myBackendModel.pageSize = parseInt(currentText)
                                    }
                                }
                            }

                            HorizontalHeaderView {
                                id: horizontalHeader
                                syncView: browseTableView
                                Layout.fillWidth: true
                                visible: myBackendModel.databaseOpen
                                delegate: Rectangle {
                                    implicitWidth: Math.max(150, (browseTableView.width - 20) / (myBackendModel.visibleColumnCount || 1))
                                    implicitHeight: 32
                                    color: "#f0f0f0"
                                    border.color: "#d0d0d0"
                                    Text {
                                        anchors.centerIn: parent
                                        text: display
                                        font.bold: true
                                    }
                                }
                            }

                            TableView {
                                id: browseTableView
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                columnSpacing: 1
                                rowSpacing: 1
                                model: myBackendModel
                                visible: myBackendModel.databaseOpen

                                property int selectionRow: -1
                                property int selectionColumn: -1
                                
                                delegate: Rectangle {
                                    implicitWidth: Math.max(150, (browseTableView.width - 20) / (myBackendModel.visibleColumnCount || 1))
                                    implicitHeight: 40
                                    border.color: "#ecf0f1"
                                    color: (browseTableView.selectionRow === row && browseTableView.selectionColumn === column) ? "#e6f4ff" : "white"

                                    Text {
                                        anchors.centerIn: parent
                                        text: display
                                        elide: Text.ElideRight
                                        width: parent.width - 8
                                        horizontalAlignment: Text.AlignHCenter
                                        visible: !(window.editingRow === row && window.editingColumn === column)
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        acceptedButtons: Qt.LeftButton
                                        onClicked: {
                                            browseTableView.selectionRow = row
                                            browseTableView.selectionColumn = column
                                        }
                                        onDoubleClicked: {
                                            if (!myBackendModel.canEdit) return
                                            browseTableView.selectionRow = row
                                            browseTableView.selectionColumn = column
                                            window.editingRow = row
                                            window.editingColumn = column
                                        }
                                    }

                                    TextField {
                                        id: editField
                                        anchors.fill: parent
                                        anchors.margins: 4
                                        visible: window.editingRow === row && window.editingColumn === column
                                        text: display
                                        selectByMouse: true
                                        
                                        Timer {
                                            id: focusTimer
                                            interval: 10
                                            onTriggered: editField.forceActiveFocus()
                                        }

                                        onVisibleChanged: if (visible) focusTimer.start()
                                        
                                        onEditingFinished: {
                                            myBackendModel.setCell(row, column, text)
                                            if (window.editingRow === row && window.editingColumn === column) {
                                                window.editingRow = -1
                                                window.editingColumn = -1
                                            }
                                        }
                                    }
                                }
                            }

                            Label {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                visible: !myBackendModel.databaseOpen
                                text: "未加载数据库：先打开数据库，然后选择左侧表名浏览数据。"
                                color: "#666666"
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }
            }

            Item {
                ColumnLayout {
                    anchors.fill: parent
                    spacing: 10
                    anchors.margins: 12

                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            text: "执行"
                            enabled: myBackendModel.databaseOpen
                            onClicked: myBackendModel.executeSql(sqlInput.text)
                        }
                        Button {
                            text: "导出结果 CSV"
                            enabled: myBackendModel.databaseOpen
                            onClicked: { exportCsvDialog.mode = "current"; exportCsvDialog.open() }
                        }
                        Button {
                            text: "导出结果 JSON"
                            enabled: myBackendModel.databaseOpen
                            onClicked: { exportJsonDialog.mode = "current"; exportJsonDialog.open() }
                        }
                        Button {
                            text: "清空"
                            onClicked: sqlInput.text = ""
                        }
                        Item { Layout.fillWidth: true }
                        Label {
                            text: myBackendModel.lastInfo
                            color: "#2e7d32"
                            visible: myBackendModel.lastInfo && myBackendModel.lastInfo.length > 0
                        }
                        Label {
                            text: myBackendModel.lastError
                            color: "#c62828"
                            visible: myBackendModel.lastError && myBackendModel.lastError.length > 0
                        }
                    }

                    TextArea {
                        id: sqlInput
                        Layout.fillWidth: true
                        Layout.preferredHeight: 160
                        wrapMode: TextArea.Wrap
                        placeholderText: "输入 SQL（SELECT / PRAGMA / INSERT / UPDATE / CREATE ...）"
                    }

                    TableView {
                        id: sqlTableView
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        columnSpacing: 1
                        rowSpacing: 1
                        model: myBackendModel
                        visible: myBackendModel.databaseOpen
                        delegate: Rectangle {
                            implicitWidth: 150
                            implicitHeight: 40
                            border.color: "#ecf0f1"
                            color: "white"
                            Text {
                                anchors.centerIn: parent
                                text: display
                                elide: Text.ElideRight
                            }
                        }
                    }
                    Label {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        visible: !myBackendModel.databaseOpen
                        text: "未加载数据库：先打开数据库，再执行 SQL。"
                        color: "#666666"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.WordWrap
                    }
                }
            }
        }
    }
}
