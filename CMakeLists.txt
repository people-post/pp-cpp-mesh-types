cmake_minimum_required(VERSION 3.24)
project(pp-cpp-mesh-types VERSION 2.6.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Tests are this repository's own CI's: on when it is the top-level project, off inside another project's build
# (pp-specs cpp-source-layout CS014).
option(PP_MESH_TYPES_BUILD_TESTS "Build pp-cpp-mesh-types tests" ${PROJECT_IS_TOP_LEVEL})
# Compiler warnings fail the build at the top level (CI), and inside another project only when its root asks for it
# with the shared PP_WARNINGS_AS_ERRORS (pp-specs cpp-source-layout CS014, CS018).
if(DEFINED PP_WARNINGS_AS_ERRORS)
  set(_pp_mesh_types_werror_default ${PP_WARNINGS_AS_ERRORS})
else()
  set(_pp_mesh_types_werror_default ${PROJECT_IS_TOP_LEVEL})
endif()
option(PP_MESH_TYPES_WARNINGS_AS_ERRORS "Treat compiler warnings as errors for pp-cpp-mesh-types targets" ${_pp_mesh_types_werror_default})

# A library above this one that still builds its own copy of these types (from before they moved here) defines this
# target too: the two copies cannot share one build.
if(TARGET pp_mesh_types)
  message(FATAL_ERROR "pp_mesh_types is already defined (a library that still builds its own copy of these types): "
                      "take the types from one of them")
endif()

# pp-cpp-common at the pin in cmake/PpPins.cmake (read by path: a consumer's own PpPins on the module path is not this
# one), or a local checkout (PP_CPP_COMMON_SOURCE_DIR, PP_SIBLINGS_DIR). A build that already has pp_common keeps its
# own (it must be v1.8.0 or newer: PublicAddress), and a build that pinned it first keeps its tag (CS016).
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpPins.cmake")
if(NOT TARGET pp_common)
  pp_pin_make_available(pp-cpp-common)
endif()
if(NOT TARGET pp_common)
  message(FATAL_ERROR "pp-cpp-mesh-types requires target pp_common from pp-cpp-common")
endif()

function(pp_mesh_types_apply_warnings target)
  if(MSVC)
    target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(${target} PRIVATE /W4 /wd4100 /wd4458)
    if(PP_MESH_TYPES_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|AppleClang")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wno-missing-field-initializers -Wno-unused-parameter)
    if(PP_MESH_TYPES_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

add_library(pp_mesh_types STATIC
  src/AddressDisclosure.cpp
  src/MeshHopDial.cpp
  src/RelayNames.cpp
  src/ServiceLoad.cpp)
add_library(pp::mesh_types ALIAS pp_mesh_types)
target_include_directories(pp_mesh_types PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(pp_mesh_types PUBLIC pp_common)
if(MSVC)
  target_compile_definitions(pp_mesh_types PUBLIC NOMINMAX)
endif()
pp_mesh_types_apply_warnings(pp_mesh_types)

include(GNUInstallDirs)
install(TARGETS pp_mesh_types
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(PP_MESH_TYPES_BUILD_TESTS)
  enable_testing()
  # googletest: a build that already has one (a consumer's own) keeps it (CS015); otherwise pp's version, under this
  # directory's binary folder. Its options are plain variables, which its option() and set(CACHE) honour.
  if(NOT TARGET GTest::gtest)
    include(FetchContent)
    set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
    set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)
    set(gtest_force_shared_crt ON)
    set(INSTALL_GTEST OFF)
    FetchContent_Declare(
      googletest
      GIT_REPOSITORY https://github.com/google/googletest.git
      GIT_TAG v1.14.0
      SOURCE_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/googletest-src
      BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/googletest-build
      SUBBUILD_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/googletest-subbuild
    )
    FetchContent_MakeAvailable(googletest)
  endif()
  add_executable(pp_mesh_types_test
    tests/address_disclosure_test.cpp
    tests/dial_worthy_multiaddrs_test.cpp
    tests/media_channel_test.cpp
    tests/mesh_hop_dial_test.cpp
    tests/mesh_limits_test.cpp
    tests/public_address_test.cpp
    tests/relay_names_test.cpp
    tests/service_load_test.cpp)
  target_link_libraries(pp_mesh_types_test PRIVATE GTest::gtest GTest::gtest_main pp_mesh_types)
  pp_mesh_types_apply_warnings(pp_mesh_types_test)
  include(GoogleTest)
  # PRE_TEST: the test list is read when ctest runs, not after each build. CMake 4.4's POST_BUILD discovery drops
  # TEST_TARGET, so every test binary in a folder writes one file and parallel builds race on it.
  gtest_discover_tests(pp_mesh_types_test DISCOVERY_TIMEOUT 60 DISCOVERY_MODE PRE_TEST)
  add_subdirectory(tests/fuzz)
endif()
