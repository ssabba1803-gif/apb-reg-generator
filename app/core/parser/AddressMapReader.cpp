#include "parser/AddressMapReader.h"

#ifndef APB_HAS_OPENXLSX
namespace apb {
bool AddressMapReader::read(const QString&, MapDocument&, QString& error) {
  error = "OpenXLSX v0.3.2가 반입되지 않아 이 빌드에서는 Excel을 열 수 "
          "없습니다.";
  return false;
}
}  // namespace apb
#else
#include <QFileInfo>
#include <OpenXLSX.hpp>
#include <exception>
#include "parser/AddressSheetReader.h"
#include "parser/ConnectionSheetReader.h"

namespace apb {
namespace {

QString openErrorMessage(const QString& what) {
  if (!what.contains(QLatin1String("Unknown string type"))) {
    return QString("Excel 파일을 열지 못했습니다: %1").arg(what);
  }
  return QString("Excel 파일을 열지 못했습니다: %1. 이 파일은 inlineStr "
                 "형식 문자열을 씁니다. Excel에서 열어 다시 저장한 뒤 "
                 "시도해 주세요.")
      .arg(what);
}

}  // namespace

bool AddressMapReader::read(const QString& filePath, MapDocument& out,
                            QString& error) {
  out = MapDocument();
  out.filePath = filePath;
  if (!QFileInfo::exists(filePath)) {
    error = "파일을 찾을 수 없습니다: " + filePath;
    return false;
  }
  if (!QFileInfo(filePath).isFile()) {
    error = "파일이 아닙니다(.xlsx 파일을 선택하세요): " + filePath;
    return false;
  }
  try {
    OpenXLSX::XLDocument doc;
    doc.open(filePath.toUtf8().toStdString());
    auto wb = doc.workbook();
    if (!wb.worksheetExists("Address Map")) {
      error = "'Address Map' 시트가 없습니다. 템플릿을 사용해 주세요.";
      return false;
    }
    if (!wb.worksheetExists("Signal Connection")) {
      error = "'Signal Connection' 시트가 없습니다. 템플릿을 사용해 주세요.";
      return false;
    }
    auto addressSheet = wb.worksheet("Address Map");
    AddressSheetReader::read(addressSheet, out);
    auto connectionSheet = wb.worksheet("Signal Connection");
    ConnectionSheetReader::read(connectionSheet, out);
  } catch (const std::exception& ex) {
    error = openErrorMessage(QString::fromUtf8(ex.what()));
    return false;
  } catch (...) {
    error = QString("Excel 파일을 열지 못했습니다(알 수 없는 오류).");
    return false;
  }
  out.loaded = true;
  return true;
}

}  // namespace apb
#endif
