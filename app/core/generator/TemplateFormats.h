#pragma once
#ifdef APB_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace apb {

struct TemplateFormats {
  lxw_format* header = nullptr;
  lxw_format* lockedCenter = nullptr;
  lxw_format* lockedFormula = nullptr;
  lxw_format* unlockedText = nullptr;
  lxw_format* unlockedDec = nullptr;
};

TemplateFormats createTemplateFormats(lxw_workbook* wb);
bool writeAddressSheet(lxw_workbook* wb, const TemplateFormats& fmt);
bool writeConnectionSheet(lxw_workbook* wb, const TemplateFormats& fmt);

}  // namespace apb
#endif
