import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import QtCharts

Item {
    id: root
    required property var backend
    required property var tables

    property string selectedTable: ""
    property string chartMode: "hist"

    ListModel { id: columnModel }

    function pickFirstTable() {
        if (!backend.databaseOpen) return
        if (!root.selectedTable && root.tables && root.tables.length > 0) root.selectedTable = root.tables[0]
        if (root.selectedTable) backend.updateTable(root.selectedTable)
    }

    function reloadColumns() {
        columnModel.clear()
        var cols = backend.currentColumnNames()
        for (var i = 0; i < cols.length; i++) columnModel.append({ name: cols[i], index: i })
        if (columnModel.count > 0) columnCombo.currentIndex = 0
    }

    function renderHistogram() {
        if (!backend.databaseOpen) return
        var idx = columnModel.count > 0 ? columnModel.get(columnCombo.currentIndex).index : -1
        var data = backend.chartHistogram(idx, binsSpin.value)
        if (!data || data.length === 0) {
            histSet.values = []
            histAxisX.categories = []
            axisY.max = 1
            return
        }
        var labels = []
        var values = []
        var maxV = 0
        for (var i = 0; i < data.length; i++) {
            labels.push(data[i].label)
            values.push(data[i].value)
            if (data[i].value > maxV) maxV = data[i].value
        }
        histAxisX.categories = labels
        histSet.values = values
        axisY.max = Math.max(1, maxV)
        root.chartMode = "hist"
    }

    function renderPie() {
        if (!backend.databaseOpen) return
        var idx = columnModel.count > 0 ? columnModel.get(columnCombo.currentIndex).index : -1
        var data = backend.chartPie(idx, pieLimitSpin.value)
        pieSeries.clear()
        if (!data || data.length === 0) return
        for (var i = 0; i < data.length; i++) pieSeries.append(data[i].label, data[i].value)
        root.chartMode = "pie"
    }

    Connections {
        target: backend
        function onDatabaseOpenChanged() { root.pickFirstTable(); root.reloadColumns() }
        function onModelReset() { root.reloadColumns() }
    }

    onTablesChanged: pickFirstTable()
    Component.onCompleted: pickFirstTable()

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

                Label { text: "数据表"; color: "white"; font.bold: true }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: root.tables
                    delegate: ItemDelegate {
                        width: ListView.view.width
                        contentItem: Text {
                            text: modelData
                            color: highlighted ? "white" : "#bdc3c7"
                            elide: Text.ElideRight
                        }
                        highlighted: modelData === root.selectedTable
                        background: Rectangle { color: highlighted ? "#3498db" : "transparent" }
                        onClicked: {
                            root.selectedTable = modelData
                            backend.updateTable(modelData)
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
                anchors.margins: 12
                spacing: 10

                RowLayout {
                    Layout.fillWidth: true
                    Label { text: root.selectedTable ? ("表： " + root.selectedTable) : "未选择表"; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
                    Button { text: "导出 CSV"; enabled: backend.databaseOpen; onClicked: exportCsvDialog.open() }
                    Button { text: "导出 JSON"; enabled: backend.databaseOpen; onClicked: exportJsonDialog.open() }
                }

                SplitView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    orientation: Qt.Vertical
                    visible: backend.databaseOpen

                    GroupBox {
                        title: "数据预览"
                        SplitView.fillHeight: true
                        SplitView.preferredHeight: 360

                        TableView {
                            anchors.fill: parent
                            clip: true
                            columnSpacing: 1
                            rowSpacing: 1
                            model: backend
                            delegate: Rectangle {
                                implicitWidth: 150
                                implicitHeight: 36
                                border.color: "#ecf0f1"
                                color: "white"
                                Text { anchors.centerIn: parent; text: display; elide: Text.ElideRight }
                            }
                        }
                    }

                    GroupBox {
                        title: "统计图表"
                        SplitView.fillHeight: true

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 8

                            RowLayout {
                                Layout.fillWidth: true
                                ComboBox {
                                    id: columnCombo
                                    Layout.fillWidth: true
                                    model: columnModel
                                    textRole: "name"
                                    enabled: columnModel.count > 0
                                }
                                Button { text: "直方图"; enabled: columnModel.count > 0; onClicked: root.renderHistogram() }
                                SpinBox { id: binsSpin; from: 5; to: 50; value: 10; editable: true; enabled: root.chartMode === "hist" }
                                Button { text: "饼图"; enabled: columnModel.count > 0; onClicked: root.renderPie() }
                                SpinBox { id: pieLimitSpin; from: 3; to: 30; value: 10; editable: true; enabled: root.chartMode === "pie" }
                            }

                            ChartView {
                                id: chart
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                antialiasing: true
                                legend.visible: true

                                ValueAxis { id: axisY; min: 0; max: 1 }
                                BarCategoryAxis { id: histAxisX; categories: [] }

                                BarSeries {
                                    id: barSeries
                                    axisX: histAxisX
                                    axisY: axisY
                                    visible: root.chartMode === "hist"
                                    BarSet { id: histSet; label: "Count"; values: [] }
                                }

                                PieSeries {
                                    id: pieSeries
                                    visible: root.chartMode === "pie"
                                }
                            }
                        }
                    }
                }

                Label {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    visible: !backend.databaseOpen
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
