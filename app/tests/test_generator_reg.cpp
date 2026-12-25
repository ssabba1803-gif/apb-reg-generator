#include <gtest/gtest.h>
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace {

QString generate(apb::MapDocument& doc) {
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
  return apb::VerilogGenerator::generate(result.design, "apb_reg_map");
}

}  // namespace

TEST(GeneratorReg, ExplicitOutputPortUsesRegWire) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] regA"));
  doc.conns.append(testutil::makeConn("regA", "7:0", "output"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("output wire [7:0]  regA"));
  EXPECT_TRUE(code.contains("wire [7:0]   REG_regA;"));
  EXPECT_TRUE(code.contains("assign REG_regA[7:0] = r_000;"));
  EXPECT_TRUE(code.contains("assign regA = REG_regA;"));
  EXPECT_FALSE(code.contains("// internal (no port)"));
}

TEST(GeneratorReg, UnlistedSignalIsInternalOnly) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] hidden"));
  doc.rows.append(testutil::makeRow(1, "[7:0] shown"));
  doc.conns.append(testutil::makeConn("shown", "7:0", "output"));
  const QString code = generate(doc);
  EXPECT_FALSE(code.contains("output wire [7:0]  hidden"));
  EXPECT_TRUE(code.contains("wire [7:0]   REG_hidden;  // internal (no port)"));
  EXPECT_TRUE(code.contains("assign REG_hidden[7:0] = r_000;"));
  EXPECT_TRUE(code.contains("output wire [7:0]  shown"));
  EXPECT_TRUE(code.contains("assign shown = REG_shown;"));
}

TEST(GeneratorReg, RegPrefixedSignalNotDoubled) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] REG_ctrl"));
  doc.rows.append(testutil::makeRow(1, "[7:0] REG_stat"));
  doc.conns.append(testutil::makeConn("REG_ctrl", "7:0", "output"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("output wire [7:0]  REG_ctrl"));
  EXPECT_TRUE(code.contains("assign REG_ctrl[7:0] = r_000;"));
  EXPECT_FALSE(code.contains("REG_REG_"));
  EXPECT_FALSE(code.contains("assign REG_ctrl = REG_ctrl;"));
  EXPECT_FALSE(code.contains("output wire [7:0]  REG_stat"));
  EXPECT_TRUE(code.contains("wire [7:0]   REG_stat;  // internal (no port)"));
  EXPECT_TRUE(code.contains("assign REG_stat[7:0] = r_001;"));
}

TEST(GeneratorReg, InputSignalHasNoRegWire) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA", "0", "O"));
  doc.conns.append(testutil::makeConn("cfgA", "7:0", "input"));
  const QString code = generate(doc);
  EXPECT_TRUE(code.contains("input  wire [7:0]  cfgA"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = {cfgA[7]"));
  EXPECT_FALSE(code.contains("REG_cfgA"));
  EXPECT_FALSE(code.contains("r_000"));
}
