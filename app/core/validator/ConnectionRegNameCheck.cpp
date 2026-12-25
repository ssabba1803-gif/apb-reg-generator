#include "validator/ConnectionValidator.h"
#include <QHash>
#include <QSet>
#include "parser/RangeUtil.h"
#include "validator/IdentifierRules.h"

namespace apb {
namespace {

bool isInputSignal(const MapDocument& doc, const QString& name) {
  for (const SignalConn& conn : doc.conns) {
    const bool isInput = conn.direction == QLatin1String("input");
    if (isInput && conn.name == name) { return true; }
  }
  return false;
}

QSet<QString> externalPorts(const MapDocument& doc) {
  QSet<QString> ports;
  for (const SignalConn& conn : doc.conns) {
    if (!conn.hasName() || !conn.hasDirection()) { continue; }
    ports.insert(conn.name);
  }
  return ports;
}

void appendClashError(QVector<ValidationError>& errors, int row,
                      const QString& signal, const QString& wire) {
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(1, row);
  err.cause = QString("Signal '%1'의 내부 이름 '%2'이(가) 다른 신호/포트와 "
                      "충돌합니다")
                  .arg(signal, wire);
  err.action = "같은 REG_ 이름이 겹치지 않게 Signal 이름 중 하나를 바꾸세요"
               "(이미 REG_로 시작하는 이름은 그대로 사용됩니다).";
  errors.append(err);
}

}  // namespace

void ConnectionValidator::checkRegNameClash(
    const MapDocument& doc, QVector<ValidationError>& errors) {
  const QSet<QString> ports = externalPorts(doc);
  QHash<QString, QString> wireOwner;
  QSet<QString> reported;
  for (const AddressRow& row : doc.rows) {
    if (!row.used) { continue; }
    for (const FieldDef& f : row.fields) {
      if (!f.valid() || f.signal.isEmpty()) { continue; }
      if (isInputSignal(doc, f.signal)) { continue; }
      const QString wire = regInternalName(f.signal);
      const QString key = f.signal + "#" + QString::number(row.excelRow);
      if (reported.contains(key)) { continue; }
      const bool portClash = wire != f.signal && ports.contains(wire);
      const auto it = wireOwner.constFind(wire);
      const bool wireClash =
          it != wireOwner.constEnd() && it.value() != f.signal;
      if (portClash || wireClash) {
        reported.insert(key);
        appendClashError(errors, row.excelRow, f.signal, wire);
      }
      if (!wireOwner.contains(wire)) { wireOwner.insert(wire, f.signal); }
    }
  }
}

}  // namespace apb
