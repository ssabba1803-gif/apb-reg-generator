cmake_minimum_required(VERSION 3.24)
project(apb_reg_generator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# 경량 Release 빌드: 불필요한 함수/섹션 제거와 링크 최적화로 크기를 줄인다.
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  if(MSVC)
    add_compile_options(/O2 /Gy /Gw)
    add_link_options(/OPT:REF /OPT:ICF)
  else()
    add_compile_options(-ffunction-sections -fdata-sections)
    add_link_options(-Wl,--gc-sections)
  endif()
endif()

set(APB_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    CACHE PATH "Vendored offline dependency sources")
option(APB_BUILD_TESTS "Build GoogleTest suites" OFF)
option(APB_BUILD_GUI "Build Qt Quick GUI" ON)

# Qt Core/Quick만 사용한다. 네트워크/원격 전송 계층은 링크하지 않는다.
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)
if(APB_BUILD_GUI)
  find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
  find_package(Qt6 6.5 QUIET COMPONENTS QuickControls2 QuickDialogs2)
endif()

if(MSVC)
  add_compile_options(/utf-8 /W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_subdirectory(app/core)
if(APB_BUILD_GUI)
  add_subdirectory(app/gui)
endif()
if(APB_BUILD_TESTS)
  enable_testing()
  add_subdirectory(app/tests)
endif()
