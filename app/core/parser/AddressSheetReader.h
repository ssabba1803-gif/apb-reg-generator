#pragma once
#include "types/MapDocument.h"

namespace OpenXLSX {
class XLWorksheet;
}

namespace apb {

// Reads the "Address Map" sheet: template rows 2..513 become AddressRow
// entries; rows beyond 513 with content are collected as reader errors.
class AddressSheetReader {
 public:
  static void read(OpenXLSX::XLWorksheet& sheet, MapDocument& doc);
};

}  // namespace apb
