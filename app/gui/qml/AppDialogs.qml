import QtQuick
import QtQuick.Dialogs

Item {
  id: dialogs
  function openExcel() { openDialog.open() }
  function openTemplate() { templateDialog.open() }
  function openVerilog() { saveDialog.open() }

  FileDialog {
    id: openDialog
    title: "APB 레지스터 맵 Excel 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: app.openFile(selectedFile)
  }
  FileDialog {
    id: templateDialog
    title: "템플릿 저장 위치"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    onAccepted: app.downloadTemplate(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "Verilog 파일 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: app.saveVerilog(selectedFile)
  }
}
