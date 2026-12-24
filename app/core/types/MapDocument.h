#pragma once
#include <QString>
#include <QVector>
#include "types/AddressRow.h"
#include "types/SignalConn.h"
#include "types/ValidationError.h"

namespace apb {

// Raw workbook content read from the two Excel sheets.
struct MapDocument {
  bool loaded = false;
  QString filePath;
  QVector<AddressRow> rows;        // template rows 2..513 (512 entries)
  QVector<FieldDef> fields;        // parsed Bit/Signal fields (all rows)
  QVector<SignalConn> conns;       // Signal Connection rows
  QVector<ValidationError> errors; // reader-level errors (e.g. extra rows)

  int usedCount() const;
  int usedByteCount() const;
};

}  // namespace apb
