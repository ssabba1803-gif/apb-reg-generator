import QtQuick
import QtQuick.Layouts

Rectangle {
  id: errRow
  required property string sheet
  required property string cell
  required property string address
  required property string cause
  required property string action

  width: ListView.view.width
  height: body.implicitHeight + 24
  radius: 10
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#22FFFFFF"

  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 12
    spacing: 3
    Text {
      text: "[" + errRow.sheet + "] " + errRow.cell
            + "  ·  I2C " + errRow.address
      color: Theme.accent
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.fillWidth: true
      wrapMode: Text.WrapAnywhere
    }
    Text {
      text: "원인: " + errRow.cause
      color: Theme.textMain
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    Text {
      text: "조치: " + errRow.action
      color: Theme.textBody
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
  }
}
