import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    id: window
    width: 440
    height: 450
    visible: true
    title: "ExoID C++ / QML"

    Rectangle {
        anchors.fill: parent
        color: "#101010"

        Column {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

            // ==================== VIDEO AREA ====================
            Rectangle {
                id: videoArea
                width: parent.width
                height: 200
                radius: 16
                color: "#202020"
                border.color: "#444"
                border.width: 1

                // 실제 영상
                Image {
                    id: videoView
                    anchors.fill: parent
                    anchors.margins: 4
                    fillMode: Image.PreserveAspectFit
                    cache: false
                    source: "image://camera/live?" + appController.frameVersion
                }

                // 프레임 정보 디버그 텍스트
                Text {
                    anchors.left: parent.left
                    anchors.top: parent.top
                    text: "fw=" + appController.frameWidth +
                          ", fh=" + appController.frameHeight +
                          ", wlY=" + appController.waterLevelY
                    color: "white"
                    font.pixelSize: 10
                }

                // === 공통: 영상이 실제로 차지하는 영역 정보 ===
                // (PreserveAspectFit 이라서 videoArea와 다를 수 있음)
                property real imgW: videoView.paintedWidth
                property real imgH: videoView.paintedHeight
                property real imgX: (videoArea.width  - imgW) / 2
                property real imgY: (videoArea.height - imgH) / 2

                // 프레임 → 화면 변환 스케일
                property real imgScale: (appController.frameWidth > 0 && appController.frameHeight > 0)
                                        ? Math.min(
                                              imgW / appController.frameWidth,
                                              imgH / appController.frameHeight
                                          )
                                        : 1.0

                // ==================== ROI BOX (노란 박스) ====================
                // 프레임 기준 100x100 중앙 ROI를 화면에 그려줌
                property int roiWidthFrame: 100
                property int roiHeightFrame: 100

                Rectangle {
                    id: roiBox
                    visible: appController.frameWidth > 0 && appController.frameHeight > 0
                    color: "transparent"
                    border.color: "yellow"
                    border.width: 2

                    // 프레임 좌표계에서 중앙 ROI 위치
                    property int frameCx: appController.frameWidth / 2
                    property int frameCy: appController.frameHeight / 2
                    property int frameRoiX: frameCx - videoArea.roiWidthFrame / 2
                    property int frameRoiY: frameCy - videoArea.roiHeightFrame / 2

                    // 화면 좌표계로 변환
                    width:  videoArea.roiWidthFrame  * videoArea.imgScale
                    height: videoArea.roiHeightFrame * videoArea.imgScale

                    x: videoArea.imgX + frameRoiX * videoArea.imgScale
                    y: videoArea.imgY + frameRoiY * videoArea.imgScale
                }

                // ==================== WATER LEVEL LINE (초록선) ====================
                Rectangle {
                    id: waterLine
                    visible: appController.frameHeight > 0 && appController.waterLevelY >= 0
                    color: "lime"
                    height: 2
                    width: videoArea.imgW  // 영상 폭 만큼만

                    x: videoArea.imgX
                    y: videoArea.imgY + appController.waterLevelY * videoArea.imgScale
                }

                // 신호 없을 때 안내 텍스트
                Text {
                    anchors.centerIn: parent
                    text: appController.frameVersion === 0 ? "No Signal" : ""
                    color: "#888"
                }
            }

            // ==================== SUM / PROGRESS ====================
            Label {
                id: sumLabel
                text: appController.sumText
                color: "white"
                font.pixelSize: 14
            }

            ProgressBar {
                id: progressBar
                from: 0
                to: 100
                value: appController.progress
                implicitHeight: 24
            }

            // ==================== BUTTONS ====================
            Row {
                spacing: 12
                anchors.horizontalCenter: parent.horizontalCenter

                Button {
                    id: startButton
                    text: "Start"
                    onClicked: appController.start()
                }

                Button {
                    id: stopButton
                    text: "Stop"
                    onClicked: appController.stop()
                }

                Button {
                    id: powerButton
                    text: "Power Off"
                    onClicked: appController.powerOff()
                    background: Rectangle {
                        implicitWidth: 110
                        implicitHeight: 40
                        radius: 20
                        color: "#aa3333"
                    }
                    contentItem: Text {
                        text: powerButton.text
                        anchors.centerIn: parent
                        color: "white"
                        font.pixelSize: 14
                    }
                }
            }
        }
    }
}
