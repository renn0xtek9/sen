# Unit test with mocks

This folder provides an example of how to use GoogleMock with Sen Objects.

## Context

Organization A produces a library `libA`

- it has an interface file `stl/lib_a.stl`
  - this interface defines `ObjectA1` and `ObjectA2`
- the library implements `ObjectA1` and `ObjectA2` in `libA/src/lib_a.cpp`

Organization B produces a library `libB`

- it has an interface file `stl/lib_b.stl`
  - this interface defines `ObjectB1`
- the library implements `ObjectB1` in `libB/src/lib_b.src`

Important points:

- the `ObjectB1` interacts **at runtime** with `ObjectA1` and `ObjectA2.
- the `ObjectB1` **does not depends** on the binary of `libA`
  - it only depends on the inteface file `stl/lib_a.stl`
  - the binary of `libA` is never transmitted to Organization B
- because `libA` is in development, `stl/lib_a.stl` is subject to frequent changes and  extensions

## Use case

The developer wants to implement `ObjectB1`
The developer wants to write unit test that simulate interaction with `ObjectA1` and `ObjectA2`
The developer wants to write as little boiler plate code like dummies and fake implementation
The developer wants to use a well known code suite like GoogleTest.
The developer wants the code to be robust to changes in the `stl/lib_a.stl` especially when it is purely extended.

### Solution

The developer implements a classical sen package in `libB` (See [CMakeLists.txt](./libB/CMakeLists.txt#L7))
The developer implements a unit test for this sen package in `libB/tests`
(see [lib_b_test.cpp](./libB/tests/lib_b_test.cpp))

- this test declares a `lib_b_test` sen package (see [CMakeLists.txt](./libB/tests/CMakeLists.txt#L7))
  - it has its own stl file [lib_b_test.stl](./libB/tests/stl/lib_b_test.stl).
  - it make uses of the `mocks` keyword to declare `ObjectA1Mock` and `ObjectA2Mock`
  as mock of `libA.ObjectA1`, respectively `libA.ObjectA2`
