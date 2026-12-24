#pragma once
#include <QString>
#include "types/MapDocument.h"
#include "types/ValidationResult.h"

namespace apb {

// Runs every validation pass, collecting all errors (no early stop) and only
// building RtlDesign when zero errors were found.
class ValidationRunner {
 public:
  static ValidationResult run(MapDocument& doc, const QString& moduleName);
};

}  // namespace apb
