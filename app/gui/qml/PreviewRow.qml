import QtQuick
import QtQuick.Layouts

Rectangle {
  id: row
  required property string address
  required property string bitSignal
  required property string dec
  required property string hex
  required property string readOnly

  height: Math.max(30, signalLabel.implicitHeight + 12)
  radius: 8
  color: "#0AFFFFFF"

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 6
    anchors.rightMargin: 6
    spacing: 8
    Text {
      text: row.address
      color: Theme.accent
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 40
    }
    Text {
      id: signalLabel
      text: row.bitSignal
      color: Theme.textMain
      font.pixelSize: 12
      font.family: Theme.mono
      wrapMode: Text.WrapAnywhere
      Layout.fillWidth: true
    }
    Text {
      text: row.dec
      color: Theme.textBody
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 40
      horizontalAlignment: Text.AlignRight
    }
    Text {
      text: row.hex
      color: Theme.accent
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 52
    }
    Text {
      text: row.readOnly
      color: row.readOnly === "O" ? Theme.warn : Theme.textDim
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 24
      horizontalAlignment: Text.AlignHCenter
    }
  }
}
