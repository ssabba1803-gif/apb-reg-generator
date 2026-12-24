#pragma once
#include <QString>
#include "types/MapDocument.h"
#include "types/RtlDesign.h"

namespace apb {

// Builds the validated RtlDesign consumed by VerilogGenerator. Only called
// when the validation pass produced zero errors.
class RtlDesignBuilder {
 public:
  static RtlDesign build(const MapDocument& doc, const QString& moduleName);
};

}  // namespace apb
