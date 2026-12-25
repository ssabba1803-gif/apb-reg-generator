#pragma once
#include <QHash>
#include <QString>
#include <QVector>
#include "types/MapDocument.h"
#include "types/ValidationError.h"

namespace apb {

struct SignalBitInfo {
  int address = -1;
  int excelRow = 0;       // Address Map row owning this signal bit
  QString readOnly;       // "O" / "X" (empty when invalid in Address Map)
};

using SignalBitMap = QHash<QString, QHash<int, SignalBitInfo>>;

struct DirectionOwner {
  QString direction;
  int excelRow = 0;
};

// Validates Signal Connection rows against the Address Map signals.
class ConnectionValidator {
 public:
  static void validate(MapDocument& doc, QVector<ValidationError>& errors);

 private:
  static SignalBitMap buildBitMap(const MapDocument& doc);
  static void checkRow(const SignalConn& conn, const SignalBitMap& bits,
                       QHash<QString, DirectionOwner>& owners,
                       QVector<ValidationError>& errors);
  static void checkInputReadOnly(const SignalConn& conn,
                                 const SignalBitMap& bits,
                                 QVector<ValidationError>& errors);
  static void checkFullCoverage(const MapDocument& doc,
                                const SignalBitMap& bits,
                                QVector<ValidationError>& errors);
  static void checkRegNameClash(const MapDocument& doc,
                                QVector<ValidationError>& errors);
};

void appendConnectionError(QVector<ValidationError>& errors,
                           const QString& cell, int address,
                           const QString& cause, const QString& action);

}  // namespace apb
