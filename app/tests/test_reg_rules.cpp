#include <gtest/gtest.h>
#include "test_util.h"
#include "validator/IdentifierRules.h"

TEST(RegRules, InternalNamePrefix) {
  EXPECT_EQ(apb::regInternalName("foo"), QStringLiteral("REG_foo"));
  EXPECT_EQ(apb::regInternalName("REG_foo"), QStringLiteral("REG_foo"));
  EXPECT_TRUE(apb::signalNameError("REG_foo").isEmpty());
  EXPECT_TRUE(apb::signalNameError("REG_ctrl").isEmpty());
}

TEST(RegRules, InternalAndRegPrefixedClash) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] foo"));
  doc.rows.append(testutil::makeRow(1, "[7:0] REG_foo"));
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "충돌"));
  EXPECT_TRUE(testutil::hasErrorContaining(result, "REG_foo"));
}

TEST(RegRules, OutputWireAndInputPortClash) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] foo"));
  doc.rows.append(testutil::makeRow(1, "[7:0] REG_foo", "0", "O"));
  doc.conns.append(testutil::makeConn("foo", "7:0", "output"));
  doc.conns.append(testutil::makeConn("REG_foo", "7:0", "input"));
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "충돌"));
}

TEST(RegRules, InputAndPrefixedInputDoNotClash) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] foo", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] REG_foo", "0", "O"));
  doc.conns.append(testutil::makeConn("foo", "7:0", "input"));
  doc.conns.append(testutil::makeConn("REG_foo", "7:0", "input"));
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
}

TEST(RegRules, ModuleNameClashWithRegWire) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] foo"));
  const apb::ValidationResult result = testutil::validate(doc, "REG_foo");
  EXPECT_TRUE(testutil::hasErrorContaining(result, "모듈명과 같아"));
}
