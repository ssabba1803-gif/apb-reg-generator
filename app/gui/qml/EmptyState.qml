import QtQuick

Item {
  id: state
  property string statusText: ""
  property string errorText: ""
  signal fileChosen(string path)
  signal openRequested()
  signal templateRequested()

  DropCard {
    anchors.centerIn: parent
    width: Math.min(parent.width - 40, 780)
    height: Math.min(parent.height - 30, 460)
    statusText: state.statusText
    errorText: state.errorText
    onFileChosen: function (path) { state.fileChosen(path) }
    onOpenRequested: state.openRequested()
    onTemplateRequested: state.templateRequested()
  }
}
