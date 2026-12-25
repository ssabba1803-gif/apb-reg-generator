#include <gtest/gtest.h>
#include <QStringList>
#include "parser/ConnectionParser.h"
#include "test_util.h"
#include "validator/IdentifierRules.h"

TEST(ValidatorExtra, InternalRtlNamesBlocked) {
  const QStringList bad = {"r_000", "rd_012", "rdata_mux", "r_511"};
  for (const QString& name : bad) {
    apb::MapDocument doc;
    doc.loaded = true;
    doc.rows.append(testutil::makeRow(0, "[7:0] " + name));
    const apb::ValidationResult result = testutil::validate(doc);
    EXPECT_TRUE(testutil::hasErrorContaining(result, "내부 이름"))
        << name.toStdString();
  }
  EXPECT_TRUE(apb::signalNameError("r_1234").isEmpty());
  EXPECT_TRUE(apb::signalNameError("r_12").isEmpty());
  EXPECT_FALSE(apb::signalNameError("rd_000").isEmpty());
}

TEST(ValidatorExtra, SignalNameEqualsModuleName) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "regA");
  EXPECT_TRUE(testutil::hasErrorContaining(result, "모듈명과 같아"));
}

TEST(ValidatorExtra, ConnectionMustCoverAllSignalBits) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] st", "0", "O"));
  doc.conns.append(testutil::makeConn("st", "3:0", "input"));
  const apb::ValidationResult partial = testutil::validate(doc);
  EXPECT_TRUE(testutil::hasErrorContaining(partial, "연결되지 않은 비트"));
  EXPECT_TRUE(testutil::hasErrorContaining(partial, "7:4"));

  apb::MapDocument full = doc;
  full.conns[0].rangeText = "7:0";
  EXPECT_TRUE(testutil::validate(full).ok());
}

TEST(ValidatorExtra, SignalBitCap) {
  apb::MapDocument ok;
  ok.loaded = true;
  ok.rows.append(testutil::makeRow(0, "[7:0] wide[1023:1016]"));
  EXPECT_TRUE(testutil::validate(ok).ok());

  apb::MapDocument over;
  over.loaded = true;
  over.rows.append(testutil::makeRow(0, "[7:0] wide[1024:1017]"));
  EXPECT_TRUE(
      testutil::hasErrorContaining(testutil::validate(over), "범위 초과"));
}

TEST(ValidatorExtra, CoverageErrorsSortedBySignalName) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] zz", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] aa", "0", "O"));
  doc.conns.append(testutil::makeConn("zz", "3:0", "input", 2));
  doc.conns.append(testutil::makeConn("aa", "7:4", "input", 3));
  const apb::ValidationResult r = testutil::validate(doc);
  QStringList covered;
  for (const apb::ValidationError& err : r.errors) {
    if (err.cause.contains(QStringLiteral("연결되지 않은 비트"))) {
      covered << err.cause;
    }
  }
  ASSERT_EQ(covered.size(), 2);
  EXPECT_TRUE(covered.at(0).contains(QStringLiteral("'aa'")));
  EXPECT_TRUE(covered.at(1).contains(QStringLiteral("'zz'")));
}

TEST(ValidatorExtra, ConnectionRangeCap) {
  apb::SignalConn conn = testutil::makeConn("st", "999999:999992", "input");
  apb::ConnectionParser::parse(conn);
  EXPECT_FALSE(conn.rangeError.isEmpty());
  EXPECT_TRUE(conn.rangeError.contains("허용 상한"));
  apb::SignalConn maxOk = testutil::makeConn("st", "1023:1016", "input");
  apb::ConnectionParser::parse(maxOk);
  EXPECT_TRUE(maxOk.rangeError.isEmpty());
}
