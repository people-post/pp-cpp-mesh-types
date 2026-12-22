# mesh-types' fuzz targets

Every decoder of bytes someone else wrote has a fuzz target (pp-specs cpp-source-layout CS027, § 15). They are
built by pp-cpp-common's `pp_fuzz_target()` (its `docs/FUZZ.md`): in the fuzz build (`-DPP_FUZZ=ON`, clang, the
sanitizers) each runs its seeds and a fixed number of inputs from a fixed seed; in every other build each replays
its seeds as a test.

```sh
CC=clang CXX=clang++ cmake -S . -B build-fuzz -DCMAKE_BUILD_TYPE=Release -DPP_FUZZ=ON \
  -DCMAKE_C_FLAGS="-fsanitize=address,undefined,fuzzer-no-link -fno-sanitize-recover=undefined -fno-omit-frame-pointer" \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined,fuzzer-no-link -fno-sanitize-recover=undefined -fno-omit-frame-pointer"
cmake --build build-fuzz --target pp_fuzz_targets
ctest --test-dir build-fuzz -L fuzz --output-on-failure
```

The types here carry no wire of their own: these are the readers a node runs over what it got from others: a
reply's JSON, and lists of PeerIds and multiaddrs from directory rows, DHT records and offers (one per line,
`fuzz_lines.h`). A target that keeps a list also checks what the reader promises about it.

| Who sends it | Decoder | Target |
|---|---|---|
| Any peer a node asks | A reply's levels: `NoteReplyLoads` (`LoadField`, `MeshServiceFromName`, `ServiceLoadFromWire`), through `common::TryParseObject` | `service_loads` |
| Rows, records, links | `NamedRelays`, `IsPeerIdText` (at most `kMaxNamedRelays` kept, each a PeerId and not the host) | `relay_names` |
| Rows, records, offers | `IsSameIpv4Subnet24`, `MultiaddrHasPrivateIpv4Host`, `MultiaddrHasPublicDialHost`, `CircuitHopDialBookAllowsRegister`, `CircuitHopMultiaddrIsUdpDialable`, `PreferredDialMultiaddr`, `OrderDialMultiaddrsWorstToBest`, `PreferLocalMediaHop` | `hop_dial` |
| Rows, records, offers | `DialWorthyMultiaddrs` (it only drops, never every address) | `dial_worthy` |

## Seeds

`tests/fuzz/<target>/`, one input per file, written by hand: each is a few lines of text (the service-level seeds
start with a byte that picks the service replying). An input kept after a fault is named for what it found and stays
for good.
