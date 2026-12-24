#pragma once
#include <QVector>
#include "types/MapDocument.h"
#include "types/ValidationError.h"

namespace apb {

// Checks that every used I2C address covers register bits [7:0] exactly once.
class CompletenessValidator {
 public:
  static void validate(const MapDocument& doc,
                       QVector<ValidationError>& errors);
};

}  // namespace apb
