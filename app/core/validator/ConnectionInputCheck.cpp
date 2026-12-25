#include "validator/ConnectionValidator.h"
#include <QHash>
#include <QSet>
#include "parser/RangeUtil.h"

namespace apb {

void ConnectionValidator::checkInputReadOnly(
    const SignalConn& conn, const SignalBitMap& bits,
    QVector<ValidationError>& errors) {
  if (conn.direction != QLatin1String("input") || !conn.hasRange()) { return; }
  const auto itBits = bits.constFind(conn.name);
  if (itBits == bits.constEnd()) { return; }
  const QHash<int, SignalBitInfo>& mapped = itBits.value();
  QSet<int> reported;
  for (int b = conn.lsb; b <= conn.msb; ++b) {
    const auto it = mapped.constFind(b);
    if (it == mapped.constEnd()) { continue; }
    const SignalBitInfo& info = it.value();
    if (info.readOnly != QLatin1String("X")) { continue; }
    if (reported.contains(info.address)) { continue; }
    reported.insert(info.address);
    appendConnectionError(
        errors, cellRef(2, conn.excelRow), info.address,
        QString("input 연결 비트 '%1[%2]'의 주소 %3이(가) Read Only = X "
                "(Address Map E%4)")
            .arg(conn.name)
            .arg(b)
            .arg(info.address)
            .arg(info.excelRow),
        QString("주소 %1의 Read Only를 O로 바꾸거나 방향을 output으로 "
                "수정하세요.")
            .arg(info.address));
  }
}

}  // namespace apb
