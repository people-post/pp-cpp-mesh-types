# Fuzz targets of mesh-types' decoders of outside bytes (pp-specs cpp-source-layout CS027), built by pp-cpp-common's
# pp_fuzz_target() (its docs/FUZZ.md): with -DPP_FUZZ=ON (clang) libFuzzer runs each from a fixed seed on every pull
# request; in every other build each replays its seeds as a test. README.md lists the decoders and their targets.

if(NOT COMMAND pp_fuzz_target)
  message(FATAL_ERROR "pp-cpp-mesh-types' fuzz targets need pp_fuzz_target() from pp-cpp-common >= v1.14.0")
endif()

foreach(_target IN ITEMS service_loads relay_names hop_dial dial_worthy)
  pp_fuzz_target(pp_mesh_types_fuzz_${_target}
    SOURCES ${_target}_fuzz.cpp
    LINK pp_mesh_types
    SEEDS ${_target})
  target_include_directories(pp_mesh_types_fuzz_${_target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
endforeach()
