#include "parser/AddressSheetReader.h"
#include "parser/RangeUtil.h"
#include "parser/XlsxCellText.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

AddressRow readTemplateRow(OpenXLSX::XLWorksheet& sheet, int excelRow) {
  AddressRow row;
  row.excelRow = excelRow;
  row.addressText = cellText(sheet, cellRef(0, excelRow));
  row.bitSignal = cellText(sheet, cellRef(1, excelRow)).trimmed();
  row.initialText = cellText(sheet, cellRef(2, excelRow)).trimmed();
  row.readOnlyText = cellText(sheet, cellRef(4, excelRow)).trimmed();
  row.used = !row.bitSignal.isEmpty();
  return row;
}

bool anyContent(const QString& a, const QString& b, const QString& c,
                const QString& d) {
  return !a.trimmed().isEmpty() || !b.trimmed().isEmpty() ||
         !c.trimmed().isEmpty() || !d.trimmed().isEmpty();
}

void scanExtraRows(OpenXLSX::XLWorksheet& sheet, MapDocument& doc,
                   int lastRow) {
  const int extraStart = kFirstDataRow + kAddressRowCount;
  for (int r = extraStart; r <= lastRow; ++r) {
    const QString a = cellText(sheet, cellRef(0, r));
    const QString b = cellText(sheet, cellRef(1, r));
    const QString c = cellText(sheet, cellRef(2, r));
    const QString e = cellText(sheet, cellRef(4, r));
    if (!anyContent(a, b, c, e)) { continue; }
    ValidationError err;
    err.sheet = QStringLiteral("Address Map");
    err.cell = cellRef(1, r);
    err.cause = QString("512행을 초과하는 %1행에 내용이 있습니다").arg(r);
    err.action = "Address Map은 2~513행(주소 0~511)만 사용합니다.";
    doc.errors.append(err);
  }
}

}  // namespace

void AddressSheetReader::read(OpenXLSX::XLWorksheet& sheet, MapDocument& doc) {
  const int lastRow = sheetLastRow(sheet, 10000);
  for (int a = 0; a < kAddressCount; ++a) {
    doc.rows.append(readTemplateRow(sheet, a + kFirstDataRow));
  }
  const int extraStart = kFirstDataRow + kAddressRowCount;
  if (lastRow >= extraStart) { scanExtraRows(sheet, doc, lastRow); }
}

}  // namespace apb
