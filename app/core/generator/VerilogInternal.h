#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb::verilog {

inline QString hex8(int value) {
  const QString digits =
      QString("%1").arg(value & 0xFF, 2, 16, QLatin1Char('0')).toUpper();
  return QStringLiteral("8'h") + digits;
}

inline QString storageName(int address) {
  return QString("r_%1").arg(address, 3, 10, QLatin1Char('0'));
}

inline QString readName(int address) {
  return QString("rd_%1").arg(address, 3, 10, QLatin1Char('0'));
}

inline QString bitRef(const RtlSignal& sig, int bit) {
  if (sig.scalar()) { return sig.name; }
  return sig.name + "[" + QString::number(bit) + "]";
}

inline bool usesStorage(const RtlByte& byte) {
  if (!byte.used) { return false; }
  for (int k = 0; k < kByteBits; ++k) {
    if (byte.bits[k].mapped && !byte.bits[k].isInput) { return true; }
  }
  return false;
}

inline int writeMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && !b.readOnly && !b.isInput) { mask |= (1 << k); }
  }
  return mask;
}

inline const RtlSignal* findSignal(const RtlDesign& design,
                                   const QString& name) {
  for (const RtlSignal& sig : design.signals) {
    if (sig.name == name) { return &sig; }
  }
  return nullptr;
}

inline QString pwSlice(int lane) {
  static const char* const kSlices[kLanes] = {
      "PWDATA[7:0]", "PWDATA[15:8]", "PWDATA[23:16]", "PWDATA[31:24]"};
  return QString(kSlices[lane]);
}

}  // namespace apb::verilog
