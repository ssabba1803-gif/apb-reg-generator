import QtQuick

Rectangle {
  id: btn
  property string text: ""
  property bool primary: false
  property bool highlight: false
  signal clicked()

  implicitHeight: 38
  implicitWidth: label.implicitWidth + 34
  radius: Theme.pill
  color: !enabled ? "#18FFFFFF"
      : (primary ? Theme.accent : "#18FFFFFF")
  border.width: primary ? 0 : 1
  border.color: highlight ? Theme.accent : "#30FFFFFF"
  opacity: enabled ? 1.0 : 0.4

  Text {
    id: label
    anchors.centerIn: parent
    text: btn.text
    color: btn.primary ? Theme.accentDark
        : (btn.highlight ? Theme.accent : Theme.textMain)
    font.pixelSize: 13
    font.bold: btn.primary
  }
  MouseArea {
    anchors.fill: parent
    enabled: btn.enabled
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
