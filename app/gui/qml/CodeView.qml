import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

GlassPanel {
  id: view
  property string codeText: ""
  property bool codeReady: false
  signal saveRequested()
  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8

    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "Verilog-2001 미리보기"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
        Layout.fillWidth: true
      }
      PillButton {
        text: "복사"
        enabled: view.codeReady
        onClicked: {
          codeEdit.selectAll()
          codeEdit.copy()
        }
      }
      PillButton {
        text: "Verilog 저장"
        primary: true
        enabled: view.codeReady
        onClicked: view.saveRequested()
      }
    }
    Text {
      visible: !view.codeReady
      text: "검증을 통과하면 [RTL 생성]으로 순수 Verilog-2001 코드를 "
            + "만듭니다. 생성 코드는 .v 파일로 저장할 수 있습니다."
      color: Theme.textDim
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    ScrollView {
      visible: view.codeReady
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      TextArea {
        id: codeEdit
        readOnly: true
        selectByMouse: true
        text: view.codeText
        color: Theme.textBody
        selectionColor: Theme.accent
        selectedTextColor: Theme.accentDark
        font.family: Theme.mono
        font.pixelSize: 12
        wrapMode: TextEdit.NoWrap
        background: Rectangle {
          color: "#0AFFFFFF"
          radius: 10
        }
      }
    }
  }
}
