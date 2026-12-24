#include "validator/ValidationRunner.h"
#include "validator/CompletenessValidator.h"
#include "validator/ConnectionValidator.h"
#include "validator/IdentifierRules.h"
#include "validator/MapValidator.h"
#include "validator/RtlDesignBuilder.h"
#include "validator/SignalMerger.h"

namespace apb {

ValidationResult ValidationRunner::run(MapDocument& doc,
                                       const QString& moduleName) {
  ValidationResult result;
  result.errors = doc.errors;
  MapValidator::validate(doc, result.errors);
  CompletenessValidator::validate(doc, result.errors);
  SignalMerger::validate(doc, result.errors);
  ConnectionValidator::validate(doc, result.errors);
  const QString modErr = moduleNameError(moduleName);
  if (!modErr.isEmpty()) {
    ValidationError err;
    err.sheet = QStringLiteral("Module Name");
    err.cell = QStringLiteral("module");
    err.cause = modErr;
    err.action = "영문/밑줄로 시작하는 유효한 Verilog 식별자를 입력하세요 "
                 "(예: apb_reg_map).";
    result.errors.append(err);
  }
  if (result.errors.isEmpty()) {
    result.design = RtlDesignBuilder::build(doc, moduleName);
  }
  return result;
}

}  // namespace apb
