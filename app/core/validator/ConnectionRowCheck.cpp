#include "validator/ConnectionValidator.h"
#include <QStringList>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

bool checkSignalExists(const SignalConn& conn, const SignalBitMap& bits,
                       QVector<ValidationError>& errors) {
  if (!conn.hasName()) { return false; }
  if (bits.contains(conn.name)) { return true; }
  appendConnectionError(
      errors, cellRef(0, conn.excelRow), -1,
      QString("Signal '%1'이(가) Address Map에 없습니다").arg(conn.name),
      "Address Map에 매핑된 Signal 이름을 대소문자까지 일치시켜 입력하세요.");
  return false;
}

bool checkBitRange(const SignalConn& conn, const SignalBitMap& bits,
                   QVector<ValidationError>& errors) {
  if (!conn.hasRange()) { return false; }
  const auto itBits = bits.constFind(conn.name);
  if (itBits == bits.constEnd()) { return false; }
  const QHash<int, SignalBitInfo>& mapped = itBits.value();
  QStringList missing;
  for (int b = conn.lsb; b <= conn.msb; ++b) {
    if (!mapped.contains(b)) { missing << QString::number(b); }
  }
  if (missing.isEmpty()) { return true; }
  appendConnectionError(
      errors, cellRef(1, conn.excelRow), -1,
      QString("Signal '%1'에 매핑되지 않은 비트: %2")
          .arg(conn.name, missing.join(", ")),
      "Address Map에 매핑된 비트 범위만 연결하세요.");
  return false;
}

void checkDirectionConflict(const SignalConn& conn,
                            QHash<QString, DirectionOwner>& owners,
                            QVector<ValidationError>& errors) {
  if (!conn.hasDirection() || !conn.hasName()) { return; }
  const auto it = owners.constFind(conn.name);
  if (it == owners.constEnd()) {
    owners.insert(conn.name, DirectionOwner{conn.direction, conn.excelRow});
    return;
  }
  if (it->direction == conn.direction) { return; }
  appendConnectionError(
      errors, cellRef(2, conn.excelRow), -1,
      QString("Signal '%1' 방향 충돌: %2(첫 행 %3) vs %4")
          .arg(conn.name, it->direction)
          .arg(it->excelRow)
          .arg(conn.direction),
      "동일 Signal은 input 또는 output 한 방향만 허용합니다.");
}

}  // namespace

void ConnectionValidator::checkRow(const SignalConn& conn,
                                   const SignalBitMap& bits,
                                   QHash<QString, DirectionOwner>& owners,
                                   QVector<ValidationError>& errors) {
  if (!checkSignalExists(conn, bits, errors)) { return; }
  checkBitRange(conn, bits, errors);
  checkDirectionConflict(conn, owners, errors);
  checkInputReadOnly(conn, bits, errors);
}

}  // namespace apb
