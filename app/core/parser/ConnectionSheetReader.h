#pragma once
#include "types/MapDocument.h"

namespace OpenXLSX {
class XLWorksheet;
}

namespace apb {

// Reads the "Signal Connection" sheet rows 2.. into raw SignalConn entries.
class ConnectionSheetReader {
 public:
  static void read(OpenXLSX::XLWorksheet& sheet, MapDocument& doc);
};

}  // namespace apb
