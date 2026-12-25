#include "backend/AppController.h"
#include "generator/VerilogGenerator.h"
#include "validator/IdentifierRules.h"
#include "validator/ValidationRunner.h"

void AppController::setModuleName(const QString& name) {
  moduleName_ = name.trimmed();
  moduleError_ = apb::moduleNameError(moduleName_);
  validationOk_ = false;
  codeReady_ = false;
  codeText_.clear();
  statusText_ = moduleError_.isEmpty()
      ? QString("모듈명이 설정되었습니다: %1").arg(moduleName_)
      : QString("모듈명을 확인하세요.");
  pushUi();
}

bool AppController::runValidation() {
  if (!doc_.loaded) {
    errorText_ = "먼저 엑셀 파일을 여세요.";
    pushUi();
    return false;
  }
  moduleError_ = apb::moduleNameError(moduleName_);
  lastResult_ = apb::ValidationRunner::run(doc_, moduleName_);
  errors_->setErrors(lastResult_.errors);
  validationOk_ = lastResult_.ok();
  refreshPreview();
  codeReady_ = false;
  codeText_.clear();
  errorDialogOpen_ = !validationOk_;
  errorText_.clear();
  const int signalCount =
      static_cast<int>(lastResult_.design.ports.size());
  statusText_ = validationOk_
      ? QString("검증 통과: 주소 %1개, 신호 %2개.")
            .arg(doc_.usedByteCount())
            .arg(signalCount)
      : QString("검증 오류 %1건. RTL 생성이 차단됩니다.")
            .arg(lastResult_.errorCount());
  pushUi();
  return validationOk_;
}

bool AppController::generateRtl() {
  if (!runValidation()) { return false; }
  codeText_ = apb::VerilogGenerator::generate(lastResult_.design, moduleName_);
  codeReady_ = true;
  errorDialogOpen_ = false;
  statusText_ = QString("RTL 생성 완료 (%1.v). [Verilog 저장]으로 저장하세요.")
                    .arg(moduleName_);
  pushUi();
  return true;
}
