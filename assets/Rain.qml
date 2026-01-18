import QtQuick

Image {
    id: rain

    property int travelDuration: 10000
    property int startDelay: 0
    property int fadeDuration: travelDuration / 4
    property real randomOpacityValue: 0.8

    opacity: 0
    y: parent.height - rain.height
    width: parent.width

    SequentialAnimation {
        loops: Animation.Infinite
        running: true

        // Initial Delay
        PauseAnimation { duration: rain.startDelay + Math.random() * 1000
        }

        // Set Opacity
        ScriptAction {
                    script: {
                        rain.randomOpacityValue = 0.3 + Math.random() * 0.5
                    }
                }

        ParallelAnimation {

            // Movement
            NumberAnimation {
                target: rain
                property: "y"
                from: -rain.height
                to: parent.height
                duration: rain.travelDuration
                easing.type: Easing.Linear
            }

            // Fade in / out
            SequentialAnimation {
                NumberAnimation {
                    target: rain
                    property: "opacity"
                    from: 0
                    to: rain.randomOpacityValue
                    duration: rain.fadeDuration
                }
                PauseAnimation {
                    duration: rain.travelDuration - rain.fadeDuration * 2
                }
                NumberAnimation {
                    target: rain
                    property: "opacity"
                    from: rain.randomOpacityValue
                    to: 0
                }
            }
        }
    }
}
