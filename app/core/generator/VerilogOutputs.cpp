#include <QStringList>
#include <algorithm>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {
struct BitSource {
  bool found = false;
  int addr = -1;
  int regBit = -1;
};
BitSource findSource(const RtlDesign& design, const QString& signal,
                     int sigBit) {
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    for (int k = 0; k < kByteBits; ++k) {
      const RtlBit& bit = byte.bits[k];
      if (!bit.mapped || bit.isInput) { continue; }
      if (bit.signal != signal || bit.sigBit != sigBit) { continue; }
      return BitSource{true, a, k};
    }
  }
  return BitSource();
}
QString lhsText(const RtlSignal& sig, int lo, int hi) {
  if (sig.scalar()) { return sig.name; }
  if (lo == hi) { return sig.name + "[" + QString::number(lo) + "]"; }
  return sig.name + "[" + QString::number(hi) + ":" + QString::number(lo) +
         "]";
}
QString rhsText(int addr, int regLo, int regHi) {
  const QString reg = storageName(addr);
  if (regLo == 0 && regHi == kByteBits - 1) { return reg; }
  if (regLo == regHi) { return reg + "[" + QString::number(regLo) + "]"; }
  return reg + "[" + QString::number(regHi) + ":" + QString::number(regLo) +
         "]";
}

// One assign for consecutive signal bits reading one register (+1/-1 step).
QString runAssign(const RtlSignal& sig, int firstBit, int lastBit, int addr,
                  int firstReg, int step) {
  const int lo = std::min(firstBit, lastBit);
  const int hi = std::max(firstBit, lastBit);
  const int r0 = firstReg + step * (lo - firstBit);
  const int r1 = firstReg + step * (hi - firstBit);
  return "  assign " + lhsText(sig, lo, hi) + " = " +
         rhsText(addr, std::min(r0, r1), std::max(r0, r1)) + ";";
}

}  // namespace

QString outputAssigns(const RtlDesign& design) {
  QStringList lines;
  lines << "  // ---- Signal outputs driven from register storage ----";
  for (const RtlSignal& sig : design.ports) {
    if (sig.direction != QLatin1String("output")) { continue; }
    int bit = sig.lsb;
    while (bit <= sig.msb) {
      const BitSource first = findSource(design, sig.name, bit);
      if (!first.found) {
        lines << QString("  assign %1 = 1'b0;").arg(bitRef(sig, bit));
        ++bit;
        continue;
      }
      int lastBit = bit;
      int lastReg = first.regBit;
      int step = 0;
      while (lastBit < sig.msb) {
        const BitSource next = findSource(design, sig.name, lastBit + 1);
        if (!next.found || next.addr != first.addr) { break; }
        const int cand = (step == 0) ? next.regBit - lastReg : step;
        if (cand != 1 && cand != -1) { break; }
        if (next.regBit != lastReg + cand) { break; }
        step = cand;
        ++lastBit;
        lastReg = next.regBit;
      }
      lines << runAssign(sig, bit, lastBit, first.addr, first.regBit, step);
      bit = lastBit + 1;
    }
  }
  if (lines.size() == 1) { return QString(); }
  return lines.join("\n");
}

}  // namespace apb::verilog
