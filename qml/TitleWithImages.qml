import QtQuick
import QtQuick.Layouts
import MiniWeatherClient
import QtQuick.Effects
import "../assets" as Assets

Item {

    property ApiManager apiManager

    Image {
        id: skyDefault
        source: "qrc:/images/Sky2.jpg"
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        z: 0
        opacity: 1 - skyPrecip.opacity
    }

    Image {
        id: skyPrecip
        source: "qrc:/images/SkyCloudy.jpg"
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        z: 1
        opacity: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? 1 : 0

        Behavior on opacity { NumberAnimation { duration: 1000 } }
    }

    Image {
        id: sunImage
        z: 1
        source: "qrc:/images/SUNFinal.png"

        width: parent.width * 0.1
        height: width

        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 20

        fillMode: Image.PreserveAspectFit

        opacity: 1 - cloudySunImage.opacity
    }


    Image {
        id: cloudySunImage
        z: 1
        source: "qrc:/images/CloudySunFinal.png"

        width: parent.width * 0.2
        height: width

        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: -45
        anchors.rightMargin: 25

        fillMode: Image.PreserveAspectFit

        opacity: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? 1 : 0

        Behavior on opacity { NumberAnimation { duration: 1000 } }
    }

    MultiEffect {
        anchors.fill: cloudySunImage
        source: cloudySunImage
        z: 1

        brightness: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? -0.25 : 0
        opacity: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? 1 : 0

        Behavior on opacity { NumberAnimation { duration: 1000 } }
    }

    Item {
        id: cloudsDefault
        anchors.fill: parent
        z: 2
        opacity: 1 - rain.opacity

        Assets.Cloud {
            source: "qrc:/images/cloud1.png"
            y: (parent.height - height) / 2
            travelDuration: 12000
            startDelay: 0
        }

        Assets.Cloud {
            source: "qrc:/images/cloud1.png"
            y: (parent.height - height) / 8
            travelDuration: 10000
            startDelay: 3000
        }

        Assets.Cloud {
            source: "qrc:/images/cloud1.png"
            y: (parent.height - height) / 4
            travelDuration: 14000
            startDelay: 6000
        }

        Assets.Cloud {
            source: "qrc:/images/cloud1.png"
            y: (parent.height - height) / 6
            travelDuration: 16000
            startDelay: 9000
        }
    }

    Image {
        id: fieldDefault
        z: 2
        source: "qrc:/images/FieldBG.png"
        height: parent.fillHeight
        width: parent.width
        horizontalAlignment: Qt.AlignHCenter
        Layout.alignment: Qt.AlignHCenter
        anchors.fill: parent
    }

    MultiEffect {
        anchors.fill: fieldDefault
        source: fieldDefault
        z: 3

        brightness: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? -0.25 : 0

        Behavior on brightness {
            NumberAnimation { duration: 1000 }
        }
    }

    Item {
        id: rain
        anchors.fill: parent
        z: 3
        opacity: (apiManager && Number(apiManager.precipitationMmValue) > 0) ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 1000 } }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            travelDuration: 4500
            startDelay: 0
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 50
            travelDuration: 4000
            startDelay: 500
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 40
            travelDuration: 4000
            startDelay: 750
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 20
            travelDuration: 4500
            startDelay: 1250
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            travelDuration: 4500
            startDelay: 50
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: -50
            travelDuration: 3000
            startDelay: 400
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: -40
            travelDuration: 3500
            startDelay: 800
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: -20
            travelDuration: 4000
            startDelay: 1000
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            travelDuration: 4500
            startDelay: 3500
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 150
            travelDuration: 4000
            startDelay: 3000
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 100
            travelDuration: 5500
            startDelay: 2500
        }

        Assets.Rain {
            source: "qrc:/images/RAIN.png"
            x: 20
            travelDuration: 5000
            startDelay: 2000
        }
    }
}
