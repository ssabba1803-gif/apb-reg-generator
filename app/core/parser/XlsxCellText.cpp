#include "parser/XlsxCellText.h"

#ifdef APB_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <cstdint>
#include <sstream>

namespace apb {

QString cellText(OpenXLSX::XLWorksheet& sheet, const QString& ref) {
  OpenXLSX::XLCellValue value = sheet.cell(ref.toStdString()).value();
  switch (value.type()) {
    case OpenXLSX::XLValueType::Empty:
      return QString();
    case OpenXLSX::XLValueType::String:
      return QString::fromStdString(value.get<std::string>());
    case OpenXLSX::XLValueType::Integer:
      return QString::number(
          static_cast<qlonglong>(value.get<int64_t>()));
    case OpenXLSX::XLValueType::Float: {
      std::ostringstream os;
      os.precision(15);
      os << value.get<double>();
      return QString::fromStdString(os.str());
    }
    case OpenXLSX::XLValueType::Boolean:
      return value.get<bool>() ? QStringLiteral("TRUE")
                               : QStringLiteral("FALSE");
    case OpenXLSX::XLValueType::Error:
      return QStringLiteral("#ERROR");
    default:
      return QString();
  }
}

int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap) {
  const uint32_t rows = sheet.rowCount();
  if (rows > static_cast<uint32_t>(cap)) { return cap; }
  return static_cast<int>(rows);
}

}  // namespace apb
#else
namespace apb {
QString cellText(OpenXLSX::XLWorksheet&, const QString&) { return QString(); }
int sheetLastRow(OpenXLSX::XLWorksheet&, int) { return 0; }
}  // namespace apb
#endif
