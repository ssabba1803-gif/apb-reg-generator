import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: overlay
  signal closed()

  Shortcut {
    sequences: ["Escape"]
    onActivated: overlay.closed()
  }

  Rectangle {
    anchors.fill: parent
    color: "#CC000000"
    MouseArea {
      anchors.fill: parent
      onClicked: overlay.closed()
    }
  }

  GlassPanel {
    anchors.centerIn: parent
    width: Math.min(overlay.width - 80, 860)
    height: Math.min(overlay.height - 80, 560)
    strong: true

    // Clicking inside the dialog must not fall through to the backdrop.
    MouseArea { anchors.fill: parent }

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 20
      spacing: 10

      RowLayout {
        Layout.fillWidth: true
        spacing: 10
        Text {
          text: "검증 오류"
          color: Theme.danger
          font.pixelSize: 20
          font.bold: true
        }
        Text {
          text: "총 " + (app.ui.errorCount || 0) + "건 · RTL 생성 차단"
          color: Theme.textBody
          font.pixelSize: 13
          Layout.fillWidth: true
        }
        PillButton {
          text: "오류 복사"
          onClicked: app.copyErrors()
        }
        PillButton {
          text: "닫기"
          onClicked: overlay.closed()
        }
      }
      Text {
        text: "모든 오류를 수정한 뒤 [검증 실행]을 다시 눌러 주세요."
        color: Theme.textDim
        font.pixelSize: 12
      }
      ListView {
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        spacing: 6
        ScrollBar.vertical: ScrollBar {}
        model: app.errorModel
        delegate: ErrorItem {}
      }
    }
  }
}
