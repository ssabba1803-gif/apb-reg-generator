#include <gtest/gtest.h>
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace {

QString generateBase() {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok());
  return apb::VerilogGenerator::generate(result.design,
                                         QStringLiteral("apb_reg_map"));
}

}  // namespace

TEST(Generator, PortsAndHeader) {
  const QString code = generateBase();
  EXPECT_TRUE(code.contains("module apb_reg_map ("));
  EXPECT_TRUE(code.contains("input  wire        PSEL,"));
  EXPECT_TRUE(code.contains("input  wire [8:0]  PADDR,"));
  EXPECT_TRUE(code.contains("input  wire [31:0] PWDATA,"));
  EXPECT_TRUE(code.contains("input  wire [3:0]  PSTRB,"));
  EXPECT_TRUE(code.contains("output wire [31:0] PRDATA,"));
  EXPECT_TRUE(code.contains("input  wire [15:8] cfgA\n"));
  EXPECT_FALSE(code.contains("output wire [7:0]  regA"));
  EXPECT_FALSE(code.contains("output wire [6:0]  regE"));
  EXPECT_FALSE(code.contains("output wire        regF"));
  EXPECT_TRUE(code.contains("endmodule"));
  EXPECT_FALSE(code.contains("always_ff"));
}

TEST(Generator, WriteUsesPstrbAndSkipsReadOnly) {
  const QString code = generateBase();
  EXPECT_TRUE(code.contains("if (PSTRB[0]) r_000 <= PWDATA[7:0];"));
  EXPECT_TRUE(code.contains("if (PSTRB[1]) r_001 <= PWDATA[15:8];"));
  EXPECT_FALSE(code.contains("if (PSTRB[2])"));
  EXPECT_TRUE(code.contains("r_000 <= 8'h00;"));
  EXPECT_FALSE(code.contains("reg [7:0] r_002"));
}

TEST(Generator, ReadMuxAndRegWires) {
  const QString code = generateBase();
  EXPECT_TRUE(code.contains("assign PREADY = 1'b1;"));
  EXPECT_TRUE(code.contains("assign PSLVERR = 1'b0;"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = r_000;"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_002 = {cfgA[15]"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {8'h00, rd_002, rd_001, rd_000};"));
  EXPECT_TRUE(code.contains("wire [7:0]   REG_regA;  // internal (no port)"));
  EXPECT_TRUE(code.contains("assign REG_regA[7:0] = r_000;"));
  EXPECT_TRUE(code.contains("assign REG_regE[5:0] = r_001[5:0];"));
  EXPECT_TRUE(code.contains("assign REG_regE[6] = r_001[7];"));
  EXPECT_TRUE(code.contains("assign REG_regF = r_001[6];"));
  EXPECT_FALSE(code.contains("assign regA = REG_regA;"));
  EXPECT_FALSE(code.contains("assign cfgA"));
}

TEST(Generator, ReadOnlyOutputKeepsConstant) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] regA"));
  doc.rows.append(testutil::makeRow(2, "[7:0] cfgA[15:8]", "18", "O"));
  const apb::ValidationResult result = testutil::validate(doc, "my_regs");
  ASSERT_TRUE(result.ok());
  const QString code =
      apb::VerilogGenerator::generate(result.design, "my_regs");
  EXPECT_TRUE(code.contains("module my_regs ("));
  EXPECT_TRUE(code.contains("r_002 <= 8'h12;"));
  EXPECT_FALSE(code.contains("if (PSTRB[2])"));
  EXPECT_TRUE(code.contains("assign REG_cfgA[15:8] = r_002;"));
  EXPECT_TRUE(code.contains("9'h000: rdata_mux = {8'h00, rd_002,"));
}

TEST(Generator, AllReadOnlyHasNoWriteBranch) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA", "0", "O"));
  const apb::ValidationResult result = testutil::validate(doc);
  ASSERT_TRUE(result.ok());
  const QString code =
      apb::VerilogGenerator::generate(result.design, "apb_reg_map");
  EXPECT_FALSE(code.contains("else if (PSEL && PENABLE && PWRITE)"));
  EXPECT_TRUE(code.contains("assign REG_cfgA[7:0] = r_000;"));
  EXPECT_FALSE(code.contains("output wire [7:0]  cfgA"));
}
