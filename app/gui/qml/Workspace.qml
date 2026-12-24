import QtQuick
import QtQuick.Layouts

RowLayout {
  id: space
  property string codeText: ""
  property bool codeReady: false
  signal saveRequested()

  spacing: 14

  PreviewTable {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 520
  }
  CodeView {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 520
    codeText: space.codeText
    codeReady: space.codeReady
    onSaveRequested: space.saveRequested()
  }
}
