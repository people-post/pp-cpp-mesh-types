// The relays a host names, as a reader keeps them from a directory row, a DHT record or a link (NamedRelays,
// IsPeerIdText): one per line, the first line the host's own PeerId.

#include "fuzz_lines.h"

#include "mesh/types/RelayNames.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  using namespace pp::mesh;
  std::vector<std::string> lines = fuzz::Lines(data, size);
  const std::string host = lines.empty() ? std::string() : lines.front();
  const std::vector<std::string> kept = NamedRelays(lines, host);
  if (kept.size() > kMaxNamedRelays) {
    std::abort(); // a reader never keeps more than the limit
  }
  for (const std::string& relay : kept) {
    if (!IsPeerIdText(relay) || relay == host) {
      std::abort(); // nor one that is not a PeerId, nor the host itself
    }
  }
  return 0;
}
