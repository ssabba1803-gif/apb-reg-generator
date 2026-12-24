#include "types/ValidationError.h"

namespace apb {

QString ValidationError::toText() const {
  const QString addr =
      address >= 0 ? QString("I2C %1").arg(address) : QString("I2C -");
  return QString("[%1] %2 | %3 | 원인: %4 | 조치: %5")
      .arg(sheet, cell, addr, cause, action);
}

}  // namespace apb
