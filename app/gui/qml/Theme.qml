pragma Singleton
import QtQuick

QtObject {
  readonly property color bg: "#0B0B0D"
  readonly property color panel: "#14FFFFFF"
  readonly property color panelStrong: "#26FFFFFF"
  readonly property color borderTop: "#55FFFFFF"
  readonly property color borderMid: "#18FFFFFF"
  readonly property color accent: "#BFFF4A"
  readonly property color accentDark: "#0B0B0D"
  readonly property color textMain: "#FFFFFF"
  readonly property color textBody: "#C9C9CF"
  readonly property color textDim: "#8A8A93"
  readonly property color warn: "#FFD24A"
  readonly property color danger: "#FF5A5A"
  readonly property int radius: 16
  readonly property int pill: 999
  readonly property string mono:
      Qt.platform.os === "windows" ? "Consolas" : "Monospace"
}
