#pragma once
#include <QString>
#include "types/AddressConstants.h"
#include "types/MapDocument.h"
#include "types/ValidationResult.h"
#include "validator/ValidationRunner.h"

namespace testutil {

inline apb::AddressRow makeRow(int address, const QString& bitSignal,
                               const QString& init = QStringLiteral("0"),
                               const QString& readOnly = QStringLiteral("X")) {
  apb::AddressRow row;
  row.excelRow = address + apb::kFirstDataRow;
  row.addressText = QString::number(address);
  row.address = address;
  row.bitSignal = bitSignal.trimmed();
  row.initialText = init.trimmed();
  row.readOnlyText = readOnly.trimmed();
  row.used = !row.bitSignal.isEmpty();
  row.addressValid = true;
  return row;
}

inline apb::SignalConn makeConn(const QString& name, const QString& range,
                                const QString& dir, int row = 2) {
  apb::SignalConn conn;
  conn.excelRow = row;
  conn.name = name;
  conn.rangeText = range;
  conn.directionText = dir;
  return conn;
}

inline apb::MapDocument baseDoc() {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(makeRow(0, QStringLiteral("[7:0] regA")));
  doc.rows.append(makeRow(
      1, QStringLiteral("[7] regE[6], [6] regF, [5:0] regE[5:0]")));
  doc.rows.append(makeRow(2, QStringLiteral("[7:0] cfgA[15:8]"),
                          QStringLiteral("18"), QStringLiteral("O")));
  doc.conns.append(makeConn(QStringLiteral("cfgA"), QStringLiteral("15:8"),
                            QStringLiteral("input")));
  return doc;
}

inline apb::ValidationResult validate(apb::MapDocument& doc,
                                      const QString& module = QStringLiteral(
                                          "apb_reg_map")) {
  return apb::ValidationRunner::run(doc, module);
}

inline bool hasErrorContaining(const apb::ValidationResult& result,
                               const QString& needle) {
  for (const apb::ValidationError& err : result.errors) {
    if (err.cause.contains(needle)) { return true; }
  }
  return false;
}

}  // namespace testutil
