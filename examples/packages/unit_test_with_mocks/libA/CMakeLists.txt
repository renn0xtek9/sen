# === CMakeLists.txt ===================================================================================================
#                                               Sen Infrastructure
#                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
#                                    See the LICENSE.txt file for more information.
#                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
# ======================================================================================================================
add_sen_package(
  TARGET lib_a
  MAINTAINER "Sen Integration Test"
  VERSION "0.0.1"
  DESCRIPTION "A dummy third-party library produced by organization A"
  SOURCES src/lib_a.cpp
  STL_FILES stl/lib_a.stl
  SCHEMA_PATH ${CMAKE_CURRENT_BINARY_DIR}
  PUBLIC_SYMBOLS
)

target_include_directories(lib_a PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>)
