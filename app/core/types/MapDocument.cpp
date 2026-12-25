#include "types/MapDocument.h"
#include "types/AddressConstants.h"

namespace apb {

int MapDocument::usedCount() const {
  int count = 0;
  for (const AddressRow& row : rows) {
    if (row.used) { ++count; }
  }
  return count;
}

int MapDocument::usedByteCount() const {
  QVector<bool> seen(kAddressCount, false);
  int count = 0;
  for (const AddressRow& row : rows) {
    if (!row.used || !row.addressValid) { continue; }
    if (row.address < 0 || row.address >= kAddressCount) { continue; }
    if (seen[row.address]) { continue; }
    seen[row.address] = true;
    ++count;
  }
  return count;
}

}  // namespace apb
