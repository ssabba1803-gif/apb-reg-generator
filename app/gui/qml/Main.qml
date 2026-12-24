import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
  id: win
  width: 1240
  height: 820
  minimumWidth: 940
  minimumHeight: 640
  visible: true
  title: "APB Register Map Generator"
  color: Theme.bg
  property var ui: app.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 22
    spacing: 14

    TopBar {
      Layout.fillWidth: true
      moduleName: win.ui.moduleName || ""
      moduleError: win.ui.moduleError || ""
      onModuleEdited: function (value) { app.setModuleName(value) }
      onTemplateRequested: dialogs.openTemplate()
    }

    FileBar {
      visible: win.ui.hasFile === true
      Layout.fillWidth: true
      fileName: win.ui.fileName || ""
      statusText: win.ui.statusText || ""
      validationOk: win.ui.validationOk === true
      onOpenRequested: dialogs.openExcel()
      onValidateRequested: app.runValidation()
      onGenerateRequested: app.generateRtl()
    }

    EmptyState {
      visible: win.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: win.ui.statusText || ""
      errorText: win.ui.errorText || ""
      onFileChosen: function (path) { app.openFile(path) }
      onOpenRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
    }

    Workspace {
      visible: win.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: win.ui.codeText || ""
      codeReady: win.ui.codeReady === true
      onSaveRequested: dialogs.openVerilog()
    }

    StatusBadge {
      visible: win.ui.hasFile === true
               && (win.ui.errorText || "").length > 0
      kind: "error"
      label: win.ui.errorText || ""
      Layout.fillWidth: true
    }
  }

  AppDialogs { id: dialogs }

  ErrorDialog {
    anchors.fill: parent
    visible: win.ui.errorDialogOpen === true
    onClosed: app.closeErrors()
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        app.openFile(drop.urls[0])
      }
    }
  }
}
