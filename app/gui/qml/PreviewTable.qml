import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: table
  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8

    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "Address Map 미리보기"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
        Layout.fillWidth: true
      }
      Text {
        text: (app.ui.previewCount || 0) + "개 주소"
        color: Theme.textDim
        font.pixelSize: 12
      }
    }
    RowLayout {
      Layout.fillWidth: true
      Layout.leftMargin: 6
      Layout.rightMargin: 6
      spacing: 8
      Text {
        text: "Addr"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 40
      }
      Text {
        text: "Bit/Signal"; color: Theme.textDim; font.pixelSize: 12
        Layout.fillWidth: true
      }
      Text {
        text: "DEC"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 40
        horizontalAlignment: Text.AlignRight
      }
      Text {
        text: "HEX"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 52
      }
      Text {
        text: "RO"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 24
        horizontalAlignment: Text.AlignHCenter
      }
    }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: app.previewModel
      spacing: 2
      delegate: PreviewRow { width: list.width }
    }
    Text {
      visible: (app.ui.previewCount || 0) === 0
      text: "사용 중인 주소가 없습니다. Bit/Signal 열을 채워 주세요."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
  }
}
