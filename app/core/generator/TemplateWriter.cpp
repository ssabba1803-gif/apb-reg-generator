#include "generator/TemplateWriter.h"
#include "generator/SafeFileReplace.h"

#ifdef APB_HAS_XLSXWRITER
#include <xlsxwriter.h>
#include "generator/TemplateFormats.h"

namespace apb {

bool TemplateWriter::write(const QString& filePath, QString& error) {
  const QString tempPath = tempExcelPath(filePath, "template");
  lxw_workbook_options opts{};
  lxw_workbook* wb =
      workbook_new_opt(tempPath.toUtf8().constData(), &opts);
  if (wb == nullptr) {
    error = "템플릿 파일을 만들 수 없습니다: " + filePath;
    return false;
  }
  const TemplateFormats fmt = createTemplateFormats(wb);
  const bool sheetsOk =
      writeAddressSheet(wb, fmt) && writeConnectionSheet(wb, fmt);
  const lxw_error closeErr = workbook_close(wb);
  if (!sheetsOk) {
    removeFileQuiet(tempPath);
    error = "템플릿 시트를 생성하지 못했습니다.";
    return false;
  }
  if (closeErr != LXW_NO_ERROR) {
    removeFileQuiet(tempPath);
    error = QString("템플릿 파일 쓰기 실패(코드 %1)")
                .arg(static_cast<int>(closeErr));
    return false;
  }
  if (!replaceFile(tempPath, filePath, error)) {
    removeFileQuiet(tempPath);
    return false;
  }
  return true;
}

}  // namespace apb
#else
namespace apb {
bool TemplateWriter::write(const QString&, QString& error) {
  error = "libxlsxwriter v1.2.2가 반입되지 않아 이 빌드에서는 템플릿을 "
          "만들 수 없습니다.";
  return false;
}
}  // namespace apb
#endif
