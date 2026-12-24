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

}  // namespace

bool isVerilogKeyword(const QString& word) {
  return verilogKeywords().contains(word);
}

bool isReservedPortName(const QString& word) {
  return reservedPortNames().contains(word);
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
  return QString();
}

}  // namespace apb
