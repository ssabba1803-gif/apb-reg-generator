#include "generator/VerilogGenerator.h"
#include <QStringList>
#include "generator/VerilogParts.h"

namespace apb {
namespace {

int usedByteCount(const RtlDesign& design) {
  int count = 0;
  for (const RtlByte& byte : design.bytes) {
    if (byte.used) { ++count; }
  }
  return count;
}

QString headerComment(const RtlDesign& design, const QString& moduleName) {
  QStringList lines;
  lines << "// ----------------------------------------------------------"
           "-------";
  lines << "// " + moduleName + " : APB4 register map (pure Verilog-2001)";
  lines << "// APB_Address = (I2C_Address / 4) * 4, "
           "Byte_Lane = I2C_Address % 4";
  lines << QString("// Used I2C byte addresses: %1, signals: %2")
               .arg(usedByteCount(design))
               .arg(static_cast<int>(design.ports.size()));
  lines << "// Ports: Signal Connection input/output only; others -> internal "
           "REG_*";
  lines << "// Write: PSEL && PENABLE && PWRITE && PSTRB[lane] "
           "(Read Only O ignored)";
  lines << "// Read: PRDATA when PSEL && !PWRITE; PREADY = 1, PSLVERR = 0";
  lines << "// Byte lanes: addr0=PWDATA[7:0], addr1=[15:8], "
           "addr2=[23:16], addr3=[31:24]";
  lines << "// ----------------------------------------------------------"
           "-------";
  return lines.join("\n");
}

}  // namespace

QString VerilogGenerator::generate(const RtlDesign& design,
                                   const QString& moduleName) {
  QStringList parts;
  parts << headerComment(design, moduleName);
  parts << verilog::moduleHeader(design, moduleName);
  parts << verilog::storageDecls(design);
  const QString regs = verilog::regWireDecls(design);
  if (!regs.isEmpty()) { parts << regs; }
  const QString assigns = verilog::outputAssigns(design);
  if (!assigns.isEmpty()) { parts << assigns; }
  parts << verilog::readWires(design);
  parts << verilog::readBlock(design);
  parts << verilog::writeBlock(design);
  parts << "endmodule";
  return parts.join("\n") + "\n";
}

}  // namespace apb
