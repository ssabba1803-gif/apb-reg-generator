#pragma once
#include <QString>

namespace apb {

// One collected validation error. Every error carries the sheet, the Excel
// cell, the I2C address (or -1), the cause and the suggested action.
struct ValidationError {
  QString sheet;
  QString cell;
  int address = -1;
  QString cause;
  QString action;

  QString toText() const;
};

}  // namespace apb
