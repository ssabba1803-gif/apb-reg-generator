#pragma once
#include <QString>

namespace apb {

// One row of the Signal Connection sheet (rows 2..):
//   Signal Name | Bit Range | Direction
struct SignalConn {
  int excelRow = 0;
  QString name;
  QString rangeText;
  QString directionText;
  int msb = -1;
  int lsb = -1;
  QString direction;        // normalized "input" / "output", empty if invalid
  QString nameError;        // empty when usable
  QString rangeError;       // empty when usable
  QString directionError;   // empty when usable

  bool hasRange() const { return rangeError.isEmpty() && msb >= 0; }
  bool hasDirection() const { return directionError.isEmpty(); }
  bool hasName() const { return nameError.isEmpty(); }
};

}  // namespace apb
