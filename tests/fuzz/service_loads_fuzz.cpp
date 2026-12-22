// A reply's service levels, as a node reads them from any peer it asks (NoteReplyLoads: "load", and "loads" with a
// level for each service it names; LoadField, MeshServiceFromName, ServiceLoadFromWire), through
// common::TryParseObject. The first byte picks the service that replied.

#include "common/ValueJson.h"
#include "mesh/types/ServiceLoad.h"

#include <cstddef>
#include <cstdint>
#include <string>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  using namespace pp::mesh;
  if (size == 0) {
    return 0;
  }
  const auto replying = static_cast<MeshService>(data[0] % kMeshServiceCount);
  const auto reply = pp::common::TryParseObject(std::string(reinterpret_cast<const char*>(data + 1), size - 1));
  if (!reply) {
    return 0;
  }
  PeerLoadBook book;
  NoteReplyLoads(book, "QmPeer", replying, *reply, 1'000);
  for (size_t i = 0; i < kMeshServiceCount; ++i) {
    (void)book.Load("QmPeer", static_cast<MeshService>(i), 1'000);
  }
  (void)LoadField(*reply);
  return 0;
}
