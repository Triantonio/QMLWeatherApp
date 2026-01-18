import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import MiniWeatherClient

Window {
    id: window
    visible: true
    title: qsTr("MiniWeatherClient")
    visibility: Window.Maximized

    property string requestCommandString: ""

    ApiManager {
        id: apiManager

        onRequestEmitted: requestCommand => requestCommandString = requestCommand
    }

    TitleWithImages {
        id: titleWithImages
        width: parent.width
        height: parent.height
        apiManager: apiManager
    }

    ColumnLayout {
        id: columnLayout
        anchors.fill: parent
        anchors.margins: 5

        RowLayout {
            Layout.alignment: Qt.AlignTop

            TextField {
                id: enterCityTextField

                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                height: 100
                width: 100
                placeholderText: qsTr("Enter City")
                focus: true

                Keys.onEnterPressed: apiRequested()
                Keys.onReturnPressed: apiRequested()
            }

            Button {
                id: searchButton
                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop

                text: "Search"

                onClicked: {
                    apiRequested()
                }
            }
        }

        Text {
            id: apiRequestCount
            font.pixelSize: 18
            color: "white"

            Layout.alignment: Qt.AlignLeft | Qt.AlignBottom
            Layout.preferredHeight: 100
            Layout.preferredWidth: 100

            text: "Total API Request: " + apiManager.apiRequestGenerated + "/500"
        }

        ListModel {
            id: labelsModel
            ListElement { label: qsTr("Feels Like (ºC)") }
            ListElement { label: qsTr("Temperature (ºC)") }
            ListElement { label: qsTr("Max Temperature (ºC)") }
            ListElement { label: qsTr("Min Temperature (ºC)") }
            ListElement { label: qsTr("Humidity (%)") }
            ListElement { label: qsTr("Observation Time (hh:mm:ss)") }
            ListElement { label: qsTr("Precipitation (mm)") }
            ListElement { label: qsTr("Pressure (mb)") }
            ListElement { label: qsTr("UV") }
            ListElement { label: qsTr("Weather Description") }
            ListElement { label: qsTr("Wind Direction") }
            ListElement { label: qsTr("Wind Speed (km/h)") }
        }

        GridLayout {
            id: weatherValuesGridLayout

            Layout.alignment: Qt.AlignBottom
            columns: 12
            rows: 2
            rowSpacing: 5
            columnSpacing: 18
            uniformCellHeights: true

            Repeater {
                model: labelsModel

                Text {
                    font.pixelSize: 18
                    color: "white"
                    text: model.label
                    horizontalAlignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                }
            }

            Repeater {
                model: apiManager.weatherValues

                Text {
                    font.pixelSize: 24
                    color: "white"
                    font.bold: true

                    text: modelData

                    horizontalAlignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                }
            }
        }
    }

    function apiRequested() {
        console.log(enterCityTextField.text)
        apiManager.generateApiRequest(enterCityTextField.text, 1)
        apiManager.apiRequestGenerated++
    }
}
