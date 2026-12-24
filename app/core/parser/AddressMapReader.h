#pragma once
#include <QString>
#include "types/MapDocument.h"

namespace apb {

// Opens the .xlsx workbook and fills MapDocument from the two sheets.
class AddressMapReader {
 public:
  static bool read(const QString& filePath, MapDocument& out,
                   QString& error);
};

}  // namespace apb
