# === CMakeLists.txt ===================================================================================================
#                                               Sen Infrastructure
#                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
#                                    See the LICENSE.txt file for more information.
#                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
# ======================================================================================================================
find_package(GTest QUIET)

add_sen_package(
  TARGET lib_b_test_mocks
  MAINTAINER "Sen Integration Test"
  VERSION "0.0.1"
  DESCRIPTION "Stub implementations for the libA interface"
  DEPS lib_a_gen
  STL_FILES stl/lib_b_test.stl
  SCHEMA_PATH ${CMAKE_CURRENT_BINARY_DIR}
  PUBLIC_SYMBOLS
)

target_link_libraries(lib_b_test_mocks PUBLIC GTest::gmock)

if(TARGET lib_b_test_mocks_gen)
  target_link_libraries(lib_b_test_mocks_gen PUBLIC GTest::gmock)
endif()

add_executable(lib_b_test lib_b_test.cpp)

target_link_libraries(
  lib_b_test
  PRIVATE GTest::gtest
          GTest::gmock
          GTest::gtest_main
          sen::core
          sen::kernel
          lib_b_test_lib
          lib_b_test_mocks
)

set_target_properties(lib_b_test PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
