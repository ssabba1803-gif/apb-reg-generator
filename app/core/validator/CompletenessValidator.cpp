#include "validator/CompletenessValidator.h"
#include <QStringList>
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

bool rowHasParseError(const AddressRow& row) {
  for (const FieldDef& f : row.fields) {
    if (!f.parseError.isEmpty()) { return true; }
  }
  return false;
}

QString bitListText(const QVector<int>& bits) {
  QStringList parts;
  for (int b : bits) { parts << QString::number(b); }
  return parts.join(", ");
}

void pushBitError(QVector<ValidationError>& errors, const AddressRow& row,
                  const QString& cause, const QString& action) {
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(1, row.excelRow);
  err.address = row.address;
  err.cause = cause;
  err.action = action;
  errors.append(err);
}

void checkFieldRange(const AddressRow& row, const FieldDef& field,
                     int cover[kByteBits],
                     QVector<ValidationError>& errors) {
  if (field.regMsb > kByteBits - 1 || field.regLsb < 0) {
    pushBitError(errors, row,
                 QString("레지스터 비트 범위 초과: %1 (0~7만 허용)")
                     .arg(rangeText(field.regMsb, field.regLsb)),
                 "Register_Bit_Range를 0~7 범위 안으로 수정하세요.");
    return;
  }
  for (int k = field.regLsb; k <= field.regMsb; ++k) { ++cover[k]; }
}

}  // namespace

void CompletenessValidator::validate(const MapDocument& doc,
                                     QVector<ValidationError>& errors) {
  for (const AddressRow& row : doc.rows) {
    if (!row.used || rowHasParseError(row)) { continue; }
    int cover[kByteBits] = {0};
    for (const FieldDef& f : row.fields) {
      checkFieldRange(row, f, cover, errors);
    }
    QVector<int> missing;
    QVector<int> duplicate;
    for (int k = 0; k < kByteBits; ++k) {
      if (cover[k] == 0) { missing.append(k); }
      if (cover[k] > 1) { duplicate.append(k); }
    }
    if (!missing.isEmpty()) {
      pushBitError(errors, row,
                   QString("레지스터 비트 누락: %1 (8비트 완전성 위반)")
                       .arg(bitListText(missing)),
                   "누락된 비트를 Bit/Signal에 추가하거나 범위를 조정하세요.");
    }
    if (!duplicate.isEmpty()) {
      pushBitError(errors, row,
                   QString("레지스터 비트 중복 할당: %1")
                       .arg(bitListText(duplicate)),
                   "각 레지스터 비트는 한 필드에만 매핑하세요.");
    }
  }
}

}  // namespace apb
