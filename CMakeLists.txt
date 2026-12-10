cmake_minimum_required(VERSION 3.24)
project(pp-cpp-mesh-types VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PP_MESH_TYPES_BUILD_TESTS "Build pp-cpp-mesh-types tests" OFF)
option(PP_MESH_TYPES_WARNINGS_AS_ERRORS "Treat compiler warnings as errors for pp-cpp-mesh-types targets" ON)

# Until pp-cpp-mesh links this repo instead of building its own (pp-dude capability-repos CR031, step 4), a build that
# has pp-cpp-mesh v11.0.0 or older defines this target too: the two copies cannot share one build.
if(TARGET pp_mesh_types)
  message(FATAL_ERROR "pp_mesh_types is already defined (a pp-cpp-mesh that still builds its own types, v11.0.0 or "
                      "older): take the types from one of them")
endif()

# pp-cpp-common: its release tag through FetchContent, or a local checkout through PP_CPP_COMMON_SOURCE_DIR; a consumer
# that already has pp_common keeps its own (it must be v1.8.0 or newer: PublicAddress).
include(FetchContent)
set(PP_CPP_COMMON_SOURCE_DIR "" CACHE PATH "Optional local checkout of pp-cpp-common (overrides FetchContent)")
set(PP_CPP_COMMON_GIT_TAG "v1.8.0" CACHE STRING "Release tag on pp-cpp-common")
if(NOT TARGET pp_common)
  set(PP_COMMON_BUILD_TESTS OFF CACHE BOOL "Build pp-cpp-common tests")
  if(PP_CPP_COMMON_SOURCE_DIR)
    add_subdirectory("${PP_CPP_COMMON_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/_deps/pp_cpp_common-build" EXCLUDE_FROM_ALL)
  else()
    FetchContent_Declare(pp_cpp_common GIT_REPOSITORY https://github.com/people-post/pp-cpp-common.git
                                       GIT_TAG ${PP_CPP_COMMON_GIT_TAG})
    FetchContent_MakeAvailable(pp_cpp_common)
  endif()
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
  if(NOT TARGET GTest::gtest)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.14.0)
    FetchContent_MakeAvailable(googletest)
  endif()
  add_executable(pp_mesh_types_test
    tests/address_disclosure_test.cpp
    tests/media_channel_test.cpp
    tests/mesh_hop_dial_test.cpp
    tests/mesh_limits_test.cpp
    tests/public_address_test.cpp
    tests/service_load_test.cpp)
  target_link_libraries(pp_mesh_types_test PRIVATE GTest::gtest GTest::gtest_main pp_mesh_types)
  pp_mesh_types_apply_warnings(pp_mesh_types_test)
  include(GoogleTest)
  gtest_discover_tests(pp_mesh_types_test DISCOVERY_TIMEOUT 60)
endif()
