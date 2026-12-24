#include <gtest/gtest.h>
#include "test_util.h"

TEST(Validator, BaseDocPasses) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
  ASSERT_EQ(result.design.signals.size(), 4);
  EXPECT_TRUE(result.design.bytes.at(0).used);
  EXPECT_EQ(result.design.bytes.at(2).initial, 18);
}

TEST(Validator, MissingBitAndOutOfRange) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows[0].bitSignal = "[6:0] regA";
  const apb::ValidationResult missing = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(missing, "누락"));

  apb::MapDocument wide = testutil::baseDoc();
  wide.rows[1].bitSignal =
      "[8] regE[6], [6] regF, [5:0] regE[5:0], [7] spare";
  const apb::ValidationResult over = testutil::validate(wide);
  EXPECT_TRUE(testutil::hasErrorContaining(over, "범위 초과"));
}

TEST(Validator, InitialValueErrors) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows[0].initialText = "256";
  EXPECT_TRUE(
      testutil::hasErrorContaining(testutil::validate(doc), "255를 초과"));
  doc.rows[0].initialText = "abc";
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(doc), "숫자가"));
  doc.rows[0].initialText = "";
  EXPECT_TRUE(
      testutil::hasErrorContaining(testutil::validate(doc), "비어"));
}

TEST(Validator, ReadOnlyMustBeUpperOX) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows[0].readOnlyText = "x";
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "허용되지 않습니다"));
}

TEST(Validator, DuplicateSignalBitAcrossAddresses) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows.append(testutil::makeRow(3, "[7:0] regA[7:0]"));
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "중복 할당"));
}

TEST(Validator, ReadOnlyConsistency) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows.append(testutil::makeRow(3, "[7:0] regA[7:0]", "0", "O"));
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "혼재"));
}

TEST(Validator, InputOnWritableBitIsError) {
  apb::MapDocument doc = testutil::baseDoc();
  doc.rows[2].readOnlyText = "X";
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(result, "Read Only = X"));
}

TEST(Validator, ConnectionChecks) {
  apb::MapDocument conflict = testutil::baseDoc();
  conflict.conns.append(testutil::makeConn("regA", "7:0", "output", 3));
  conflict.conns.append(testutil::makeConn("regA", "7:0", "input", 4));
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(conflict),
                                           "방향 충돌"));

  apb::MapDocument missingSignal = testutil::baseDoc();
  missingSignal.conns.append(testutil::makeConn("ghost", "0", "input", 3));
  EXPECT_TRUE(testutil::hasErrorContaining(
      testutil::validate(missingSignal), "Address Map에 없습니다"));

  apb::MapDocument missingBit = testutil::baseDoc();
  missingBit.conns[0].rangeText = "7:0";
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(missingBit),
                                           "매핑되지 않은 비트"));
}

TEST(Validator, ModuleNameMustBeIdentifier) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "9bad");
  EXPECT_TRUE(testutil::hasErrorContaining(result, "식별자"));
}
