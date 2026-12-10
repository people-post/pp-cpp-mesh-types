# pp-cpp-mesh-types

The words people-post's libraries use about peers and the mesh, with no sockets and no Amp: plain data types, a
directory interface and a few pure functions. It depends on [pp-cpp-common](https://github.com/people-post/pp-cpp-common)
only.

Apps and libraries that talk about peers without running a mesh — pp-cpp-core's people, net, product and runtime;
pp-cpp-comms — build on these, and pp-cpp-mesh builds its engines on the same ones, so each record has one
definition. Headers keep the paths and names they had in pp-cpp-mesh (`#include "mesh/types/…"`, `namespace
pp::mesh`), so call sites do not change when a repo moves to this one.

## Contents

| Header | What it holds |
|---|---|
| `DirectoryTypes.h` | The directory's (phone book's) vocabulary: identity kinds, the devices under an Account ID, hits |
| `IDirectoryClient.h` | The directory client interface (HTTP, Amp, failover and mocks implement it) |
| `AddressDisclosure.h` | Who may learn this device's network address (everyone, contacts, friendly, nobody) |
| `MeshHopTypes.h` | Hop candidates: affinity, reachability class, and the roles a candidate may be used for |
| `MeshHopDial.h` | Reading a multiaddr for a dial: same /24, private host, publicly dialable host |
| `RelayScope.h` | Relay scope bands for picking a relay to escalate to, as bit flags |
| `ServiceLoad.h` | How busy a node is, per service it offers, as the node judges and reports it |
| `MediaChannel.h` | A media frame's channel: track kind and level |
| `MeshConfigTypes.h` | A node's capabilities, and its DHT, capacity and media-relay configuration |
| `MeshLimits.h` | A host's limits (v2.0): the link table, Amp's budgets, the turn budget, the live paths' timers — the overrides a config carries (`mesh.limits`); pp-cpp-mesh holds the role presets |
| `MeshExecutors.h` | Where a mesh hands work off its I/O lane, given by its host |
| `PublicAddress.h` | Forwards to pp-cpp-common's `common/net/PublicAddress.h` (moved there in v1.8.0); leaves at the next major |

## Versions

- **v2.0.0** (pp-dude capability-repos CR031 step 9): `MeshCapacityConfig::links` leaves — the link table's size is
  `MeshLimits::max_links`, in the new `MeshLimits.h` (the overrides' vocabulary, so a config carries them below
  pp-cpp-mesh).
- **v1.0.0**: all of `mesh/types` from pp-cpp-mesh v11.0.0, unchanged.

## Where it came from

Moved from pp-cpp-mesh **v11.0.0** (`include/mesh/types/`, `src/types/` and its tests), unchanged, in step 2 of the
network layers ([pp-dude capability-repos CR031](https://github.com/people-post/pp-dude/blob/main/projects/capability-repos/DECISIONS.md),
PHASES § P6); the history before the move is pp-cpp-mesh's. pp-cpp-mesh links this repo instead of building its own
from its step 4; until then a build cannot have both (the configure says so).

## Build

```bash
cmake -S . -B build -DPP_MESH_TYPES_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

`-DPP_CPP_COMMON_SOURCE_DIR=<checkout>` builds against a local pp-cpp-common. CI builds and tests on Ubuntu 24.04,
Windows 2022 and macOS 15, and checks formatting with clang-format 23.1.5 (`scripts/check_format.sh`).

## Consume (FetchContent)

Pin a release tag cut from `main` (do not track `main`):

```cmake
include(FetchContent)
FetchContent_Declare(
  pp_cpp_mesh_types
  GIT_REPOSITORY https://github.com/people-post/pp-cpp-mesh-types.git
  GIT_TAG v1.0.0
)
FetchContent_MakeAvailable(pp_cpp_mesh_types)
target_link_libraries(your_target PUBLIC pp_mesh_types)
```

It needs pp-cpp-common v1.8.0 or newer; a build that already has `pp_common` keeps its own.

## Releasing and contributing

Releases are tags on `main` ([docs/RELEASE.md](docs/RELEASE.md)): semver on the headers under `include/mesh/types/`.
Changes land by pull request, with the `required` check and one approving review; [AGENTS.md](AGENTS.md) has the
rules for changes (pp-cpp-common only, paths and names are the contract), and `.github/CODEOWNERS` the reviewers.
