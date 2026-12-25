set(APB_CORE_SOURCES
  "types/AddressConstants.h"
  "types/FieldDef.h"
  "types/AddressRow.h"
  "types/SignalConn.h"
  "types/ValidationError.h"
  "types/ValidationError.cpp"
  "types/RtlDesign.h"
  "types/MapDocument.h"
  "types/MapDocument.cpp"
  "types/ValidationResult.h"
  "parser/RangeUtil.h"
  "parser/RangeUtil.cpp"
  "parser/RangeParse.cpp"
  "parser/BitSignalParser.h"
  "parser/BitSignalParser.cpp"
  "parser/ConnectionParser.h"
  "parser/ConnectionParser.cpp"
  "parser/XlsxCellText.h"
  "parser/XlsxCellText.cpp"
  "parser/AddressSheetReader.h"
  "parser/AddressSheetReader.cpp"
  "parser/ConnectionSheetReader.h"
  "parser/ConnectionSheetReader.cpp"
  "parser/AddressMapReader.h"
  "parser/AddressMapReader.cpp"
  "validator/IdentifierRules.h"
  "validator/IdentifierRules.cpp"
  "validator/VerilogKeywords.cpp"
  "validator/MapValidator.h"
  "validator/MapValidator.cpp"
  "validator/MapRowValidator.cpp"
  "validator/MapFieldValidator.cpp"
  "validator/CompletenessValidator.h"
  "validator/CompletenessValidator.cpp"
  "validator/SignalMerger.h"
  "validator/SignalMerger.cpp"
  "validator/SignalReadOnlyCheck.cpp"
  "validator/ConnectionValidator.h"
  "validator/ConnectionValidator.cpp"
  "validator/ConnectionRowCheck.cpp"
  "validator/ConnectionInputCheck.cpp"
  "validator/ConnectionCoverageCheck.cpp"
  "validator/ConnectionRegNameCheck.cpp"
  "validator/RtlDesignBuilder.h"
  "validator/RtlDesignBuilder.cpp"
  "validator/ValidationRunner.h"
  "validator/ValidationRunner.cpp"
  "generator/SafeFileReplace.h"
  "generator/SafeFileReplace.cpp"
  "generator/TemplateFormats.h"
  "generator/TemplateFormats.cpp"
  "generator/TemplateAddressSheet.cpp"
  "generator/TemplateConnectionSheet.cpp"
  "generator/TemplateWriter.h"
  "generator/TemplateWriter.cpp"
  "generator/VerilogInternal.h"
  "generator/VerilogParts.h"
  "generator/VerilogPorts.cpp"
  "generator/VerilogWrite.cpp"
  "generator/VerilogRead.cpp"
  "generator/VerilogRegWires.cpp"
  "generator/VerilogOutputs.cpp"
  "generator/VerilogGenerator.h"
  "generator/VerilogGenerator.cpp"
)

add_library(apb_core STATIC ${APB_CORE_SOURCES})
target_include_directories(apb_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(apb_core PUBLIC Qt6::Core)

# --- 오프라인 반입 의존성 연결 (없으면 해당 어댑터만 스텁으로 빌드) ---
if(EXISTS "${APB_DEPS_DIR}/libxlsxwriter/CMakeLists.txt")
  add_subdirectory("${APB_DEPS_DIR}/libxlsxwriter"
                   "${CMAKE_BINARY_DIR}/deps/libxlsxwriter" EXCLUDE_FROM_ALL)
  target_compile_definitions(apb_core PRIVATE APB_HAS_XLSXWRITER)
  target_link_libraries(apb_core PRIVATE xlsxwriter)
else()
  message(STATUS "libxlsxwriter 미반입: 템플릿 쓰기 스텁으로 빌드")
endif()

if(EXISTS "${APB_DEPS_DIR}/OpenXLSX/CMakeLists.txt")
  add_subdirectory("${APB_DEPS_DIR}/OpenXLSX"
                   "${CMAKE_BINARY_DIR}/deps/OpenXLSX" EXCLUDE_FROM_ALL)
  # OpenXLSX v0.3.2 헤더가 <cstdint>를 직접 포함하지 않아 GCC 13/Clang에서
  # 빌드가 실패한다. 라이브러리 타깃에만 강제 포함해 우회한다.
  if(TARGET OpenXLSX AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(OpenXLSX PRIVATE -include cstdint)
  endif()
  target_compile_definitions(apb_core PRIVATE APB_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(apb_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(apb_core PRIVATE OpenXLSX)
  endif()
else()
  message(STATUS "OpenXLSX 미반입: Excel 읽기 스텁으로 빌드")
endif()
