# pp-cpp-mesh-types

The shared words for peers and addresses, with no sockets: the phone book (directory rows, mesh node rows, the
directory client interface), address disclosure, hop candidates, relay scope and capability flags.

Apps and libraries that talk about peers without running a mesh — pp-cpp-core's people and net, pp-cpp-comms — use
these types; pp-cpp-mesh builds its engines on the same ones, so each record has one definition. It depends on
pp-cpp-common only.

Headers keep the paths and names they had in pp-cpp-mesh (`#include "mesh/types/…"`, `namespace pp::mesh`), so call
sites do not change when they move here.

**Status:** created 2026-12-08; the records move in from pp-cpp-mesh's `pp_mesh_types` in step 2 of the network
layers ([pp-dude capability-repos CR031](https://github.com/people-post/pp-dude/blob/main/projects/capability-repos/DECISIONS.md),
PHASES § P6). The mesh's own protocol words (service load, media channels, multiaddr ranking, DHT and capacity
config) stay in pp-cpp-mesh.

## Consume (FetchContent)

Pin a release tag cut from `main`, as with the other people-post libraries.
