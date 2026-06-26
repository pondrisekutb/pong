import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: main
    property var scene: game.scene
    property var ball: game.ball
    property var player: game.player
    property var enemy: game.enemy

    title: qsTr("Pong")
    visible: true

    width: scene.size
    height: scene.size
    minimumWidth: scene.size
    maximumWidth: scene.size
    minimumHeight: scene.size
    maximumHeight: scene.size

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true

        onPositionChanged: (mouse) => {
            player.moveX(mouse.x - (playerPaddle.width / 2))
        }
    }

    Shortcut {
        sequence: "Space"
        onActivated: {
            game.togglePause()
        }
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignCenter
            spacing: 10

            Text {
                text: qsTr("Score: ")
                color: "black"
                font.pixelSize: 12
            }

            Text {
                text: scene.score
                font.weight: 700
                font.pixelSize: 12
            }

            Text {
                text: qsTr("Status:")
                color: "black"
                font.pixelSize: 12
            }

            Text {
                text: scene.status
                color: getStatusColor(scene.status)
                font.pixelSize: 12

                function getStatusColor(status) {
                    switch(status) {
                        case "Won":      return "green";
                        case "Lost":     return "red";
                        case "Paused":   return "blue";
                        default:         return "orange";
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignCenter
            spacing: 10
            visible: scene.status !== "Won" && scene.status !== "Lost"

            Text {
                text: (scene.status === "Paused" ? "Resume" : "Pause") + " game using SPACE"
                font.weight: 400
                font.pixelSize: 8
            }
        }

        Button {
            Layout.alignment: Qt.AlignHCenter
            visible: scene.status !== "Playing" && scene.status !== "Paused"
            text: qsTr("Play again")
            onClicked: game.resetGame();
        }
    }

    Rectangle {
        x: ball.x
        y: ball.y
        width: ball.size
        height: ball.size
        color: "red"
        radius: width / 2
    }

    Rectangle {
        id: playerPaddle
        x: player.x
        y: main.height - height - scene.verticalPadding

        width: player.width
        height: player.height

        color: "blue"
    }

    Rectangle {
        id: enemyPaddle
        x: enemy.x
        y: scene.verticalPadding

        width: enemy.width
        height: enemy.height
        color: "lightgray"
    }
}
