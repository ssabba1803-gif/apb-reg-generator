#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"
#include "validator/IdentifierRules.h"

namespace apb::verilog {
namespace {

bool needsWireDecl(const RtlSignal& sig) {
  if (sig.direction == QLatin1String("input")) { return false; }
  if (sig.direction == QLatin1String("output") &&
      regInternalName(sig.name) == sig.name) {
    return false;
  }
  return true;
}

QString wireLine(const RtlSignal& sig) {
  const QString range = sig.scalar()
      ? QString()
      : QString("[%1:%2]").arg(sig.msb).arg(sig.lsb);
  const QString pad = range.leftJustified(7, QLatin1Char(' '));
  const QString note = sig.direction == QLatin1String("internal")
      ? QStringLiteral("  // internal (no port)") : QString();
  return QString("  wire %1 %2;%3").arg(pad, regInternalName(sig.name), note);
}

}  // namespace

QString regWireDecls(const RtlDesign& design) {
  QStringList lines;
  for (const RtlSignal& sig : design.ports) {
    if (!needsWireDecl(sig)) { continue; }
    lines << wireLine(sig);
  }
  if (lines.isEmpty()) { return QString(); }
  lines.prepend("  // ---- REG_* wires: outputs and internal registers ----");
  return lines.join("\n");
}

}  // namespace apb::verilog
