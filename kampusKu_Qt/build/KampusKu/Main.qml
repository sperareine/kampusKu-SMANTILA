import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    visible: true
    width: 400; height: 700
    title: "KampusKu"

    header: ToolBar{
        visible: stack.depth > 1
        ToolButton{
            text:"<"
            onClicked: stack.pop()
        }
    }

    StackView{
        id: stack
        anchors.fill: parent
        initialItem: menuPage
    }

    Component{
        id: menuPage
        Page {
            ColumnLayout{
                anchors.centerIn: parent
                width: parent.width * 0.8
                spacing: 16
            
                Label{
                    text: "KampusKu"
                    font.pixelSize: 32
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }
                Button{
                    text: "Pilih Universitas"
                    Layout.fillWidth: true
                    onClicked: stack.push(univPage)
                }
                Button{
                    text: "FAQ"
                    Layout.fillWidth: true
                    onClicked: stack.push(faqPage)
                }
                Button{
                    text: "Exit"
                    Layout.fillWidth: true
                    onClicked: Qt.quit()
                }
            }
        }
    }

    Component{
        id: univPage
        Page{
            ListView{
                anchors.fill: parent
                model: universities
                delegate: ItemDelegate{
                    required property var modelData
                    width: ListView.view.width
                    text: modelData.nama + " - " + modelData.kota
                    onClicked: stack.push(detailPage, {university : modelData})
                }
            }
        }
    }

    Component{
        id: faqPage
        Page{
            ListView{
                anchors.fill: parent
                model: faq
                delegate: Column{
                    id: item
                    required property var modelData
                    property bool expanded: false
                    width: ListView.view.width

                    ItemDelegate{
                        width: parent.width
                        font.bold: true
                        text: (item.expanded ? "▼ " : "▶ ") + item.modelData.pertanyaan
                        onClicked: item.expanded = !item.expanded
                    }

                    Label{
                        visible: item.expanded
                        width: parent.width
                        leftPadding: 16
                        rightPadding: 16
                        wrapMode: Text.WordWrap
                        text: item.modelData.jawaban.join("\n\n")
                    }
                }
            }
        }
    }

    Component{
        id: detailPage
        Page{
            property var university
            ScrollView{
                id: scroll
                anchors.fill: parent
                contentWidth: availableWidth

                Column{
                    x: 16
                    width: scroll.availableWidth - 16
                    padding: 16, 16, 16, 0
                    spacing: 8

                    Label{
                        text: university.nama
                        font.pixelSize: 24
                        font.bold: true
                        width: parent.width
                        wrapMode: Text.WordWrap
                    }

                    Label{
                        text: university.alamat
                        width: parent.width
                        wrapMode: Text.WordWrap
                        opacity: 0.5
                        font.pixelSize: 12
                    }
                    Label{text: "Perguruan Tinggi " + university.status + " - " + university.akreditasi}
                    Label{
                        textFormat: Text.MarkdownText
                        text: "**Kampus:**\n- " + university.kampus.join("\n- ")
                    }
                    Label{
                        x: -16
                        width: parent.width + 16
                        wrapMode: Text.WordWrap
                        textFormat: Text.MarkdownText
                        text: "**Keunggulan:**\n- " + university.keunggulan.join("\n- ")
                        padding: 12

                        background: Rectangle{
                            color: Qt.rgba(0.5, 0.5, 0.5, 0.12)
                        }
                    }
                    Label{
                        width: parent.width
                        wrapMode: Text.WordWrap
                        textFormat: Text.MarkdownText
                        text: "**Jalur masuk:**\n- " + university.jalur.join("\n- ")
                    }
                    Label{
                        topPadding: 24
                        text: "Fakultas"
                        font.pixelSize: 16
                        font.bold: true
                    }

                    Repeater{
                        model: university.fakultas
                        delegate: Column{
                            id: faculty
                            required property var modelData
                            property bool expanded: false
                            width: parent.width

                            ItemDelegate {
                                width: parent.width
                                font.bold: true
                                text: (faculty.expanded ? "▼ " : "▶ ") + faculty.modelData.nama
                                onClicked: faculty.expanded = !faculty.expanded
                            }

                            Label{
                                visible: faculty.expanded
                                width: parent.width
                                leftPadding: 16
                                wrapMode: Text.WordWrap
                                lineHeight: 1.4
                                text: "• " + modelData.prodiS1.join("\n• ")
                            }
                        }
                    }
                }
            }
        }
    }
}
