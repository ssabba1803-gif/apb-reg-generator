#include "validator/IdentifierRules.h"
#include <QStringList>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

const QStringList& reservedPortNames() {
  static const QStringList kNames = {
      "PCLK",  "PRESETn", "PSEL",  "PENABLE", "PWRITE", "PADDR",
      "PWDATA", "PSTRB",  "PRDATA", "PREADY", "PSLVERR"};
  return kNames;
}

bool isDigits3(const QString& s) {
  if (s.size() != 3) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

}  // namespace

bool isVerilogKeyword(const QString& word) {
  return verilogKeywords().contains(word);
}

bool isReservedPortName(const QString& word) {
  return reservedPortNames().contains(word);
}

// Internal wire/reg names the RTL generator emits: r_NNN storage, rd_NNN
// read bytes and the rdata_mux read mux. A port with the same name would
// be declared twice in the generated Verilog.
bool isInternalRtlName(const QString& word) {
  if (word == QLatin1String("rdata_mux")) { return true; }
  if (word.startsWith(QLatin1String("rd_"))) {
    return isDigits3(word.mid(3));
  }
  if (word.startsWith(QLatin1String("r_"))) {
    return isDigits3(word.mid(2));
  }
  return false;
}

QString regInternalName(const QString& signal) {
  if (signal.startsWith(QLatin1String("REG_"))) { return signal; }
  return QStringLiteral("REG_") + signal;
}

QString moduleNameError(const QString& name) {
  const QString t = name.trimmed();
  if (t.isEmpty()) { return QStringLiteral("모듈명을 입력하세요"); }
  if (!isIdentifier(t)) {
    return QStringLiteral(
        "모듈명은 Verilog 식별자([A-Za-z_][A-Za-z0-9_]*)여야 합니다");
  }
  if (isVerilogKeyword(t)) {
    return QStringLiteral("Verilog 예약어는 모듈명으로 쓸 수 없습니다");
  }
  if (isReservedPortName(t)) {
    return QStringLiteral("APB4 고정 포트명은 모듈명으로 쓸 수 없습니다");
  }
  if (isInternalRtlName(t)) {
    return QStringLiteral(
        "생성 RTL 내부 이름(r_NNN, rd_NNN, rdata_mux)은 모듈명 불가");
  }
  return QString();
}

QString signalNameError(const QString& name) {
  if (!isIdentifier(name)) {
    return QStringLiteral("유효한 Verilog 식별자가 아닙니다");
  }
  if (isVerilogKeyword(name)) {
    return QStringLiteral("Verilog 예약어와 충돌합니다");
  }
  if (isReservedPortName(name)) {
    return QStringLiteral("APB4 고정 포트명과 충돌합니다");
  }
  if (isInternalRtlName(name)) {
    return QStringLiteral(
        "생성 RTL 내부 이름(r_NNN, rd_NNN, rdata_mux)과 충돌합니다");
  }
  return QString();
}

}  // namespace apb
