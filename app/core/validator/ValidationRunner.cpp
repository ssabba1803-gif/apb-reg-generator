#include "validator/ValidationRunner.h"
#include <QSet>
#include "validator/CompletenessValidator.h"
#include "validator/ConnectionValidator.h"
#include "validator/IdentifierRules.h"
#include "validator/MapValidator.h"
#include "validator/RtlDesignBuilder.h"
#include "validator/SignalMerger.h"

namespace apb {
namespace {

void appendModuleError(QVector<ValidationError>& errors, const QString& cause,
                       const QString& action) {
  ValidationError err;
  err.sheet = QStringLiteral("Module Name");
  err.cell = QStringLiteral("module");
  err.cause = cause;
  err.action = action;
  errors.append(err);
}

QSet<QString> collectSignalNames(const MapDocument& doc) {
  QSet<QString> names;
  QSet<QString> inputs;
  for (const SignalConn& conn : doc.conns) {
    if (conn.direction == QLatin1String("input")) {
      inputs.insert(conn.name);
    }
  }
  for (const AddressRow& row : doc.rows) {
    if (!row.used) { continue; }
    for (const FieldDef& f : row.fields) {
      if (!f.valid()) { continue; }
      names.insert(f.signal);
      if (!inputs.contains(f.signal)) {
        names.insert(regInternalName(f.signal));
      }
    }
  }
  for (const SignalConn& conn : doc.conns) {
    const QString name = conn.name.trimmed();
    if (!name.isEmpty()) { names.insert(name); }
  }
  return names;
}

void checkSignalModuleClash(const MapDocument& doc, const QString& moduleName,
                            QVector<ValidationError>& errors) {
  const QString mod = moduleName.trimmed();
  if (mod.isEmpty()) { return; }
  if (!collectSignalNames(doc).contains(mod)) { return; }
  appendModuleError(errors,
                    QString("Signal/내부 이름 '%1'이(가) 모듈명과 같아 "
                            "선언이 충돌합니다").arg(mod),
                    "모듈명 또는 Signal 이름 중 하나를 바꾸세요.");
}

}  // namespace

ValidationResult ValidationRunner::run(MapDocument& doc,
                                       const QString& moduleName) {
  ValidationResult result;
  result.errors = doc.errors;
  MapValidator::validate(doc, result.errors);
  CompletenessValidator::validate(doc, result.errors);
  SignalMerger::validate(doc, result.errors);
  ConnectionValidator::validate(doc, result.errors);
  const QString mod = moduleName.trimmed();
  const QString modErr = moduleNameError(mod);
  if (!modErr.isEmpty()) {
    appendModuleError(result.errors, modErr,
                      "영문/밑줄로 시작하는 유효한 Verilog 식별자를 입력하세요 "
                      "(예: apb_reg_map).");
    return result;
  }
  checkSignalModuleClash(doc, mod, result.errors);
  if (result.errors.isEmpty()) {
    result.design = RtlDesignBuilder::build(doc, mod);
  }
  return result;
}

}  // namespace apb
