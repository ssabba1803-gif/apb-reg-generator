#include <gtest/gtest.h>
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace {

QString generate(apb::MapDocument& doc,
                 const QString& module = QStringLiteral("apb_reg_map")) {
  const apb::ValidationResult result = testutil::validate(doc, module);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
  return apb::VerilogGenerator::generate(result.design, module);
}

}  // namespace

TEST(GeneratorOrder, ReversedRunUsesBitConcat) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(
      0, "[4] rev[3], [5] rev[2], [6] rev[1], [7] rev[0], [3:0] lo"));
  doc.conns.append(testutil::makeConn("rev", "3:0", "output"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains(
      "assign REG_rev[3:0] = {r_000[4], r_000[5], r_000[6], r_000[7]};"));
  EXPECT_FALSE(code.contains("assign REG_rev[3:0] = r_000[7:4];"));
  EXPECT_TRUE(code.contains("assign REG_lo[3:0] = r_000[3:0];"));
  EXPECT_TRUE(code.contains("assign rev = REG_rev;"));
}

TEST(GeneratorOrder, ReversedPairUsesBitConcat) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[0] x[1], [1] x[0], [7:2] rest"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("assign REG_x[1:0] = {r_000[0], r_000[1]};"));
  EXPECT_TRUE(code.contains("assign REG_rest[5:0] = r_000[7:2];"));
}

TEST(GeneratorOrder, ForwardRunKeepsPartSelect) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[3:0] fwd[7:4], [7:4] lo[3:0]"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("assign REG_fwd[7:4] = r_000[3:0];"));
  EXPECT_TRUE(code.contains("assign REG_lo[3:0] = r_000[7:4];"));
}

TEST(GeneratorOrder, SplitInputUsesLaneOrder) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA[15:8]", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] cfgA[7:0]", "0", "O"));
  doc.conns.append(testutil::makeConn("cfgA", "15:0", "input"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("input  wire [15:0] cfgA"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = {cfgA[15], cfgA[14]"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_001 = {cfgA[7], cfgA[6]"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {8'h00, 8'h00, rd_001, rd_000};"));
  EXPECT_FALSE(code.contains("r_000"));
  EXPECT_FALSE(code.contains("r_001"));
}

TEST(ModuleName, TrimmedAndStoredInDesign) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, " apb_x ");
  ASSERT_TRUE(result.ok());
  EXPECT_EQ(result.design.moduleName, QStringLiteral("apb_x"));
}

TEST(ModuleName, RejectsReservedPortAndInternalNames) {
  for (const QString& bad : {QStringLiteral("PSEL"), QStringLiteral("r_000"),
                             QStringLiteral("rd_012"),
                             QStringLiteral("rdata_mux")}) {
    apb::MapDocument doc = testutil::baseDoc();
    const apb::ValidationResult r = testutil::validate(doc, bad);
    EXPECT_FALSE(r.ok()) << bad.toStdString();
  }
}
