#include "validator/SignalMerger.h"
#include <QHash>
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

struct BitOwner {
  int address = -1;
  int regBit = -1;
  int excelRow = 0;
};

void pushMergeError(QVector<ValidationError>& errors, const AddressRow& row,
                    const QString& cause, const QString& action) {
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(1, row.excelRow);
  err.address = row.address;
  err.cause = cause;
  err.action = action;
  errors.append(err);
}

}  // namespace

void SignalMerger::validate(const MapDocument& doc,
                            QVector<ValidationError>& errors) {
  checkDuplicateBits(doc, errors);
  checkReadOnlyConsistency(doc, errors);
}

void SignalMerger::checkDuplicateBits(const MapDocument& doc,
                                      QVector<ValidationError>& errors) {
  QHash<QString, BitOwner> owners;
  for (const AddressRow& row : doc.rows) {
    if (!row.used) { continue; }
    for (const FieldDef& f : row.fields) {
      if (!f.valid() || f.signal.isEmpty()) { continue; }
      if (f.regMsb > kByteBits - 1 || f.regLsb < 0) { continue; }
      for (int k = f.regLsb; k <= f.regMsb; ++k) {
        const int sigBit = f.sigLsb + (k - f.regLsb);
        const QString key = f.signal + "[" + QString::number(sigBit) + "]";
        const BitOwner cur{row.address, k, row.excelRow};
        const auto it = owners.constFind(key);
        if (it == owners.constEnd()) {
          owners.insert(key, cur);
          continue;
        }
        if (it->address == cur.address && it->regBit == cur.regBit) {
          continue;
        }
        pushMergeError(errors, row,
                       QString("Signal %1 비트 중복 할당: 주소 %2(%3행)에 이미 "
                               "매핑됨")
                           .arg(key)
                           .arg(it->address)
                           .arg(it->excelRow),
                       "동일 Signal 비트는 한 주소에만 매핑하세요.");
      }
    }
  }
}

}  // namespace apb
