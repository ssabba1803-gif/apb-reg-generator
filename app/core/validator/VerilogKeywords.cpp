#include <QStringList>
#include "validator/IdentifierRules.h"

namespace apb {

// Verilog-2001/2005 keywords plus common SystemVerilog reserved words, so a
// generated Verilog-2001 port or module name never collides with a keyword.
const QStringList& verilogKeywords() {
  static const QStringList kWords = QStringLiteral(
      "always and assign automatic begin buf bufif0 bufif1 case casex casez "
      "cell cmos config deassign default defparam design disable edge else "
      "end endcase endconfig endfunction endgenerate endmodule endprimitive "
      "endspecify endtable endtask event for force forever fork function "
      "generate genvar highz0 highz1 if ifnone incdir include initial inout "
      "input instance integer join large liblist library localparam "
      "macromodule medium module nand negedge nmos nor noshowcancelled not "
      "notif0 notif1 or output parameter pmos posedge primitive pull0 pull1 "
      "pulldown pullup pulsestyle_ondetect pulsestyle_onevent rcmos real "
      "realtime reg release repeat rnmos rpmos rtran rtranif0 rtranif1 "
      "scalared showcancelled signed small specify specparam strong0 strong1 "
      "supply0 supply1 table task time tran tranif0 tranif1 tri tri0 tri1 "
      "triand trior trireg unsigned use vectored wait wand weak0 weak1 while "
      "wire wor xnor xor "
      "bit byte chandle class const do enum export final import int "
      "interface logic longint modport new package priority ref return "
      "shortint shortreal static string struct super this typedef unique "
      "virtual void always_comb always_ff always_latch")
      .split(QLatin1Char(' '), Qt::SkipEmptyParts);
  return kWords;
}

}  // namespace apb
