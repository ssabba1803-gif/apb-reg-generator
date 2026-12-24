#include "validator/MapValidator.h"
#include "parser/BitSignalParser.h"
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

QString initialStatusCause(IntStatus st) {
  if (st == IntStatus::Empty) {
    return QStringLiteral("Initial Value (DEC)이 비어 있습니다");
  }
  if (st == IntStatus::Negative) {
    return QStringLiteral("Initial Value (DEC)에 음수가 있습니다");
  }
  if (st == IntStatus::TooLarge) {
    return QStringLiteral("Initial Value (DEC)이 255를 초과했습니다");
  }
  return QStringLiteral("Initial Value (DEC)이 숫자가 아닙니다");
}

}  // namespace

void MapValidator::validateUsedRow(MapDocument& doc, AddressRow& row,
                                   QVector<ValidationError>& errors) {
  validateReadOnly(row, errors);
  validateInitial(row, errors);
  row.fields = BitSignalParser::parse(row.bitSignal, row.address, row.excelRow);
  for (const FieldDef& field : row.fields) {
    doc.fields.append(field);
    validateField(row, field, errors);
  }
}

void MapValidator::validateReadOnly(AddressRow& row,
                                    QVector<ValidationError>& errors) {
  const QString ro = row.readOnlyText.trimmed();
  row.readOnlyText = ro;
  row.readOnlyValid = (ro == QLatin1String("O") || ro == QLatin1String("X"));
  if (row.readOnlyValid) { return; }
  const QString cause =
      ro.isEmpty() ? QStringLiteral("Read Only 값이 비어 있습니다")
                   : QString("Read Only 값 '%1'은(는) 허용되지 않습니다").arg(ro);
  appendRowError(errors, cellRef(4, row.excelRow), row.address, cause,
                 "대문자 O(읽기 전용) 또는 X(읽기/쓰기)만 입력하세요.");
}

void MapValidator::validateInitial(AddressRow& row,
                                   QVector<ValidationError>& errors) {
  int value = 0;
  const IntStatus st = parseIntStrict(row.initialText, kMaxInitial, value);
  row.initialValid = (st == IntStatus::Ok);
  if (row.initialValid) {
    row.initial = value;
    return;
  }
  appendRowError(errors, cellRef(2, row.excelRow), row.address,
                 initialStatusCause(st),
                 "0~255 정수를 입력하세요. HEX 열은 자동 계산됩니다.");
}

}  // namespace apb
