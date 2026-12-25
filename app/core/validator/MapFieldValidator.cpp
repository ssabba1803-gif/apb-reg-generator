#include "validator/MapValidator.h"
#include "types/AddressConstants.h"
#include "parser/RangeUtil.h"
#include "validator/IdentifierRules.h"

namespace apb {

void MapValidator::validateField(const AddressRow& row, const FieldDef& field,
                                 QVector<ValidationError>& errors) {
  const QString cell = cellRef(1, row.excelRow);
  if (!field.parseError.isEmpty()) {
    appendRowError(errors, cell, row.address, field.parseError,
                   "형식: [Register_Bit_Range] Signal_Name[Signal_Bit_Range] "
                   "(예: [7:0] regA)");
    return;
  }
  if (field.sigMsb > kMaxSignalIndex || field.sigLsb < 0) {
    appendRowError(errors, cell, row.address,
                   QString("Signal 비트 범위 초과: %1 (허용 0~%2)")
                       .arg(rangeText(field.sigMsb, field.sigLsb))
                       .arg(kMaxSignalIndex),
                   "Signal 비트 범위를 0~1023 안으로 수정하세요.");
    return;
  }
  if (field.regWidth() != field.sigWidth()) {
    appendRowError(errors, cell, row.address,
                   QString("폭 불일치: Register 폭 %1 != Signal 폭 %2")
                       .arg(field.regWidth())
                       .arg(field.sigWidth()),
                   "Register와 Signal 비트 범위의 폭을 같게 맞추세요.");
  }
  const QString nameError = signalNameError(field.signal);
  if (nameError.isEmpty()) { return; }
  appendRowError(errors, cell, row.address,
                 QString("Signal '%1' 이름 오류: %2")
                     .arg(field.signal, nameError),
                 "APB 포트명·Verilog 예약어·RTL 내부 이름(r_NNN 등)과 "
                 "다른 Signal 이름을 쓰세요.");
}

}  // namespace apb
