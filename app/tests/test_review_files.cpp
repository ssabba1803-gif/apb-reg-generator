#include <gtest/gtest.h>
#include <QByteArray>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "generator/SafeFileReplace.h"

namespace {

QString readAll(const QString& path) {
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(file.readAll());
}

bool writeAll(const QString& path, const QByteArray& data) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly)) { return false; }
  return file.write(data) == data.size();
}

}  // namespace

TEST(SafeFileReplace, ReplaceCreatesAndOverwrites) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString temp = dir.filePath("temp.xlsx");
  const QString target = dir.filePath("결과 파일.xlsx");
  ASSERT_TRUE(writeAll(temp, "new"));
  QString error;
  EXPECT_TRUE(apb::replaceFile(temp, target, error)) << error.toStdString();
  EXPECT_EQ(readAll(target), QStringLiteral("new"));
  EXPECT_FALSE(QFile::exists(temp));
  const QString temp2 = dir.filePath("temp2.xlsx");
  ASSERT_TRUE(writeAll(temp2, "v2"));
  EXPECT_TRUE(apb::replaceFile(temp2, target, error)) << error.toStdString();
  EXPECT_EQ(readAll(target), QStringLiteral("v2"));
}

TEST(SafeFileReplace, TempExcelPathIsAsciiFileName) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString target = dir.filePath("한글 폴더.xlsx");
  const QString path = apb::tempExcelPath(target, "template");
  const QString name = QFileInfo(path).fileName();
  EXPECT_TRUE(name.startsWith("apbgen_template_"));
  EXPECT_TRUE(name.endsWith(".xlsx"));
  for (const QChar c : name) { EXPECT_LE(c.unicode(), 0x7F); }
}

TEST(SafeFileReplace, RemoveQuietIgnoresMissingFile) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString missing = dir.filePath("missing.xlsx");
  apb::removeFileQuiet(missing);
  EXPECT_FALSE(QFile::exists(missing));
}

TEST(SafeFileReplace, ReplaceMissingSourceFails) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  QString error;
  const QString target = dir.filePath("t.xlsx");
  EXPECT_FALSE(apb::replaceFile(dir.filePath("nope.xlsx"), target, error));
  EXPECT_FALSE(error.isEmpty());
}
