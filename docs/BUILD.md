# Building pp-cpp-mesh-types

## On its own

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

As the top-level project it builds its tests (`PP_MESH_TYPES_BUILD_TESTS`, on by default there), which fetch
googletest. pp-cpp-common comes in at the pin in [`cmake/PpPins.cmake`](../cmake/PpPins.cmake);
`-DPP_CPP_COMMON_SOURCE_DIR=<checkout>` builds against a local one instead, and `-DPP_SIBLINGS_DIR=..` against
checkouts beside this one.

## Inside another project

Add the repository's root, at a release tag (pp-specs
[cpp-source-layout § 8](https://github.com/people-post/pp-specs/blob/main/programs/cpp-source-layout/README.md)):

```cmake
include(FetchContent)
FetchContent_Declare(pp_cpp_mesh_types
  GIT_REPOSITORY https://github.com/people-post/pp-cpp-mesh-types.git
  GIT_TAG v2.2.0)
FetchContent_MakeAvailable(pp_cpp_mesh_types)   # or add_subdirectory(<checkout>), or pp_pin + pp_pin_make_available
target_link_libraries(your_target PRIVATE pp::mesh_types)
```

What it needs and what it reads:

- **CMake** 3.24 or newer.
- **Languages:** C++ (`project()` must enable `CXX`). **C++20**, which it requires of its own target only.
- **pp-cpp-common** v1.8.0 or newer. A build that already has `pp_common` keeps its own; a build that pinned
  pp-cpp-common first (`pp_pin`) keeps its tag; otherwise this repository's pin is fetched.
- **Windows:** `pp::mesh_types` carries `NOMINMAX`. It does not choose the MSVC runtime library: the consumer's setting
  applies to it.
- **Options:** `PP_MESH_TYPES_BUILD_TESTS` (default: on only as the top-level project; with it on, a googletest the
  build already has, `GTest::gtest`, is used as it is, otherwise googletest 1.14.0 comes in under this repository's
  binary folder), `PP_MESH_TYPES_WARNINGS_AS_ERRORS` (its own targets only; default: the shared `PP_WARNINGS_AS_ERRORS` when the build
  sets it, otherwise on only as the top-level project), and pp-cpp-common's pin variables
  (`PP_CPP_COMMON_GIT_TAG`, `PP_CPP_COMMON_SOURCE_DIR`).
- It sets no cache value of anyone else's and no directory-wide definitions.

CI's `consumer` job configures and builds [`cmake/consumers/basic`](../cmake/consumers/basic/CMakeLists.txt), a project
that defines its own googletest first and then adds this repository this way, and configures it again with the tests
on.

## Pins

[`cmake/PpFetchPin.cmake`](../cmake/PpFetchPin.cmake) is a byte-for-byte copy of pp-cpp-common's, the canonical one, at
the pinned tag; `scripts/check_common_cmake_copies.sh` checks it (CI's format job). A change to it goes to pp-cpp-common
first.
