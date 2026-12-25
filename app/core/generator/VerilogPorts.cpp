#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {

QString portLine(const QString& dir, const QString& range,
                 const QString& name) {
  const QString rangePad = range.leftJustified(7, QLatin1Char(' '));
  return "  " + dir.leftJustified(6, QLatin1Char(' ')) + " wire " +
         rangePad + name;
}

QString signalRange(const RtlSignal& sig) {
  if (sig.scalar()) { return QString(); }
  return QString("[%1:%2]").arg(sig.msb).arg(sig.lsb);
}

}  // namespace

QString moduleHeader(const RtlDesign& design, const QString& moduleName) {
  QStringList ports;
  ports << portLine("input", "", "PCLK");
  ports << portLine("input", "", "PRESETn");
  ports << portLine("input", "", "PSEL");
  ports << portLine("input", "", "PENABLE");
  ports << portLine("input", "", "PWRITE");
  ports << portLine("input", "[8:0]", "PADDR");
  ports << portLine("input", "[31:0]", "PWDATA");
  ports << portLine("input", "[3:0]", "PSTRB");
  ports << portLine("output", "[31:0]", "PRDATA");
  ports << portLine("output", "", "PREADY");
  ports << portLine("output", "", "PSLVERR");
  for (const RtlSignal& sig : design.ports) {
    if (sig.direction == QLatin1String("internal")) { continue; }
    ports << portLine(sig.direction, signalRange(sig), sig.name);
  }
  QString out = "module " + moduleName + " (\n";
  for (int i = 0; i < ports.size(); ++i) {
    const bool last = i == ports.size() - 1;
    out += ports.at(i) + (last ? "\n" : ",\n");
  }
  out += ");";
  return out;
}

}  // namespace apb::verilog
