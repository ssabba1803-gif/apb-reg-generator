#include "backend/AppController.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QStringList>
#include <QUrl>
#include "validator/IdentifierRules.h"

AppController::AppController(QObject* parent) : QObject(parent) {
  preview_ = new PreviewTableModel(this);
  errors_ = new ErrorListModel(this);
  moduleError_ = apb::moduleNameError(moduleName_);
  statusText_ = QStringLiteral(
      "템플릿을 내려받아 Bit/Signal을 채운 뒤 엑셀 파일을 여세요.");
  pushUi();
}

QObject* AppController::previewModel() const { return preview_; }

QObject* AppController::errorModel() const { return errors_; }

QString AppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void AppController::refreshPreview() {
  preview_->setRows(doc_.rows);
}

void AppController::closeErrors() {
  errorDialogOpen_ = false;
  pushUi();
}

void AppController::copyErrors() {
  QStringList lines;
  for (const apb::ValidationError& err : lastResult_.errors) {
    lines << err.toText();
  }
  QGuiApplication::clipboard()->setText(lines.join("\n"));
  statusText_ = QString("오류 목록 %1건을 클립보드에 복사했습니다.")
                    .arg(lastResult_.errorCount());
  pushUi();
}

void AppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", doc_.loaded);
  map.insert("fileName", fileName_);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("moduleName", moduleName_);
  map.insert("moduleError", moduleError_);
  map.insert("moduleValid", moduleError_.isEmpty());
  map.insert("validationOk", validationOk_);
  map.insert("errorCount", lastResult_.errorCount());
  map.insert("errorDialogOpen", errorDialogOpen_);
  map.insert("codeReady", codeReady_);
  map.insert("codeText", codeText_);
  map.insert("previewCount", preview_->count());
  ui_ = map;
  emit uiChanged();
}
