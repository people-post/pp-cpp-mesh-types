# Agent guide for pp-cpp-mesh-types

Read the [common agent guide](https://github.com/people-post/pp-specs/blob/main/agents/COMMON.md) first. This file adds
what is specific to this repository.

## What this repository is

The words people-post's libraries use about peers and the mesh: plain data types, the directory client interface and a
few pure functions (headers under `include/mesh/types/`, `namespace pp::mesh`). It has no sockets, no Amp and no
engines. The library that runs the mesh builds its engines on these types; other libraries use them without running a
mesh. Each record has one definition, and using it doesn't pull in the engines.

## What it builds on

pp-cpp-common only (`Error`/`Roe`, the `Value` tree, public-address checks), pinned in `cmake/PpPins.cmake`. Tests use
googletest.

No third-party code ships from here; `THIRD_PARTY_NOTICES.md` and `UPSTREAM.json` say so and list the test-only
googletest (pp-specs cpp-source-layout CS023). `scripts/check_third_party_notices.py` (pp-cpp-common's, copied
unchanged) keeps them true.

## Docs

- [README.md](README.md): what the types are for and how to consume the library.
- [docs/BUILD.md](docs/BUILD.md): building alone and inside another project, and the options it reads.
- [docs/RELEASE.md](docs/RELEASE.md): what counts as a major or a minor, tags and pins.

## Build, test and checks

```bash
cmake -S . -B build -DPP_MESH_TYPES_BUILD_TESTS=ON && cmake --build build && ctest --test-dir build --output-on-failure
./scripts/check_format.sh                 # clang-format 23.1.5; --fix to format
./scripts/check_common_cmake_copies.sh    # cmake/PpFetchPin.cmake is pp-cpp-common's, at the pin
```

`-DPP_CPP_COMMON_SOURCE_DIR=<checkout>` builds against a local pp-cpp-common. Warnings are errors
(`PP_MESH_TYPES_WARNINGS_AS_ERRORS`, on by default). CI builds and tests on Linux, Windows and macOS, runs the fuzz
targets under libFuzzer (`tests/fuzz/`), and builds `cmake/consumers/basic`.

## Rules here

- **No new dependency.** Never add crypto, Amp, the mesh's engines, a socket, a thread or I/O: a type that needs one
  belongs in a library above this one. A new dependency is a design change, not a fix.
- **Paths and names are the contract:** headers under `include/mesh/types/`, included as `"mesh/types/…"`, in
  `namespace pp::mesh`. Renaming or moving one is a major.
- **Everything under `include/` is public.** A change that breaks a consumer's build (a removed or renamed type, field
  or function, a changed signature or meaning) is a major; additions are minors. A record's fields that go over the
  wire or to disk follow their contract (pp-specs for a shared one).
- **`PublicAddress.h` only forwards** to pp-cpp-common's `common/net/PublicAddress.h`. Change the rules there; this
  header goes at the next major.
- **Consumers build with warnings as errors:** deprecate in the doc comment, not with `[[deprecated]]`.

## Common tasks

| Task | Where to look |
|------|---------------|
| Add a type or field | `include/mesh/types/`, a test in `tests/` (one `*_test.cpp` per header with behaviour, registered in `CMakeLists.txt`) |
| Change what a consumer sees | `CMakeLists.txt`, [docs/BUILD.md](docs/BUILD.md), `cmake/consumers/basic` |
| A decoder of outside bytes (its fuzz target) | [tests/fuzz/README.md](tests/fuzz/README.md) |
| Release | [docs/RELEASE.md](docs/RELEASE.md): version bump last, tag the green merge commit |
