#include "backend/AppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include "generator/TemplateWriter.h"
#include "parser/AddressMapReader.h"

void AppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  doc_ = apb::MapDocument();
  lastResult_ = apb::ValidationResult();
  errors_->setErrors({});
  codeText_.clear();
  codeReady_ = false;
  validationOk_ = false;
  errorDialogOpen_ = false;
  errorText_.clear();
  fileName_.clear();
  if (path.isEmpty()) {
    statusText_ = "파일 경로가 비어 있습니다.";
    errorText_ = "열 파일 경로를 확인하세요.";
    pushUi();
    return;
  }
  QString err;
  if (!apb::AddressMapReader::read(path, doc_, err)) {
    statusText_ = "엑셀 파일을 열지 못했습니다.";
    errorText_ = err;
    refreshPreview();
    pushUi();
    return;
  }
  fileName_ = QFileInfo(path).fileName();
  statusText_ = QString("엑셀을 읽었습니다. 사용 주소 %1개. "
                        "[검증 실행]을 눌러 주세요.")
                    .arg(doc_.usedCount());
  refreshPreview();
  pushUi();
}

void AppController::downloadTemplate(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    statusText_ = "템플릿을 저장하지 못했습니다.";
    errorText_ = "저장할 파일 경로가 비어 있습니다.";
    pushUi();
    return;
  }
  QString err;
  if (!apb::TemplateWriter::write(path, err)) {
    statusText_ = "템플릿을 저장하지 못했습니다.";
    errorText_ = err;
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "템플릿을 저장했습니다: " + path;
  pushUi();
}

void AppController::saveVerilog(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = "저장할 Verilog 파일 경로가 비어 있습니다.";
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = "먼저 [RTL 생성]을 실행하세요.";
    pushUi();
    return;
  }
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    errorText_ = "파일을 열 수 없습니다: " + file.errorString();
    pushUi();
    return;
  }
  const QByteArray data = codeText_.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = "Verilog 파일 저장 실패: " + file.errorString();
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "Verilog 파일을 저장했습니다: " + path;
  pushUi();
}
