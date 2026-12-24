#pragma once
#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QString>
#include <QVector>
#include "types/AddressRow.h"

class PreviewTableModel : public QAbstractListModel {
  Q_OBJECT
 public:
  enum RoleId {
    AddressRole = Qt::UserRole + 1,
    BitSignalRole,
    DecRole,
    HexRole,
    ReadOnlyRole
  };

  explicit PreviewTableModel(QObject* parent = nullptr);
  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  void setRows(const QVector<apb::AddressRow>& rows);
  Q_INVOKABLE int count() const;

 private:
  struct Item {
    QString address;
    QString bitSignal;
    QString dec;
    QString hex;
    QString readOnly;
  };

  QVector<Item> items_;
};
