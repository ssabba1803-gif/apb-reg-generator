import QtQuick
import QtQuick.Layouts

RowLayout {
  id: bar
  property string moduleName: ""
  property string moduleError: ""
  signal moduleEdited(string value)
  signal templateRequested()

  spacing: 12

  Text {
    text: "APB Register Map"
    color: Theme.textMain
    font.pixelSize: 20
    font.bold: true
  }
  Text {
    text: "APB4 · PSTRB[3:0] · Verilog-2001"
    color: Theme.accent
    font.pixelSize: 13
  }
  Item { Layout.fillWidth: true }
  ModuleField {
    Layout.preferredWidth: 230
    Layout.alignment: Qt.AlignVCenter
    text: bar.moduleName
    errorText: bar.moduleError
    onEdited: function (value) { bar.moduleEdited(value) }
  }
  PillButton {
    text: "템플릿 다운로드"
    highlight: true
    onClicked: bar.templateRequested()
  }
}
