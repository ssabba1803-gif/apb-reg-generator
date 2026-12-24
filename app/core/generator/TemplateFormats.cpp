#include "generator/TemplateFormats.h"

#ifdef APB_HAS_XLSXWRITER
namespace apb {

TemplateFormats createTemplateFormats(lxw_workbook* wb) {
  TemplateFormats fmt;
  fmt.header = workbook_add_format(wb);
  format_set_bold(fmt.header);
  format_set_bg_color(fmt.header, 0x202024);
  format_set_font_color(fmt.header, 0xFFFFFF);
  format_set_align(fmt.header, LXW_ALIGN_CENTER);

  fmt.lockedCenter = workbook_add_format(wb);
  format_set_align(fmt.lockedCenter, LXW_ALIGN_CENTER);
  format_set_bg_color(fmt.lockedCenter, 0x2A2A30);
  format_set_font_color(fmt.lockedCenter, 0xFFFFFF);

  fmt.lockedFormula = workbook_add_format(wb);
  format_set_bg_color(fmt.lockedFormula, 0x2A2A30);
  format_set_font_color(fmt.lockedFormula, 0xFFFFFF);
  format_set_align(fmt.lockedFormula, LXW_ALIGN_CENTER);

  fmt.unlockedText = workbook_add_format(wb);
  format_set_unlocked(fmt.unlockedText);
  format_set_bg_color(fmt.unlockedText, 0xFFFDE7);
  format_set_font_color(fmt.unlockedText, 0x111111);

  fmt.unlockedDec = workbook_add_format(wb);
  format_set_unlocked(fmt.unlockedDec);
  format_set_bg_color(fmt.unlockedDec, 0xFFFDE7);
  format_set_font_color(fmt.unlockedDec, 0x111111);
  format_set_num_format(fmt.unlockedDec, "0");
  format_set_align(fmt.unlockedDec, LXW_ALIGN_CENTER);
  return fmt;
}

}  // namespace apb
#endif
