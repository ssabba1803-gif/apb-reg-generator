#pragma once
#include "types/SignalConn.h"

namespace apb {

// Normalizes and syntax-checks one Signal Connection row. Errors land in the
// SignalConn nameError / rangeError / directionError fields.
class ConnectionParser {
 public:
  static void parse(SignalConn& conn);
};

}  // namespace apb
