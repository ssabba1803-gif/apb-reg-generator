import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: bar
  property string fileName: ""
  property string statusText: ""
  property bool validationOk: false
  signal openRequested()
  signal validateRequested()
  signal generateRequested()

  implicitHeight: 64

  RowLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12
    ColumnLayout {
      Layout.fillWidth: true
      spacing: 2
      Text {
        text: bar.fileName
        color: Theme.textMain
        font.pixelSize: 14
        font.bold: true
        elide: Text.ElideMiddle
        Layout.fillWidth: true
      }
      Text {
        text: bar.statusText
        color: bar.validationOk ? Theme.accent : Theme.textDim
        font.pixelSize: 12
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
    PillButton {
      text: "파일 열기"
      onClicked: bar.openRequested()
    }
    PillButton {
      text: "검증 실행"
      highlight: true
      onClicked: bar.validateRequested()
    }
    PillButton {
      text: "RTL 생성"
      primary: true
      onClicked: bar.generateRequested()
    }
  }
}
