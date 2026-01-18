import QtQuick

Image {
    id: cloud

    property int travelDuration: 10000
    property int startDelay: 0
    property int fadeDuration: 1500
    property real randomOpacityValue: 0.8

    opacity: 0
    x: parent.width

    SequentialAnimation {
        loops: Animation.Infinite
        running: true

        // Initial Delay
        PauseAnimation { duration: cloud.startDelay + Math.random() * 2000
        }

        // Set Opacity
        ScriptAction {
                    script: {
                        cloud.randomOpacityValue = 0.3 + Math.random() * 0.5
                    }
                }

        ParallelAnimation {

            // Movement
            NumberAnimation {
                target: cloud
                property: "x"
                from: parent.width
                to: -cloud.width
                duration: cloud.travelDuration
                easing.type: Easing.Linear
            }

            // Fade in / out
            SequentialAnimation {
                NumberAnimation {
                    target: cloud
                    property: "opacity"
                    from: 0
                    to: cloud.randomOpacityValue
                    duration: cloud.fadeDuration
                }
                PauseAnimation {
                    duration: cloud.travelDuration - cloud.fadeDuration * 2
                }
                NumberAnimation {
                    target: cloud
                    property: "opacity"
                    from: cloud.randomOpacityValue
                    to: 0
                }
            }
        }
    }
}
