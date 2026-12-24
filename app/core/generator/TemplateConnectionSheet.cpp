#include "generator/TemplateFormats.h"

#ifdef APB_HAS_XLSXWRITER
namespace apb {
namespace {
constexpr int kPreparedRows = 256;
}

bool writeConnectionSheet(lxw_workbook* wb, const TemplateFormats& fmt) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Signal Connection");
  if (ws == nullptr) { return false; }
  const char* headers[] = {"Signal Name", "Bit Range", "Direction"};
  for (int c = 0; c < 3; ++c) {
    worksheet_write_string(ws, 0, static_cast<lxw_col_t>(c), headers[c],
                           fmt.header);
  }
  worksheet_set_column(ws, 0, 0, 28, nullptr);
  worksheet_set_column(ws, 1, 1, 14, nullptr);
  worksheet_set_column(ws, 2, 2, 14, nullptr);
  worksheet_freeze_panes(ws, 1, 0);
  // Blank unlocked cells so users can type rows without unprotecting the
  // sheet (up to kPreparedRows entries).
  for (int r = 1; r <= kPreparedRows; ++r) {
    const lxw_row_t row = static_cast<lxw_row_t>(r);
    worksheet_write_blank(ws, row, 0, fmt.unlockedText);
    worksheet_write_blank(ws, row, 1, fmt.unlockedText);
    worksheet_write_blank(ws, row, 2, fmt.unlockedText);
  }
  worksheet_protect(ws, nullptr, nullptr);
  return true;
}

}  // namespace apb
#endif
