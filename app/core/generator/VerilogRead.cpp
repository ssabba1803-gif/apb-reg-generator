#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {

QString readWordKey(int word) {
  const QString digits =
      QString("%1").arg(word, 3, 16, QLatin1Char('0')).toUpper();
  return QString("9'h") + digits;
}

QString byteReadExpr(const RtlDesign& design, const RtlByte& byte) {
  bool hasInput = false;
  for (int k = 0; k < kByteBits; ++k) {
    if (byte.bits[k].isInput) {
      hasInput = true;
      break;
    }
  }
  if (!hasInput) { return storageName(byte.address); }
  QStringList parts;
  for (int k = kByteBits - 1; k >= 0; --k) {
    const RtlBit& bit = byte.bits[k];
    if (!bit.isInput) {
      parts << storageName(byte.address) + "[" + QString::number(k) + "]";
      continue;
    }
    const RtlSignal* sig = findSignal(design, bit.signal);
    parts << (sig != nullptr ? bitRef(*sig, bit.sigBit) : QString("1'b0"));
  }
  return "{" + parts.join(", ") + "}";
}

}  // namespace

QString readWires(const RtlDesign& design) {
  QStringList lines;
  lines << "  // ---- Read data per used I2C byte address ----";
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    lines << QString("  wire [7:0] %1 = %2;")
                 .arg(readName(a), byteReadExpr(design, byte));
  }
  return lines.join("\n");
}

QString readBlock(const RtlDesign& design) {
  QStringList caseLines;
  for (int word = 0; word < kAddressCount; word += kLanes) {
    QStringList lanes;
    bool anyUsed = false;
    for (int lane = kLanes - 1; lane >= 0; --lane) {
      const int addr = word + lane;
      const bool used = addr < kAddressCount && design.bytes.at(addr).used;
      if (used) { anyUsed = true; }
      lanes << (used ? readName(addr) : QStringLiteral("8'h00"));
    }
    if (!anyUsed) { continue; }
    caseLines << QString("        9'h%1: rdata_mux = {%2};")
                     .arg(readWordKey(word).mid(3), lanes.join(", "));
  }
  QStringList lines;
  lines << "  // ---- APB4 read: PSEL && !PWRITE; unmapped -> 0 ----";
  lines << "  reg [31:0] rdata_mux;";
  lines << "  always @(*) begin";
  lines << "    rdata_mux = 32'h00000000;";
  lines << "    if (PSEL && !PWRITE) begin";
  lines << "      case (PADDR)";
  lines << caseLines;
  lines << "        default: rdata_mux = 32'h00000000;";
  lines << "      endcase";
  lines << "    end";
  lines << "  end";
  lines << "  assign PRDATA = rdata_mux;";
  lines << "  assign PREADY = 1'b1;";
  lines << "  assign PSLVERR = 1'b0;";
  return lines.join("\n");
}

}  // namespace apb::verilog
