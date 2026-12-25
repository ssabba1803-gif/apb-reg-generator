#include "validator/ConnectionValidator.h"
#include <QHash>
#include <QSet>
#include <QStringList>
#include <algorithm>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

struct Coverage {
  QSet<int> bits;
  int firstRow = 0;
};

void collectCoverage(const MapDocument& doc,
                     QHash<QString, Coverage>& cov) {
  for (const SignalConn& conn : doc.conns) {
    if (!conn.hasName() || !conn.hasRange()) { continue; }
    Coverage& c = cov[conn.name];
    if (c.firstRow == 0) { c.firstRow = conn.excelRow; }
    for (int b = conn.lsb; b <= conn.msb; ++b) { c.bits.insert(b); }
  }
}

QString rangesText(const QVector<int>& bits) {
  QStringList parts;
  int i = 0;
  while (i < bits.size()) {
    int j = i;
    while (j + 1 < bits.size() && bits.at(j + 1) == bits.at(j) + 1) { ++j; }
    if (i == j) {
      parts << QString::number(bits.at(i));
    } else {
      parts << QString("%1:%2").arg(bits.at(j)).arg(bits.at(i));
    }
    i = j + 1;
  }
  return parts.join(", ");
}

void reportMissing(const QString& signal, const Coverage& cov,
                   const QVector<int>& missing,
                   QVector<ValidationError>& errors) {
  appendConnectionError(
      errors, cellRef(0, cov.firstRow), -1,
      QString("Signal '%1'의 연결되지 않은 비트: %2 (방향은 신호 전체에 "
              "적용됩니다)")
          .arg(signal, rangesText(missing)),
      "Signal Connection에 누락된 비트 범위를 추가하거나, 외부 포트가 "
      "아니면 해당 행을 지우세요(목록에 없으면 내부 REG_*).");
}

}  // namespace

void ConnectionValidator::checkFullCoverage(
    const MapDocument& doc, const SignalBitMap& bits,
    QVector<ValidationError>& errors) {
  QHash<QString, Coverage> cov;
  collectCoverage(doc, cov);
  QStringList names = bits.keys();
  std::sort(names.begin(), names.end());
  for (const QString& name : names) {
    const auto cit = cov.constFind(name);
    if (cit == cov.constEnd()) { continue; }
    const auto bitIt = bits.constFind(name);
    if (bitIt == bits.constEnd()) { continue; }
    const QHash<int, SignalBitInfo>& mapped = bitIt.value();
    QVector<int> missing;
    for (auto bit = mapped.constBegin(); bit != mapped.constEnd(); ++bit) {
      if (!cit->bits.contains(bit.key())) { missing.append(bit.key()); }
    }
    if (missing.isEmpty()) { continue; }
    std::sort(missing.begin(), missing.end());
    reportMissing(name, cit.value(), missing, errors);
  }
}

}  // namespace apb
