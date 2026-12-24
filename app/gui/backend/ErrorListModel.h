#pragma once
#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QString>
#include <QVector>
#include "types/ValidationError.h"

class ErrorListModel : public QAbstractListModel {
  Q_OBJECT
 public:
  enum RoleId {
    SheetRole = Qt::UserRole + 1,
    CellRole,
    AddressRole,
    CauseRole,
    ActionRole
  };

  explicit ErrorListModel(QObject* parent = nullptr);
  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  void setErrors(const QVector<apb::ValidationError>& errors);
  Q_INVOKABLE int count() const;

 private:
  struct Item {
    QString sheet;
    QString cell;
    QString address;
    QString cause;
    QString action;
  };

  QVector<Item> items_;
};
