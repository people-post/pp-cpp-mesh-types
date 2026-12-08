# Agent guide

`pp-cpp-mesh-types` holds the words people-post's libraries use about peers and the mesh: plain data types, the
directory client interface and a few pure functions, with no sockets and no Amp. pp-cpp-mesh builds its engines on
them; pp-cpp-core, pp-cpp-comms and the apps use them without running a mesh. Why it is a repo of its own:
pp-dude `projects/capability-repos` CR031 and `NETWORK_LAYERS.md`.

- **Depends on pp-cpp-common only.** Never add pp-cpp-crypto, pp-cpp-amp, pp-cpp-mesh, a socket, a thread or I/O
  here: a type that needs one belongs in pp-cpp-mesh. A new dependency is a design change (CR031), not a fix.
- **Paths and names are the contract:** headers under `include/mesh/types/`, included as `"mesh/types/…"`, in
  `namespace pp::mesh`. Every consumer's call sites rely on them; renaming or moving one is a major version.
- **Public surface:** everything under `include/`. A change that breaks a consumer's build (a removed or renamed
  type, field or function, a changed signature or meaning) is a major; additions are minors ([docs/RELEASE.md](docs/RELEASE.md)).
  Fields of a record that goes over the wire or to disk follow the consumer's contract (pp-dude `docs/contracts/`).
- **`PublicAddress.h` only forwards** to pp-cpp-common's `common/net/PublicAddress.h`; change the rules there, not here.
  It leaves at the next major.
- Sources in `src/`, tests in `tests/` (one `*_test.cpp` per header that has behaviour, registered in
  `CMakeLists.txt`). Build and test: `cmake -S . -B build -DPP_MESH_TYPES_BUILD_TESTS=ON`, `cmake --build build`,
  `ctest --test-dir build --output-on-failure`; `-DPP_CPP_COMMON_SOURCE_DIR=<checkout>` for a local pp-cpp-common.
- Warnings are errors (`PP_MESH_TYPES_WARNINGS_AS_ERRORS`, on by default), as in pp-cpp-mesh.
- Format with `./scripts/check_format.sh --fix` (clang-format 23.1.5 exactly); CI checks every first-party file.
- Consumers may build against this checkout (`-DPP_CPP_MESH_TYPES_SOURCE_DIR=…` or `-DPP_SIBLINGS_DIR=..` where they
  support it); a change they need ships as a tag here first, then their pins move (docs/RELEASE.md § Pins).
