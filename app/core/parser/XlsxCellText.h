#pragma once
#include <QString>

namespace OpenXLSX {
class XLWorksheet;
}

namespace apb {

// Reads one cell as trimmed-free text, regardless of its stored Excel type.
QString cellText(OpenXLSX::XLWorksheet& sheet, const QString& ref);

// Returns the used row count of the sheet, capped at cap (1-based last row).
int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace apb
