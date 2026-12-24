#pragma once
#include <QVector>
#include "types/MapDocument.h"
#include "types/ValidationError.h"

namespace apb {

// Cross-address signal checks: duplicate signal-bit allocation and Read Only
// consistency when one signal spans several addresses.
class SignalMerger {
 public:
  static void validate(const MapDocument& doc,
                       QVector<ValidationError>& errors);

 private:
  static void checkDuplicateBits(const MapDocument& doc,
                                 QVector<ValidationError>& errors);
  static void checkReadOnlyConsistency(const MapDocument& doc,
                                       QVector<ValidationError>& errors);
};

}  // namespace apb
