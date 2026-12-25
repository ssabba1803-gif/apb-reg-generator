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

TEST(GeneratorExtra, WriteCaseHasDefault) {
  apb::MapDocument doc = testutil::baseDoc();
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("        default: begin end\n      endcase"));
}

TEST(GeneratorExtra, MergesConsecutiveAssigns) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] big[15:8]"));
  doc.rows.append(testutil::makeRow(1, "[7:0] big[7:0]"));
  doc.rows.append(testutil::makeRow(
      2, "[5:2] nib[7:4], [1:0] low[1:0], [7:6] hi[1:0]"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("  assign REG_big[15:8] = r_000;\n"));
  EXPECT_TRUE(code.contains("  assign REG_big[7:0] = r_001;\n"));
  EXPECT_TRUE(code.contains("  assign REG_nib[7:4] = r_002[5:2];\n"));
  EXPECT_TRUE(code.contains("  assign REG_low[1:0] = r_002[1:0];\n"));
  EXPECT_TRUE(code.contains("  assign REG_hi[1:0] = r_002[7:6];\n"));
  EXPECT_FALSE(code.contains("output wire [15:0] big"));
}

TEST(GeneratorExtra, ByteLaneOrderLittleEndian) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] b0"));
  doc.rows.append(testutil::makeRow(1, "[7:0] b1"));
  doc.rows.append(testutil::makeRow(2, "[7:0] b2"));
  doc.rows.append(testutil::makeRow(3, "[7:0] b3"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("if (PSTRB[0]) r_000 <= PWDATA[7:0];"));
  EXPECT_TRUE(code.contains("if (PSTRB[1]) r_001 <= PWDATA[15:8];"));
  EXPECT_TRUE(code.contains("if (PSTRB[2]) r_002 <= PWDATA[23:16];"));
  EXPECT_TRUE(code.contains("if (PSTRB[3]) r_003 <= PWDATA[31:24];"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {rd_003, rd_002, rd_001, rd_000};"));
}

TEST(GeneratorExtra, BigEndianCfgAExample) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA[15:8]"));
  doc.rows.append(testutil::makeRow(1, "[7:0] cfgA[7:0]"));
  doc.conns.append(testutil::makeConn("cfgA", "15:0", "output"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("if (PSTRB[0]) r_000 <= PWDATA[7:0];"));
  EXPECT_TRUE(code.contains("if (PSTRB[1]) r_001 <= PWDATA[15:8];"));
  EXPECT_TRUE(code.contains("assign REG_cfgA[15:8] = r_000;"));
  EXPECT_TRUE(code.contains("assign REG_cfgA[7:0] = r_001;"));
  EXPECT_TRUE(code.contains("assign cfgA = REG_cfgA;"));
  EXPECT_TRUE(code.contains("output wire [15:0] cfgA"));
}
