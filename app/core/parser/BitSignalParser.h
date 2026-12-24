#pragma once
#include <QString>
#include <QVector>
#include "types/FieldDef.h"

namespace apb {

// Parses the Address Map Bit/Signal cell into individual FieldDef entries.
// Syntax errors are returned per field in FieldDef::parseError.
class BitSignalParser {
 public:
  static QVector<FieldDef> parse(const QString& text, int address,
                                 int excelRow);
};

}  // namespace apb
