#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "backend/ErrorListModel.h"
#include "backend/PreviewTableModel.h"
#include "types/MapDocument.h"
#include "types/ValidationResult.h"

class AppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QObject* previewModel READ previewModel CONSTANT)
  Q_PROPERTY(QObject* errorModel READ errorModel CONSTANT)
 public:
  explicit AppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }
  QObject* previewModel() const;
  QObject* errorModel() const;

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void downloadTemplate(const QString& pathOrUrl);
  Q_INVOKABLE void setModuleName(const QString& name);
  Q_INVOKABLE bool runValidation();
  Q_INVOKABLE bool generateRtl();
  Q_INVOKABLE void saveVerilog(const QString& pathOrUrl);
  Q_INVOKABLE void closeErrors();
  Q_INVOKABLE void copyErrors();

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void refreshPreview();
  void pushUi();

  PreviewTableModel* preview_ = nullptr;
  ErrorListModel* errors_ = nullptr;
  apb::MapDocument doc_;
  apb::ValidationResult lastResult_;
  QString moduleName_ = QStringLiteral("apb_reg_map");
  QString moduleError_;
  QString fileName_;
  QString statusText_;
  QString errorText_;
  QString codeText_;
  bool validationOk_ = false;
  bool codeReady_ = false;
  bool errorDialogOpen_ = false;
  QVariantMap ui_;
};
