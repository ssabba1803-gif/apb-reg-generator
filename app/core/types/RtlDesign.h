#pragma once
#include <QString>
#include <QVector>
#include "types/AddressConstants.h"

namespace apb {

// One validated register bit of an I2C byte address.
struct RtlBit {
  bool mapped = false;
  QString signal;
  int sigBit = -1;
  bool readOnly = false;   // Read Only == O
  bool isInput = false;    // Signal Connection direction == input
};

// One used I2C byte address (8 bits).
struct RtlByte {
  bool used = false;
  int address = -1;
  int initial = 0;
  RtlBit bits[kByteBits];
};

// One external signal port. Port range is [msb:lsb] over the mapped bits.
struct RtlSignal {
  QString name;
  QString direction;       // "input" / "output"
  int msb = 0;
  int lsb = 0;

  bool scalar() const { return msb == 0 && lsb == 0; }
};

// Validated intermediate representation consumed by VerilogGenerator.
struct RtlDesign {
  QString moduleName;
  QVector<RtlByte> bytes;   // exactly kAddressCount entries, index = I2C addr
  QVector<RtlSignal> signals;

  RtlDesign() : bytes(kAddressCount) {
    for (int i = 0; i < kAddressCount; ++i) { bytes[i].address = i; }
  }
};

}  // namespace apb
