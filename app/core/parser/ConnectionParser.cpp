#include "parser/ConnectionParser.h"
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {

void ConnectionParser::parse(SignalConn& conn) {
  conn.name = conn.name.trimmed();
  conn.rangeText = conn.rangeText.trimmed();
  conn.directionText = conn.directionText.trimmed();
  conn.direction.clear();
  conn.nameError.clear();
  conn.rangeError.clear();
  conn.directionError.clear();
  conn.msb = -1;
  conn.lsb = -1;
  if (conn.name.isEmpty()) {
    conn.nameError = "Signal Name이 비어 있습니다";
  } else if (!isIdentifier(conn.name)) {
    conn.nameError = "Signal Name이 유효한 Verilog 식별자가 아닙니다";
  }
  const RangeParse range = parseRangeText(conn.rangeText);
  if (conn.rangeText.isEmpty()) {
    conn.rangeError = "Bit Range가 비어 있습니다";
  } else if (range.ok && range.msb > kMaxSignalIndex) {
    conn.rangeError = QString("Bit Range가 허용 상한(%1)을 초과했습니다")
                          .arg(kMaxSignalIndex);
  } else if (range.ok) {
    conn.msb = range.msb;
    conn.lsb = range.lsb;
  } else if (range.reversed) {
    conn.rangeError = "Bit Range가 역순입니다(msb < lsb)";
  } else {
    conn.rangeError = "Bit Range 형식이 잘못되었습니다(예: 7:0 또는 5)";
  }
  const QString dir = conn.directionText.toLower();
  if (dir == QLatin1String("input") || dir == QLatin1String("output")) {
    conn.direction = dir;
    return;
  }
  if (dir.isEmpty()) {
    conn.directionError = "Direction이 비어 있습니다";
    return;
  }
  conn.directionError =
      QString("Direction '%1'은(는) 허용되지 않습니다").arg(conn.directionText);
}

}  // namespace apb
