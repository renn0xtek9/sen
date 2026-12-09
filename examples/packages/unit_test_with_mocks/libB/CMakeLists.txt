# === CMakeLists.txt ===================================================================================================
#                                               Sen Infrastructure
#                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
#                                    See the LICENSE.txt file for more information.
#                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
# ======================================================================================================================
add_sen_package(
  TARGET lib_b
  TEST_TARGET lib_b_test_lib
  EXPORT_NAME libB
  MAINTAINER "Sen Integration Test"
  VERSION "0.0.1"
  DESCRIPTION "Dummy library produced by organization B"
  DEPS lib_a_gen
  SOURCES src/lib_b.cpp
  STL_FILES stl/lib_b.stl
  SCHEMA_PATH ${CMAKE_CURRENT_BINARY_DIR}
  PUBLIC_SYMBOLS
)

target_include_directories(lib_b PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>)
target_include_directories(lib_b_test_lib PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>)

add_subdirectory(tests)
