// A hop's multiaddrs, as the mesh reads them from directory rows, DHT records and offers (one per line): the checks
// (IsSameIpv4Subnet24, MultiaddrHasPrivateIpv4Host, MultiaddrHasPublicDialHost, CircuitHopDialBookAllowsRegister,
// CircuitHopMultiaddrIsUdpDialable) and the choices over the list (PreferredDialMultiaddr,
// OrderDialMultiaddrsWorstToBest, PreferLocalMediaHop).

#include "fuzz_lines.h"

#include "mesh/types/MeshHopDial.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  using namespace pp::mesh;
  const std::vector<std::string> lines = fuzz::Lines(data, size);
  std::vector<MeshHopCandidate> candidates;
  for (size_t i = 0; i < lines.size(); ++i) {
    const std::string& ma = lines[i];
    (void)IsSameIpv4Subnet24(ma, lines[(i + 1) % lines.size()]);
    (void)MultiaddrHasPrivateIpv4Host(ma);
    (void)MultiaddrHasPublicDialHost(ma);
    (void)CircuitHopDialBookAllowsRegister(ma);
    (void)CircuitHopMultiaddrIsUdpDialable(ma);
    MeshHopCandidate candidate;
    candidate.peer_id = "QmHop" + std::to_string(i % 4);
    candidate.multiaddr = ma;
    candidates.push_back(std::move(candidate));
  }
  (void)PreferredDialMultiaddr(lines);
  (void)OrderDialMultiaddrsWorstToBest(lines);
  (void)PreferLocalMediaHop(candidates, "QmHop1", lines.empty() ? std::string() : lines.back());
  return 0;
}
