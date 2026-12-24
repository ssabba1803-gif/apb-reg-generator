#include <gtest/gtest.h>
#include "parser/BitSignalParser.h"
#include "parser/RangeUtil.h"
#include "validator/IdentifierRules.h"

TEST(RangeUtil, RangeBasics) {
  const apb::RangeParse a = apb::parseRangeText("[7:0]");
  EXPECT_TRUE(a.ok);
  EXPECT_EQ(a.msb, 7);
  EXPECT_EQ(a.lsb, 0);
  const apb::RangeParse single = apb::parseRangeText("5");
  EXPECT_TRUE(single.ok);
  EXPECT_EQ(single.msb, 5);
  EXPECT_EQ(single.lsb, 5);
  const apb::RangeParse bad = apb::parseRangeText("3:5");
  EXPECT_FALSE(bad.ok);
  EXPECT_TRUE(bad.reversed);
  EXPECT_FALSE(apb::parseRangeText("[7:0").ok);
}

TEST(RangeUtil, IntAndHex) {
  int value = 0;
  EXPECT_EQ(apb::parseIntStrict("0", 255, value), apb::IntStatus::Ok);
  EXPECT_EQ(value, 0);
  EXPECT_EQ(apb::parseIntStrict("256", 255, value),
            apb::IntStatus::TooLarge);
  EXPECT_EQ(apb::parseIntStrict("-1", 255, value), apb::IntStatus::Negative);
  EXPECT_EQ(apb::parseIntStrict("", 255, value), apb::IntStatus::Empty);
  EXPECT_EQ(apb::parseIntStrict("0x0A", 255, value),
            apb::IntStatus::NotNumber);
  EXPECT_EQ(apb::formatHex2(10), QStringLiteral("0x0A"));
  EXPECT_EQ(apb::formatHex2(255), QStringLiteral("0xFF"));
  EXPECT_EQ(apb::cellRef(4, 12), QStringLiteral("E12"));
}

TEST(BitSignalParser, SplitsFieldsAndMapsSignalRange) {
  const QVector<apb::FieldDef> fields = apb::BitSignalParser::parse(
      "[7] regE[6], [6] regF, [5:0] regE[5:0]", 1, 3);
  ASSERT_EQ(fields.size(), 3);
  EXPECT_TRUE(fields[0].valid());
  EXPECT_EQ(fields[0].signal, QStringLiteral("regE"));
  EXPECT_EQ(fields[0].regMsb, 7);
  EXPECT_EQ(fields[0].sigMsb, 6);
  EXPECT_EQ(fields[1].signal, QStringLiteral("regF"));
  EXPECT_EQ(fields[1].sigMsb, 0);
  EXPECT_EQ(fields[2].regMsb, 5);
  EXPECT_EQ(fields[2].sigLsb, 0);
}

TEST(BitSignalParser, DefaultsAndErrors) {
  const QVector<apb::FieldDef> mapped =
      apb::BitSignalParser::parse("[7:0] cfgA[15:8]", 2, 4);
  ASSERT_EQ(mapped.size(), 1);
  EXPECT_TRUE(mapped[0].valid());
  EXPECT_EQ(mapped[0].sigMsb, 15);
  EXPECT_EQ(mapped[0].sigLsb, 8);
  const QVector<apb::FieldDef> def =
      apb::BitSignalParser::parse("[3:0] data", 0, 2);
  ASSERT_EQ(def.size(), 1);
  EXPECT_TRUE(def[0].valid());
  EXPECT_EQ(def[0].sigMsb, 3);
  EXPECT_EQ(def[0].sigLsb, 0);
  const QVector<apb::FieldDef> bad =
      apb::BitSignalParser::parse("[7:0 1bad", 0, 2);
  ASSERT_EQ(bad.size(), 1);
  EXPECT_FALSE(bad[0].valid());
}

TEST(IdentifierRules, ModuleAndSignalNames) {
  EXPECT_TRUE(apb::moduleNameError("apb_reg_map").isEmpty());
  EXPECT_FALSE(apb::moduleNameError("1abc").isEmpty());
  EXPECT_FALSE(apb::moduleNameError("module").isEmpty());
  EXPECT_FALSE(apb::moduleNameError("").isEmpty());
  EXPECT_FALSE(apb::signalNameError("PSEL").isEmpty());
  EXPECT_FALSE(apb::signalNameError("wire").isEmpty());
  EXPECT_TRUE(apb::signalNameError("regA").isEmpty());
}
