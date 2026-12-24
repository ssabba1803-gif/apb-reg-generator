#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb {

// Generates pure Verilog-2001 APB4 (PSTRB[3:0]) register-map RTL.
class VerilogGenerator {
 public:
  static QString generate(const RtlDesign& design,
                          const QString& moduleName);
};

}  // namespace apb
