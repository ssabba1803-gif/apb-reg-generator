#pragma once
#include <QString>
#include <QVector>
#include "types/FieldDef.h"

namespace apb {

// One row of the Address Map sheet (rows 2..513 for I2C addresses 0..511).
struct AddressRow {
  int excelRow = 0;          // 1-based sheet row (2..513)
  int address = -1;          // I2C address (0..511); row-2 fallback if invalid
  QString addressText;       // column A raw text
  QString bitSignal;         // column B raw text
  QString initialText;       // column C raw text
  QString readOnlyText;      // column E raw text (trimmed)
  int initial = 0;           // parsed DEC value (0..255)
  bool used = false;         // column B is not empty
  bool addressValid = false;
  bool initialValid = false;
  bool readOnlyValid = false;
  QVector<FieldDef> fields;  // parsed from column B
};

}  // namespace apb
