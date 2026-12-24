#pragma once
#include <QString>

namespace apb {

// Writes the 2-sheet Excel template (Address Map + Signal Connection).
class TemplateWriter {
 public:
  static bool write(const QString& filePath, QString& error);
};

}  // namespace apb
