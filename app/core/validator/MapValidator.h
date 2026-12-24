#pragma once
#include <QHash>
#include <QVector>
#include "types/MapDocument.h"
#include "types/ValidationError.h"

namespace apb {

// Validates Address Map rows: Address cell, Read Only, Initial Value (DEC),
// Bit/Signal parsing and field-level checks.
class MapValidator {
 public:
  static void validate(MapDocument& doc, QVector<ValidationError>& errors);

 private:
  static void checkAddressCell(AddressRow& row, QHash<int, int>& seen,
                               QVector<ValidationError>& errors);
  static void validateUsedRow(MapDocument& doc, AddressRow& row,
                              QVector<ValidationError>& errors);
  static void validateReadOnly(AddressRow& row,
                               QVector<ValidationError>& errors);
  static void validateInitial(AddressRow& row,
                              QVector<ValidationError>& errors);
  static void validateField(const AddressRow& row, const FieldDef& field,
                            QVector<ValidationError>& errors);
};

void appendRowError(QVector<ValidationError>& errors, const QString& cell,
                    int address, const QString& cause,
                    const QString& action);

}  // namespace apb
