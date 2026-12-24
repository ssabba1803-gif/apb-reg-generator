import QtQuick

Item {
  id: panel
  property bool strong: false
  default property alias content: body.data

  Rectangle {
    anchors.fill: parent
    radius: Theme.radius
    gradient: Gradient {
      GradientStop { position: 0.0; color: Theme.borderTop }
      GradientStop { position: 0.45; color: Theme.borderMid }
      GradientStop { position: 1.0; color: "#06FFFFFF" }
    }
  }
  Rectangle {
    id: body
    anchors.fill: parent
    anchors.margins: 1
    radius: Theme.radius - 1
    color: panel.strong ? Theme.panelStrong : Theme.panel
  }
}
