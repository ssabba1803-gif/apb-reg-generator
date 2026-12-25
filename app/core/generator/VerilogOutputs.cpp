#include <QStringList>
#include <algorithm>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"
#include "validator/IdentifierRules.h"

namespace apb::verilog {
namespace {

QString lhsText(const QString& name, bool scalar, int lo, int hi) {
  if (scalar) { return name; }
  if (lo == hi) { return name + "[" + QString::number(lo) + "]"; }
  return name + "[" + QString::number(hi) + ":" + QString::number(lo) + "]";
}

QString rhsText(int addr, int regLo, int regHi) {
  const QString reg = storageName(addr);
  if (regLo == 0 && regHi == kByteBits - 1) { return reg; }
  if (regLo == regHi) { return reg + "[" + QString::number(regLo) + "]"; }
  return reg + "[" + QString::number(regHi) + ":" + QString::number(regLo) +
         "]";
}

// One assign for consecutive signal bits reading one register (+1/-1 step).
// step == -1 runs opposite to register bit order, so the RHS needs a
// per-bit concatenation instead of a descending part-select.
QString runAssign(const RtlSignal& sig, const QString& target, int firstBit,
                  int lastBit, int addr, int firstReg, int step) {
  const int lo = std::min(firstBit, lastBit);
  const int hi = std::max(firstBit, lastBit);
  const int r0 = firstReg + step * (lo - firstBit);
  const int r1 = firstReg + step * (hi - firstBit);
  const int rLo = std::min(r0, r1);
  const int rHi = std::max(r0, r1);
  const QString rhs = step < 0 ? reversedRhs(addr, rLo, rHi)
                               : rhsText(addr, rLo, rHi);
  return "  assign " + lhsText(target, sig.scalar(), lo, hi) + " = " +
         rhs + ";";
}

}  // namespace

QString outputAssigns(const RtlDesign& design) {
  QStringList lines;
  lines << "  // ---- REG_* / output assigns from register storage ----";
  for (const RtlSignal& sig : design.ports) {
    if (sig.direction == QLatin1String("input")) { continue; }
    const QString target = regInternalName(sig.name);
    int bit = sig.lsb;
    while (bit <= sig.msb) {
      const BitSource first = findSource(design, sig.name, bit);
      if (!first.found) {
        lines << QString("  assign %1 = 1'b0;")
                     .arg(lhsText(target, sig.scalar(), bit, bit));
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
      lines << runAssign(sig, target, bit, lastBit, first.addr, first.regBit,
                         step);
      bit = lastBit + 1;
    }
    const bool isOutputPort = sig.direction == QLatin1String("output");
    if (isOutputPort && target != sig.name) {
      lines << QString("  assign %1 = %2;").arg(sig.name, target);
    }
  }
  if (lines.size() == 1) { return QString(); }
  return lines.join("\n");
}

}  // namespace apb::verilog
