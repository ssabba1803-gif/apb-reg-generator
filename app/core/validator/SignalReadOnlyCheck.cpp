#include "validator/SignalMerger.h"
#include <QHash>
#include <QSet>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

struct RoOwner {
  QString readOnly;
  int address = -1;
  int excelRow = 0;
};

void collectFirstOwners(const MapDocument& doc,
                        QHash<QString, RoOwner>& first) {
  for (const AddressRow& row : doc.rows) {
    if (!row.used || !row.readOnlyValid) { continue; }
    const QString ro = row.readOnlyText.trimmed();
    for (const FieldDef& f : row.fields) {
      if (!f.valid() || f.signal.isEmpty()) { continue; }
      if (first.contains(f.signal)) { continue; }
      first.insert(f.signal, RoOwner{ro, row.address, row.excelRow});
    }
  }
}

void reportMismatch(const AddressRow& row, const QString& signal,
                    const RoOwner& first, QSet<QString>& reported,
                    QVector<ValidationError>& errors) {
  const QString key = signal + "#" + QString::number(row.excelRow);
  if (reported.contains(key)) { return; }
  reported.insert(key);
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(4, row.excelRow);
  err.address = row.address;
  err.cause = QString("Signal '%1'의 Read Only가 주소 %2(%3)와 주소 %4(%5)에서 "
                      "혼재됨")
                  .arg(signal)
                  .arg(first.address)
                  .arg(first.readOnly)
                  .arg(row.address)
                  .arg(row.readOnlyText.trimmed());
  err.action = "동일 Signal을 쓰는 모든 주소의 Read Only를 O 또는 X로 통일하세요.";
  errors.append(err);
}

}  // namespace

void SignalMerger::checkReadOnlyConsistency(
    const MapDocument& doc, QVector<ValidationError>& errors) {
  QHash<QString, RoOwner> first;
  collectFirstOwners(doc, first);
  QSet<QString> reported;
  for (const AddressRow& row : doc.rows) {
    if (!row.used || !row.readOnlyValid) { continue; }
    const QString ro = row.readOnlyText.trimmed();
    for (const FieldDef& f : row.fields) {
      if (!f.valid() || f.signal.isEmpty()) { continue; }
      const auto it = first.constFind(f.signal);
      if (it == first.constEnd()) { continue; }
      if (it->readOnly == ro) { continue; }
      reportMismatch(row, f.signal, it.value(), reported, errors);
    }
  }
}

}  // namespace apb
