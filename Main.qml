import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Basic as Basic
import QtQuick.Layouts
import QtQuick.Effects
import QtQml.Models
import FluxBar

Window {
    id: window
    width: winWidth + (objSpacing * 2)
    height: winHeight + (objSpacing * 2)
    visible: false
    title: qsTr("Flux Bar")
    flags: Qt.ToolTip | Qt.FramelessWindowHint | Qt.WA_TranslucentBackground
    color: "transparent"
    property real winWidth: 640
    property real winHeight: objHeight + resultsHeight + (objSpacing*3)
    property real objHeight: fontSize + (objPadding * 2)
    property real objPadding: 30
    property real objSpacing: 10
    property real objRadius: 8
    property real fontSize: 15
    property real resultsHeight: 0
    property real animsFast: 200
    property string bgColor: "#1E1E1E"
    property string bgSecondaryColor: "#2A2A2A"
    property string textPrimaryColor: "#FFFFFF"
    property string textSecondaryColor: "grey"
    property string borderColor: "#3D3D3D"

    property real selectedIndex: -1

    onActiveChanged: () => !active && hideSearchBar();



    function hideSearchBar() {
        searchBar.text = "";
        window.hide();
    }

    function resetResults() {
        resultsModel.clear();
    }

    function sortResults() {
        if (resultsModel.count > 1) {

        }
    }

    FontLoader {
        id: defaultUI
        source: "qrc:/assets/fonts/pt-root-ui_regular.ttf"
        onStatusChanged: {
            console.log("FontLoader status =", status, "name =", name, "errorString =", errorString)
        }
    }

    KeyboardInput {
        id: keyboardInput
        onEntryEmitted: (filename, exec, icon) => {
                            resultsModel.append({
                                                    filename: filename,
                                                    exec: exec,
                                                    fileicon: `image://icons/${icon}`,
                                                })
                        }
    }

    Connections {
        target: hotkey
        onHotkeyReceived: () => {
                    console.log("Showing.")
                    window.show();
                    window.requestActivate()
                }
    }

    Rectangle {
        id: background
        x: 20
        y: 21
        color: "transparent"
        width: winWidth
        height: winHeight
        Keys.onEscapePressed: () => hideSearchBar();

        ColumnLayout {
            x: -35
            y: -1
            spacing: objSpacing
            anchors.fill: background

            TextField {
                focus: true
                id: searchBar
                Layout.fillWidth: true
                Layout.preferredHeight: objHeight
                placeholderText: "Search Here"
                placeholderTextColor: textSecondaryColor
                color: "white"
                leftPadding: objPadding
                font.pointSize: fontSize
                font.weight: font.ExtraLight
                font.family: defaultUI.name
                verticalAlignment: Text.AlignVCenter
                activeFocusOnTab: true

                background: Rectangle {
                    color: bgColor
                    radius: objRadius
                    border.color: borderColor
                    border.width: 1
                    layer.enabled: true
                    layer.effect: MultiEffect {
                        shadowEnabled: true
                        shadowVerticalOffset: 2
                        shadowScale: 1
                        shadowOpacity: 0.3
                        blurMax: 30
                    }
                }

                onTextChanged: {
                    resetResults()
                    keyboardInput.watchKeyboard(searchBar.text)
                }
            }

            ListModel {
                id: resultsModel
            }

            Rectangle {
                id: resultsBG
                Layout.preferredHeight: resultsHeight
                Layout.fillWidth: true
                color: bgColor
                border.color: borderColor
                border.width: 1
                radius: objRadius
                z: 2
                clip: true
                layer.enabled: true
                layer.effect: MultiEffect {
                    shadowEnabled: true
                    shadowVerticalOffset: 2
                    shadowScale: 1
                    shadowOpacity: 0.3
                    blurMax: 30
                }

                ListView {
                    id: results
                    anchors.fill: parent
                    anchors.margins: objSpacing
                    spacing: objSpacing
                    model: resultsModel
                    clip: true

                    onCountChanged: () => {
                                        sortResults();
                                        if (results.count > 0) {
                                            if (resultsModel.count >= 3) {
                                                resultsHeight = (objHeight * 3) + (objSpacing*4)
                                            } else {
                                                resultsHeight = (objHeight * results.count) + (objSpacing * (results.count + 1))
                                            }
                                        } else {
                                            resultsHeight = 0
                                        }
                                    }

                    delegate: Basic.Button {
                        id: btn
                        width: results.width
                        height: objHeight
                        hoverEnabled: true
                        clip: true
                        activeFocusOnTab: true

                        Keys.onReturnPressed: () => btn.click();

                        onClicked: () => {
                                       console.log(`Running ${filename}`);
                                       keyboardInput.execApp(exec);
                                       hideSearchBar();
                                   }

                        onActiveFocusChanged: () => active && results.positionViewAtIndex(index, ListView.Visible)

                        background: Rectangle {
                            anchors.fill: btn
                            clip: true
                            color: btn.down ? bgColor : btn.hovered || btn.activeFocus ? bgSecondaryColor : bgColor
                            border.color: btn.down ? bgColor : btn.hovered || btn.activeFocus  ? borderColor : bgColor
                            radius: objRadius

                            Behavior on color {
                                ColorAnimation {
                                    duration: animsFast
                                    easing.type: Easing.OutQuad
                                }
                            }

                            Behavior on border.color {
                                ColorAnimation {
                                    duration: animsFast
                                    easing.type: Easing.OutQuad
                                }
                            }
                        }

                        contentItem: Item {
                            anchors.fill: parent
                                    Row {
                                        leftPadding: objSpacing
                                        spacing : objSpacing
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.fill: parent
                                        Image {
                                            source: fileicon
                                            anchors.verticalCenter: parent.verticalCenter
                                            width: 30
                                            height: 30
                                        }
                                        Text {
                                            text: filename
                                            anchors.verticalCenter: parent.verticalCenter
                                            color: "white"
                                            font.pointSize: fontSize
                                            font.family: defaultUI.name
                                        }
                                    }
                                }
                    }
                }
            }
        }
    }
}

