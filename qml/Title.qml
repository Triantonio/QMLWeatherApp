import QtQuick
import QtQuick.Layouts

Item {

   // width: 160
   // height: 160

        Rectangle {
            id: skyRectangle
            anchors.fill: parent
            z: 0
            gradient: Gradient {
                GradientStop {
                    position: 0
                    color: "lightsteelblue"
                }
                GradientStop {
                    position: 1
                    color: "blue"
                }
            }

            Rectangle {
                id: grassRectangle
                height: parent.height / 4
                width: parent.width
                z: 0
                anchors.bottom: parent.bottom
                gradient: Gradient {
                    GradientStop {
                        position: 0
                        color: "#5f9ea0"
                    }
                    GradientStop {
                        position: 1
                        color: "#006400"
                    }
                }
            }
        }

        Item {
                anchors.fill: parent
                z: 1

                TitleCloud {
                    source: "cloud1.png"
                    y: (parent.height - height) / 2
                    travelDuration: 12000
                    startDelay: 0
                }

                TitleCloud {
                    source: "cloud1.png"
                    y: (parent.height - height) / 8
                    travelDuration: 10000
                    startDelay: 3000
                }

                TitleCloud {
                    source: "cloud1.png"
                    y: (parent.height - height) / 4
                    travelDuration: 14000
                    startDelay: 6000
                }

                TitleCloud {
                    source: "cloud1.png"
                    y: (parent.height - height) / 6
                    travelDuration: 16000
                    startDelay: 9000
                }
            }

        Rectangle {
            id: sunRectangle
            height: 100
            width: 100
            radius: 100
            z: 2

            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: 50

            gradient: Gradient {
                GradientStop {position: 0; color: "#f0e68c"}
                GradientStop {position: 1; color: "#daa520"}
            }
        }
}
