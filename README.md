# pp-cpp-mesh-types

The words people-post's libraries use about peers and the mesh, with no sockets and no Amp: plain data types, a
directory interface and a few pure functions. It depends on [pp-cpp-common](https://github.com/people-post/pp-cpp-common)
only.

Apps and libraries that talk about peers without running a mesh build on these, and the library that runs the mesh
builds its engines on the same ones, so each record has one definition. Headers keep the paths and names they had
before they moved here (`#include "mesh/types/…"`, `namespace pp::mesh`), so call sites do not change when a repo moves
to this one.

## Contents

| Header | What it holds |
|---|---|
| `DirectoryTypes.h` | The directory's node list: the mesh nodes it lists and the devices under a node's Account ID |
| `IDirectoryClient.h` | The directory client interface for the node list (HTTP, Amp, failover and mocks implement it) |
| `AddressDisclosure.h` | Who may learn this device's network address (everyone, contacts, friendly, nobody) |
| `MeshHopTypes.h` | Hop candidates: affinity, reachability class, and the roles a candidate may be used for |
| `MeshHopDial.h` | Reading a multiaddr for a dial: same /24, private host, publicly dialable host |
| `DialWorthyMultiaddrs.h` | The addresses worth publishing or dialling from off the node's own network: local-scope ones go beside a public one (v2.5) |
| `RelayNames.h` | The relays a host names (v2.6): PeerIds holding its reservations, best first, at most 4, and how a reader keeps them; a directory endpoint carries them (`DirectoryEndpoint::relays`) |
| `RelayScope.h` | Relay scope bands for picking a relay to escalate to, as bit flags |
| `ServiceLoad.h` | How busy a node is, per service it offers, as the node judges and reports it |
| `MediaChannel.h` | A media frame's channel: track kind (audio, video, data) and level or data channel |
| `MeshConfigTypes.h` | A node's capabilities, and its DHT, capacity and media-relay configuration |
| `MeshLimits.h` | A host's limits (v2.0): the link table, Amp's budgets, the turn budget — the overrides a config carries (`mesh.limits`); the library that runs the mesh holds the role presets |
| `MeshExecutors.h` | Where a mesh hands work off its I/O lane, given by its host |

## Versions

- **v3.0.0** (a major: each item below removes a type, a field or a header):
  - The people words leave: `DirectoryHit`, `ContactId`, `ContactIdKind`, `ProfileIconRef`, the helpers only they
    used (`PreferredDirectoryEndpoint`, `FlattenDirectoryEndpoints`, `DirectoryEndpointHasPeerId`,
    `DirectoryHasMultiaddr`) and `IDirectoryClient`'s two people calls (`SearchPeople`, `LookupByAccount`). They are
    not this repo's. `IDirectoryClient` keeps the node list (`ListMeshNodes`, `MeshNodeHit`, `DirectoryEndpoint`).
  - `MeshLimits` loses the live paths' six timers (`active_heartbeat`, `standby_heartbeat`,
    `active_silence_failover`, `active_silence_lost`, `reconnect_window`, `migrate_timeout`). The library that runs
    the live paths holds its own; the mesh never read them.
  - `PublicAddress.h` goes, as v1.8.0 said it would: include pp-cpp-common's `common/net/PublicAddress.h`
    (`pp::common::net::IsPublicIPv4`, `IsPublicIPv6`).
- **v2.6.0**: `RelayNames.h` (`kMaxNamedRelays`, `IsPeerIdText`, `NamedRelays`) `DirectoryEndpoint::relays` and
  `MeshDirectoryNode::relays`: the relays a host names, so a directory row can say where a host nothing dials directly
  is reached.
- **v2.5.0**: `DialWorthyMultiaddrs` (`mesh/types/DialWorthyMultiaddrs.h`, `pp::mesh`), moved down so the library that runs the mesh can use it.
- **v2.4.0**: `MeshLimits::unanswered_send_window` — how long a link's sends may go unanswered before it is probed.
- **v2.2.0**: builds inside another project (pp-specs cpp-source-layout § 8): tests on only as the top-level project,
  pp-cpp-common from a pin list (`cmake/PpPins.cmake`, the pin mechanism copied from pp-cpp-common), a consumer job in
  CI. No change to the headers.
- **v2.0.0**: `MeshCapacityConfig::links` leaves — the link table's size is `MeshLimits::max_links`, in the new
  `MeshLimits.h` (the overrides' vocabulary, so a config carries them below the library that runs the mesh).
- **v1.0.0**: all of `mesh/types` as the library that runs the mesh had them, unchanged.

## Where it came from

Moved, unchanged, from the library that runs the mesh (its `include/mesh/types/`, `src/types/` and their tests), so
that what does not run a mesh can use the records without it; the history before the move is that library's. It now
links this repo instead of building its own; a build cannot have both copies (the configure says so).

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests are on when this is the top-level project. Building on its own, inside another project, and the pins:
[docs/BUILD.md](docs/BUILD.md). CI builds and tests on Ubuntu 24.04, Windows 2022 and macOS 15, configures a minimal
consumer, and checks formatting with clang-format 23.1.5 (`scripts/check_format.sh`).

## Consume

Pin a release tag cut from `main` (do not track `main`) and link `pp::mesh_types`: [docs/BUILD.md § Inside another
project](docs/BUILD.md#inside-another-project). It needs pp-cpp-common v1.8.0 or newer; a build that already has
`pp_common` keeps its own.

## Releasing and contributing

Releases are tags on `main` ([docs/RELEASE.md](docs/RELEASE.md)): semver on the headers under `include/mesh/types/`.
The version moves in the last commit of the PR that releases it, and its merge commit is tagged once the PR's checks
have passed. Changes land by pull request, with the `required` check and one approving review; [AGENTS.md](AGENTS.md)
has the rules for changes (pp-cpp-common only, paths and names are the contract), and `.github/CODEOWNERS` the
reviewers.
