import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
  id: field
  property alias text: input.text
  property string errorText: ""
  signal edited(string value)
  spacing: 2

  Text {
    text: "모듈명"
    color: Theme.textDim
    font.pixelSize: 11
  }
  TextField {
    id: input
    Layout.fillWidth: true
    Layout.preferredHeight: 34
    color: Theme.textMain
    placeholderText: "apb_reg_map"
    placeholderTextColor: Theme.textDim
    selectByMouse: true
    font.family: Theme.mono
    font.pixelSize: 13
    background: Rectangle {
      radius: 9
      color: "#12FFFFFF"
      border.width: 1
      border.color: field.errorText.length > 0 ? Theme.danger
                                                : "#30FFFFFF"
    }
    onTextEdited: field.edited(text)
  }
  Text {
    visible: field.errorText.length > 0
    text: "▲ " + field.errorText
    color: Theme.danger
    font.pixelSize: 10
    elide: Text.ElideRight
    Layout.fillWidth: true
  }
}
