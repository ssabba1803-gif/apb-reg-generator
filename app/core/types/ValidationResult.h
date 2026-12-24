#pragma once
#include <QVector>
#include "types/RtlDesign.h"
#include "types/ValidationError.h"

namespace apb {

struct ValidationResult {
  QVector<ValidationError> errors;
  RtlDesign design;

  bool ok() const { return errors.isEmpty(); }
  int errorCount() const { return static_cast<int>(errors.size()); }
};

}  // namespace apb
