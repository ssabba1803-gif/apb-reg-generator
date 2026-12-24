#pragma once
#include <QString>

namespace apb {

// One comma-separated entry of the Bit/Signal column:
//   [Register_Bit_Range] Signal_Name[Optional_Signal_Bit_Range]
struct FieldDef {
  int address = -1;       // owning I2C byte address
  int excelRow = 0;       // 1-based Address Map row
  QString text;           // raw token as written in the cell
  QString signal;
  int regMsb = -1;
  int regLsb = -1;
  int sigMsb = -1;
  int sigLsb = -1;
  bool hasSignalRange = false;
  QString parseError;     // empty when syntax parsing succeeded

  int regWidth() const { return regMsb - regLsb + 1; }
  int sigWidth() const { return sigMsb - sigLsb + 1; }
  bool valid() const { return parseError.isEmpty(); }
};

}  // namespace apb
