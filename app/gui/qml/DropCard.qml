import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal fileChosen(string path)
  signal openRequested()
  signal templateRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 32
    spacing: 14

    Text {
      text: "APB Register Map Generator"
      color: Theme.textMain
      font.pixelSize: 30
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "2시트 Excel 템플릿(Address Map · Signal Connection)을 채워 "
            + "열면 검증 후 APB4(PSTRB[3:0]) 순수 Verilog-2001 RTL을 "
            + "생성합니다."
      color: Theme.textBody
      font.pixelSize: 15
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 12
      PillButton {
        text: "템플릿 다운로드"
        highlight: true
        onClicked: card.templateRequested()
      }
      PillButton {
        text: "엑셀 파일 열기"
        primary: true
        onClicked: card.openRequested()
      }
    }
    Text {
      text: "또는 .xlsx 파일을 창으로 끌어다 놓으세요."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
    StatusBadge {
      visible: card.errorText.length > 0
      kind: "error"
      label: card.errorText
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        card.fileChosen(drop.urls[0])
      }
    }
  }
}
