#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb::verilog {

QString moduleHeader(const RtlDesign& design, const QString& moduleName);
QString storageDecls(const RtlDesign& design);
QString regWireDecls(const RtlDesign& design);
QString outputAssigns(const RtlDesign& design);
QString readWires(const RtlDesign& design);
QString readBlock(const RtlDesign& design);
QString writeBlock(const RtlDesign& design);

}  // namespace apb::verilog
