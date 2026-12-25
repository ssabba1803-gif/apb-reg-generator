#include "backend/PreviewTableModel.h"
#include "parser/RangeUtil.h"
#include "types/AddressConstants.h"

PreviewTableModel::PreviewTableModel(QObject* parent)
    : QAbstractListModel(parent) {}

int PreviewTableModel::rowCount(const QModelIndex& parent) const {
  return parent.isValid() ? 0 : static_cast<int>(items_.size());
}

QVariant PreviewTableModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const int row = index.row();
  if (row < 0 || row >= static_cast<int>(items_.size())) { return {}; }
  const Item& item = items_.at(row);
  if (role == AddressRole) { return item.address; }
  if (role == BitSignalRole) { return item.bitSignal; }
  if (role == DecRole) { return item.dec; }
  if (role == HexRole) { return item.hex; }
  if (role == ReadOnlyRole) { return item.readOnly; }
  return {};
}

QHash<int, QByteArray> PreviewTableModel::roleNames() const {
  return {{AddressRole, "address"},
          {BitSignalRole, "bitSignal"},
          {DecRole, "dec"},
          {HexRole, "hex"},
          {ReadOnlyRole, "readOnly"}};
}

void PreviewTableModel::setRows(const QVector<apb::AddressRow>& rows) {
  beginResetModel();
  items_.clear();
  for (const apb::AddressRow& row : rows) {
    if (!row.used) { continue; }
    Item item;
    item.address = row.addressValid ? QString::number(row.address)
                                    : row.addressText;
    item.bitSignal = row.bitSignal;
    item.dec = row.initialText;
    int decValue = 0;
    const bool decOk =
        apb::parseIntStrict(row.initialText, apb::kMaxInitial, decValue) ==
        apb::IntStatus::Ok;
    item.hex = decOk ? apb::formatHex2(decValue) : QStringLiteral("—");
    item.readOnly = row.readOnlyText;
    items_.append(item);
  }
  endResetModel();
}

int PreviewTableModel::count() const {
  return static_cast<int>(items_.size());
}
