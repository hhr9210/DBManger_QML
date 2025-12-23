import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Item {
    id: root
    required property var backend

    FileDialog {
        id: exportCsvDialog
        title: "导出 CSV"
        fileMode: FileDialog.SaveFile
        nameFilters: ["CSV 文件 (*.csv)", "所有文件 (*)"]
        defaultSuffix: "csv"
        onAccepted: backend.exportCurrentToCsv(selectedFile)
    }

    FileDialog {
        id: exportJsonDialog
        title: "导出 JSON"
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON 文件 (*.json)", "所有文件 (*)"]
        defaultSuffix: "json"
        onAccepted: backend.exportCurrentToJson(selectedFile)
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10
        anchors.margins: 12

        RowLayout {
            Layout.fillWidth: true
            Button { text: "执行"; enabled: backend.databaseOpen; onClicked: backend.executeSql(sqlInput.text) }
            Button { text: "清空"; onClicked: sqlInput.text = "" }
            Button { text: "导出 CSV"; enabled: backend.databaseOpen; onClicked: exportCsvDialog.open() }
            Button { text: "导出 JSON"; enabled: backend.databaseOpen; onClicked: exportJsonDialog.open() }
            Item { Layout.fillWidth: true }
        }

        TextArea {
            id: sqlInput
            Layout.fillWidth: true
            Layout.preferredHeight: 160
            wrapMode: TextArea.Wrap
            placeholderText: "输入 SQL（SELECT / PRAGMA / INSERT / UPDATE / CREATE ...）"
        }

        TableView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            columnSpacing: 1
            rowSpacing: 1
            model: backend
            visible: backend.databaseOpen
            delegate: Rectangle {
                implicitWidth: 150
                implicitHeight: 36
                border.color: "#ecf0f1"
                color: "white"
                Text { anchors.centerIn: parent; text: display; elide: Text.ElideRight }
            }
        }

        Label {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: !backend.databaseOpen
            text: "未加载数据库：先打开数据库，再执行 SQL。"
            color: "#666666"
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
        }
    }
}
