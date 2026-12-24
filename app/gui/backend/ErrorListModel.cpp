#include "backend/ErrorListModel.h"

ErrorListModel::ErrorListModel(QObject* parent)
    : QAbstractListModel(parent) {}

int ErrorListModel::rowCount(const QModelIndex& parent) const {
  return parent.isValid() ? 0 : static_cast<int>(items_.size());
}

QVariant ErrorListModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const int row = index.row();
  if (row < 0 || row >= static_cast<int>(items_.size())) { return {}; }
  const Item& item = items_.at(row);
  if (role == SheetRole) { return item.sheet; }
  if (role == CellRole) { return item.cell; }
  if (role == AddressRole) { return item.address; }
  if (role == CauseRole) { return item.cause; }
  if (role == ActionRole) { return item.action; }
  return {};
}

QHash<int, QByteArray> ErrorListModel::roleNames() const {
  return {{SheetRole, "sheet"},
          {CellRole, "cell"},
          {AddressRole, "address"},
          {CauseRole, "cause"},
          {ActionRole, "action"}};
}

void ErrorListModel::setErrors(const QVector<apb::ValidationError>& errors) {
  beginResetModel();
  items_.clear();
  for (const apb::ValidationError& err : errors) {
    Item item;
    item.sheet = err.sheet;
    item.cell = err.cell;
    item.address = err.address >= 0 ? QString::number(err.address)
                                    : QStringLiteral("-");
    item.cause = err.cause;
    item.action = err.action;
    items_.append(item);
  }
  endResetModel();
}

int ErrorListModel::count() const {
  return static_cast<int>(items_.size());
}
