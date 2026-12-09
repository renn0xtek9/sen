#!/bin/bash
# conan install --build=missing
cmake --preset conan-gcc-release -DSEN_BUILD_EXAMPLES=ON -DSEN_BUILD_TESTS=ON
cmake --build build/gcc/Release/ --target lib_b_test --parallel 4
./build/gcc/Release/examples/packages/unit_test_with_mocks/libB/tests/bin/lib_b_test
