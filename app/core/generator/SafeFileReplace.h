#pragma once
#include <QString>

namespace apb {

// libxlsxwriter writes to the returned path. On Windows the path is always
// ASCII; replaceFile() then moves it onto the final (possibly Korean) path.
QString tempExcelPath(const QString& finalPath, const QString& kind);

// Windows: MoveFileExW(..., MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED).
// Linux/macOS: std::filesystem::rename.
bool replaceFile(const QString& tempPath, const QString& finalPath,
                 QString& error);

void removeFileQuiet(const QString& path);

}  // namespace apb
