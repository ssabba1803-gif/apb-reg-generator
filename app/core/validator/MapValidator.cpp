#include "validator/MapValidator.h"
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

QString addressStatusCause(IntStatus st, const QString& text) {
  if (st == IntStatus::Empty) {
    return QStringLiteral("Address 셀이 비어 있습니다");
  }
  if (st == IntStatus::Negative) {
    return QStringLiteral("Address에 음수가 입력되었습니다");
  }
  if (st == IntStatus::TooLarge) {
    return QStringLiteral("Address가 511을 초과했습니다");
  }
  return QString("Address '%1'이(가) 숫자가 아닙니다").arg(text.trimmed());
}

}  // namespace

void appendRowError(QVector<ValidationError>& errors, const QString& cell,
                    int address, const QString& cause,
                    const QString& action) {
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cell;
  err.address = address;
  err.cause = cause;
  err.action = action;
  errors.append(err);
}

void MapValidator::validate(MapDocument& doc,
                            QVector<ValidationError>& errors) {
  doc.fields.clear();
  QHash<int, int> seen;
  int used = 0;
  for (AddressRow& row : doc.rows) {
    checkAddressCell(row, seen, errors);
    if (!row.used) { continue; }
    ++used;
    validateUsedRow(doc, row, errors);
  }
  if (used > 0) { return; }
  appendRowError(errors, "B2", -1,
                 "사용 중인 주소가 없습니다(Bit/Signal이 모두 비어 있음)",
                 "최소 1개 주소의 Bit/Signal 열에 필드를 입력하세요.");
}

void MapValidator::checkAddressCell(AddressRow& row, QHash<int, int>& seen,
                                    QVector<ValidationError>& errors) {
  const int expected = expectedAddress(row.excelRow);
  const QString cell = cellRef(0, row.excelRow);
  row.address = expected;
  row.addressValid = false;
  int value = 0;
  const IntStatus st = parseIntStrict(row.addressText, kMaxAddress, value);
  if (st != IntStatus::Ok) {
    appendRowError(errors, cell, expected,
                   addressStatusCause(st, row.addressText),
                   "Address는 0~511 정수여야 합니다. 템플릿을 다시 사용하세요.");
    return;
  }
  row.address = value;
  row.addressValid = true;
  if (value != expected) {
    appendRowError(errors, cell, value,
                   QString("Address 값이 변경되었습니다(기대값 %1)").arg(expected),
                   "Address 열은 보호되어 있습니다. 0~511 순서로 되돌리세요.");
  }
  const int first = seen.value(value, -1);
  if (first < 0) {
    seen.insert(value, row.excelRow);
    return;
  }
  appendRowError(errors, cell, value,
                 QString("Address 중복: %1 (첫 행: %2행)").arg(value).arg(first),
                 "각 I2C 주소는 한 행에만 사용하세요.");
}

}  // namespace apb
