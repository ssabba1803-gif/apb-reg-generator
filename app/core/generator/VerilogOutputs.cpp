#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {

bool findSource(const RtlDesign& design, const QString& signal, int sigBit,
                int& addr, int& regBit) {
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    for (int k = 0; k < kByteBits; ++k) {
      const RtlBit& bit = byte.bits[k];
      if (!bit.mapped || bit.isInput) { continue; }
      if (bit.signal != signal || bit.sigBit != sigBit) { continue; }
      addr = a;
      regBit = k;
      return true;
    }
  }
  return false;
}

}  // namespace

QString outputAssigns(const RtlDesign& design) {
  QStringList lines;
  lines << "  // ---- Signal outputs driven from register storage ----";
  for (const RtlSignal& sig : design.signals) {
    if (sig.direction != QLatin1String("output")) { continue; }
    for (int b = sig.lsb; b <= sig.msb; ++b) {
      const QString lhs = bitRef(sig, b);
      int addr = -1;
      int regBit = -1;
      const bool found = findSource(design, sig.name, b, addr, regBit);
      if (!found) {
        lines << QString("  assign %1 = 1'b0;").arg(lhs);
        continue;
      }
      lines << QString("  assign %1 = %2[%3];")
                   .arg(lhs, storageName(addr))
                   .arg(regBit);
    }
  }
  if (lines.size() == 1) { return QString(); }
  return lines.join("\n");
}

}  // namespace apb::verilog
