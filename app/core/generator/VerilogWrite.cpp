#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {

QString wordKey(int word) {
  const QString digits =
      QString("%1").arg(word, 3, 16, QLatin1Char('0')).toUpper();
  return QString("9'h") + digits;
}

QString writeStatement(const RtlByte& byte, int mask, int lane) {
  const QString reg = storageName(byte.address);
  if (mask == 0xFF) { return reg + " <= " + pwSlice(lane) + ";"; }
  return reg + " <= (" + reg + " & " + hex8((~mask) & 0xFF) + ") | (" +
         pwSlice(lane) + " & " + hex8(mask) + ");";
}

QString writeCaseBody(const RtlDesign& design, int word) {
  QStringList lines;
  for (int lane = 0; lane < kLanes; ++lane) {
    const int addr = word + lane;
    if (addr >= kAddressCount) { continue; }
    const RtlByte& byte = design.bytes.at(addr);
    const int mask = writeMask(byte);
    if (!byte.used || mask == 0) { continue; }
    const QString stmt = writeStatement(byte, mask, lane);
    lines << QString("          if (PSTRB[%1]) %2").arg(lane).arg(stmt);
  }
  return lines.join("\n");
}

}  // namespace

QString storageDecls(const RtlDesign& design) {
  QStringList lines;
  lines << "  // ---- Register storage: 1 byte per used I2C address ----";
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!usesStorage(byte)) { continue; }
    lines << QString("  reg [7:0] %1;  // I2C %2, init %3")
                 .arg(storageName(a))
                 .arg(a)
                 .arg(hex8(byte.initial));
  }
  return lines.join("\n");
}

QString writeBlock(const RtlDesign& design) {
  QStringList resetLines;
  QStringList caseLines;
  bool anyWritable = false;
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!usesStorage(byte)) { continue; }
    resetLines << QString("      %1 <= %2;")
                      .arg(storageName(a), hex8(byte.initial));
  }
  for (int word = 0; word < kAddressCount; word += kLanes) {
    const QString body = writeCaseBody(design, word);
    if (body.isEmpty()) { continue; }
    anyWritable = true;
    caseLines << QString("        %1: begin").arg(wordKey(word));
    caseLines << body;
    caseLines << "        end";
  }
  QStringList lines;
  lines << "  // ---- APB4 write: PSTRB lanes; Read Only O ignored ----";
  lines << "  always @(posedge PCLK or negedge PRESETn) begin";
  lines << "    if (!PRESETn) begin";
  lines << resetLines;
  lines << "    end";
  if (anyWritable) {
    lines << "    else if (PSEL && PENABLE && PWRITE) begin";
    lines << "      case (PADDR)";
    lines << caseLines;
    lines << "        default: begin end";
    lines << "      endcase";
    lines << "    end";
  }
  lines << "  end";
  return lines.join("\n");
}

}  // namespace apb::verilog
