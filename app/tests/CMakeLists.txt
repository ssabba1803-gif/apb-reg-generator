set(APB_TEST_SOURCES
  "test_parser.cpp"
  "test_validator.cpp"
  "test_generator.cpp"
  "test_generator_extra.cpp"
  "test_generator_reg.cpp"
  "test_validation_extra.cpp"
  "test_reg_rules.cpp"
  "test_review_rtl.cpp"
  "test_review_files.cpp"
  "test_util.h"
)

find_package(GTest QUIET)
if(NOT GTest_FOUND AND EXISTS "${APB_DEPS_DIR}/googletest/CMakeLists.txt")
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  add_subdirectory("${APB_DEPS_DIR}/googletest"
                   "${CMAKE_BINARY_DIR}/deps/googletest" EXCLUDE_FROM_ALL)
  set(APB_GTEST_TARGETS gtest gtest_main)
elseif(GTest_FOUND)
  set(APB_GTEST_TARGETS GTest::gtest GTest::gtest_main)
else()
  message(WARNING "GoogleTest 없음: app/tests 빌드를 생략합니다")
  return()
endif()

add_executable(apb_tests ${APB_TEST_SOURCES})
target_link_libraries(apb_tests PRIVATE apb_core ${APB_GTEST_TARGETS})
add_test(NAME apb_tests COMMAND apb_tests)
