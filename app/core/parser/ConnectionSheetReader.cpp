#include "parser/ConnectionSheetReader.h"
#include "parser/RangeUtil.h"
#include "parser/XlsxCellText.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

bool isBlankConn(const SignalConn& conn) {
  return conn.name.trimmed().isEmpty() && conn.rangeText.trimmed().isEmpty() &&
         conn.directionText.trimmed().isEmpty();
}

}  // namespace

void ConnectionSheetReader::read(OpenXLSX::XLWorksheet& sheet,
                                 MapDocument& doc) {
  const int lastRow = sheetLastRow(sheet, 10000);
  for (int r = kFirstDataRow; r <= lastRow; ++r) {
    SignalConn conn;
    conn.excelRow = r;
    conn.name = cellText(sheet, cellRef(0, r));
    conn.rangeText = cellText(sheet, cellRef(1, r));
    conn.directionText = cellText(sheet, cellRef(2, r));
    if (isBlankConn(conn)) { continue; }
    doc.conns.append(conn);
  }
}

}  // namespace apb
