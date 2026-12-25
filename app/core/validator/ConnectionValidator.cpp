#include "validator/ConnectionValidator.h"
#include "parser/ConnectionParser.h"
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

void checkSyntax(const SignalConn& conn, QVector<ValidationError>& errors) {
  const int row = conn.excelRow;
  if (!conn.nameError.isEmpty()) {
    appendConnectionError(errors, cellRef(0, row), -1, conn.nameError,
                          "Address Map의 Signal 이름과 일치시키세요.");
  }
  if (!conn.rangeError.isEmpty()) {
    appendConnectionError(errors, cellRef(1, row), -1, conn.rangeError,
                          "Bit Range 형식 예: 7:0 (또는 단일 비트 5)");
  }
  if (!conn.directionError.isEmpty()) {
    appendConnectionError(errors, cellRef(2, row), -1, conn.directionError,
                          "input 또는 output만 입력하세요.");
  }
}

}  // namespace

void appendConnectionError(QVector<ValidationError>& errors,
                           const QString& cell, int address,
                           const QString& cause, const QString& action) {
  ValidationError err;
  err.sheet = QStringLiteral("Signal Connection");
  err.cell = cell;
  err.address = address;
  err.cause = cause;
  err.action = action;
  errors.append(err);
}

SignalBitMap ConnectionValidator::buildBitMap(const MapDocument& doc) {
  SignalBitMap bits;
  for (const AddressRow& row : doc.rows) {
    if (!row.used) { continue; }
    for (const FieldDef& f : row.fields) {
      if (!f.valid()) { continue; }
      if (f.regMsb > kByteBits - 1 || f.regLsb < 0) { continue; }
      QHash<int, SignalBitInfo>& mapped = bits[f.signal];
      for (int k = f.regLsb; k <= f.regMsb; ++k) {
        const int sigBit = f.sigLsb + (k - f.regLsb);
        if (mapped.contains(sigBit)) { continue; }
        SignalBitInfo info;
        info.address = row.address;
        info.excelRow = row.excelRow;
        info.readOnly = row.readOnlyText.trimmed();
        mapped.insert(sigBit, info);
      }
    }
  }
  return bits;
}

void ConnectionValidator::validate(MapDocument& doc,
                                   QVector<ValidationError>& errors) {
  const SignalBitMap bits = buildBitMap(doc);
  QHash<QString, DirectionOwner> owners;
  for (SignalConn& conn : doc.conns) {
    ConnectionParser::parse(conn);
    checkSyntax(conn, errors);
    checkRow(conn, bits, owners, errors);
  }
  checkRegNameClash(doc, errors);
  checkFullCoverage(doc, bits, errors);
}

}  // namespace apb
