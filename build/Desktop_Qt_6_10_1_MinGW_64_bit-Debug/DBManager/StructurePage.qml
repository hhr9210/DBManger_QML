import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    required property var backend

    property string selectedName: ""
    property string selectedType: ""

    ListModel { id: dbObjectsModel }
    ListModel { id: columnsModel }
    ListModel { id: indexesModel }

    function reloadDbObjects() {
        dbObjectsModel.clear()
        columnsModel.clear()
        indexesModel.clear()

        if (!backend.databaseOpen) return
        var objs = backend.listDbObjects()
        for (var i = 0; i < objs.length; i++) dbObjectsModel.append(objs[i])

        if (!root.selectedName && dbObjectsModel.count > 0) {
            var firstIndex = 0
            for (var j = 0; j < dbObjectsModel.count; j++) {
                var it = dbObjectsModel.get(j)
                if (it.type === "table" || it.type === "view") {
                    firstIndex = j
                    break
                }
            }
            objectList.currentIndex = firstIndex
            var picked = dbObjectsModel.get(firstIndex)
            root.selectedName = picked.name
            root.selectedType = picked.type
            loadStructureFor(picked)
        }
    }

    function loadStructureFor(item) {
        columnsModel.clear()
        indexesModel.clear()
        if (!item || (item.type !== "table" && item.type !== "view")) return

        var cols = backend.tableColumns(item.name)
        for (var i = 0; i < cols.length; i++) columnsModel.append(cols[i])

        if (item.type === "table") {
            var idxs = backend.tableIndexes(item.name)
            for (var j = 0; j < idxs.length; j++) indexesModel.append(idxs[j])
        }
    }

    Connections {
        target: backend
        function onDatabaseOpenChanged() { root.reloadDbObjects() }
        function onTableListChanged(_) { root.reloadDbObjects() }
    }

    Component.onCompleted: reloadDbObjects()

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

                Label { text: "数据库对象"; color: "white"; font.bold: true }

                ListView {
                    id: objectList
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
                        background: Rectangle { color: highlighted ? "#3498db" : "transparent" }
                        onClicked: {
                            objectList.currentIndex = index
                            root.selectedName = model.name
                            root.selectedType = model.type
                            root.loadStructureFor(model)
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
                        text: root.selectedName ? (root.selectedType.toUpperCase() + "  " + root.selectedName) : "未选择对象"
                        font.bold: true
                        elide: Text.ElideRight
                    }
                    Button { text: "刷新"; enabled: backend.databaseOpen; onClicked: root.reloadDbObjects() }
                }

                SplitView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    orientation: Qt.Vertical
                    visible: backend.databaseOpen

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
                                    height: 34
                                    color: index % 2 === 0 ? "#ffffff" : "#f7f7f7"
                                    RowLayout {
                                        anchors.fill: parent
                                        anchors.leftMargin: 6
                                        anchors.rightMargin: 6
                                        spacing: 12
                                        Label { text: model.name; Layout.preferredWidth: 220; elide: Text.ElideRight }
                                        Label { text: model.type; Layout.preferredWidth: 140; elide: Text.ElideRight }
                                        Label { text: model.notnull ? "1" : "0"; Layout.preferredWidth: 40; horizontalAlignment: Text.AlignHCenter }
                                        Label { text: model.pk ? "1" : "0"; Layout.preferredWidth: 40; horizontalAlignment: Text.AlignHCenter }
                                        Label { text: model.defaultValue === null ? "" : model.defaultValue; Layout.fillWidth: true; elide: Text.ElideRight }
                                    }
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
                                    Label { text: model.name + (model.unique ? "  (UNIQUE)" : ""); font.bold: true; elide: Text.ElideRight }
                                    Label {
                                        text: {
                                            var cols = []
                                            if (model.columns) for (var i = 0; i < model.columns.length; i++) cols.push(model.columns[i].name)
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
                    visible: backend.databaseOpen

                    TextArea {
                        anchors.fill: parent
                        readOnly: true
                        wrapMode: TextArea.Wrap
                        text: root.selectedName ? backend.objectSql(root.selectedName) : ""
                    }
                }

                Label {
                    Layout.fillWidth: true
                    visible: !backend.databaseOpen
                    text: "未加载数据库：使用“文件 → 打开数据库...”选择一个 SQLite 文件。"
                    color: "#666666"
                    wrapMode: Text.WordWrap
                }
            }
        }
    }
}

