import QtQuick
import QtQuick.Effects

Item {
  id: root
  anchors.fill: parent
  // 원격 접속 등 그래픽 가속이 없으면 흐림 없이 반투명으로 전환한다.
  readonly property bool useBlur:
      GraphicsInfo.api !== GraphicsInfo.Software

  Rectangle { anchors.fill: parent; color: Theme.bg }
  Item {
    id: circles
    anchors.fill: parent
    Rectangle {
      x: -140; y: -180; width: 560; height: 560; radius: 280
      color: root.useBlur ? "#2B2B31" : "#1A1A1E"
    }
    Rectangle {
      x: root.width - 420; y: root.height - 460
      width: 520; height: 520; radius: 260
      color: root.useBlur ? "#26262C" : "#16161A"
    }
    Rectangle {
      x: root.width * 0.42; y: 60
      width: 320; height: 320; radius: 160
      color: root.useBlur ? "#1F1F24" : "#131316"
    }
  }
  // 흐림은 MultiEffect 한 번만 계산하고 정지 배경으로 재사용한다.
  MultiEffect {
    anchors.fill: circles
    visible: root.useBlur
    source: circles
    blurEnabled: true
    blur: 1.0
    blurMax: 64
    saturation: 0.9
  }
}
