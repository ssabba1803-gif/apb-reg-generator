import QtQuick

Row {
  id: badge
  property string kind: "warning"
  property string label: ""
  spacing: 6

  Text {
    anchors.verticalCenter: parent.verticalCenter
    text: badge.icon()
    color: badge.tone()
    font.pixelSize: 14
  }
  Text {
    anchors.verticalCenter: parent.verticalCenter
    text: badge.label
    color: badge.tone()
    font.pixelSize: 13
  }

  function icon() {
    if (badge.kind === "error") { return "⛔" }
    if (badge.kind === "ok") { return "✔" }
    return "▲"
  }
  function tone() {
    if (badge.kind === "error") { return Theme.danger }
    if (badge.kind === "ok") { return Theme.accent }
    return Theme.warn
  }
}
