#include "generator/SafeFileReplace.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <filesystem>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

namespace apb {
namespace {

#ifdef _WIN32
bool isAscii(const QString& text) {
  for (const QChar c : text) { if (c.unicode() > 0x7F) { return false; } }
  return true;
}

// 8.3 short path (e.g. C:\PROGRA~1) lets libxlsxwriter open files in
// non-ASCII folders when short names are enabled on the volume.
QString shortAsciiDir(const QString& dir) {
  const std::wstring w = dir.toStdWString();
  wchar_t buf[1024] = {0};
  const DWORD got = GetShortPathNameW(w.c_str(), buf, 1024);
  const QString s = (got == 0 || got >= static_cast<DWORD>(1024))
      ? QString() : QString::fromWCharArray(buf);
  return isAscii(s) ? s : QString();
}
#endif

QString uniqueName(const QString& kind) {
  const qint64 ms = QDateTime::currentMSecsSinceEpoch();
  const qint64 pid = QCoreApplication::applicationPid();
  return QString("apbgen_%1_%2_%3").arg(kind).arg(pid).arg(ms);
}

std::filesystem::path toFsPath(const QString& path) {
#ifdef _WIN32
  return std::filesystem::path(path.toStdWString());
#else
  return std::filesystem::path(path.toUtf8().toStdString());
#endif
}

}  // namespace

QString tempExcelPath(const QString& finalPath, const QString& kind) {
  const QFileInfo info(finalPath);
  const QString dir = info.absolutePath();
#ifdef _WIN32
  const QString shortDir = isAscii(dir) ? dir : shortAsciiDir(dir);
  const QString base = shortDir.isEmpty() ? QDir::tempPath() : shortDir;
  return base + "/" + uniqueName(kind) + ".xlsx";
#else
  return dir + "/." + uniqueName(kind) + ".xlsx";
#endif
}

bool replaceFile(const QString& tempPath, const QString& finalPath,
                 QString& error) {
#ifdef _WIN32
  const std::wstring src = toFsPath(tempPath).wstring();
  const std::wstring dst = toFsPath(finalPath).wstring();
  const DWORD flags = MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED;
  if (MoveFileExW(src.c_str(), dst.c_str(), flags)) { return true; }
  const DWORD code = GetLastError();
  error = QString("파일을 최종 경로로 옮기지 못했습니다: %1 (Win 오류 %2)")
              .arg(finalPath)
              .arg(static_cast<qulonglong>(code));
  return false;
#else
  std::error_code ec;
  std::filesystem::rename(toFsPath(tempPath), toFsPath(finalPath), ec);
  if (ec) {
    error = "파일 저장 실패: " + finalPath + " (" +
            QString::fromStdString(ec.message()) + ")";
    return false;
  }
  return true;
#endif
}

void removeFileQuiet(const QString& path) {
  std::error_code ec;
  std::filesystem::remove(toFsPath(path), ec);
}

}  // namespace apb
