#pragma once

#include "mesh/types/DirectoryTypes.h"
#include "common/Error.h"

#include <vector>

namespace pp::mesh {

/**
 * The directory's node list, as the mesh reads it (HTTP, Amp, failover and mocks implement it). Since v3.0.0 it has
 * no people calls: SearchPeople and LookupByAccount are not this repo's.
 */
class IDirectoryClient {
public:
  virtual ~IDirectoryClient() = default;
  /** The serving nodes the directory lists. Default: none (a mock, or a provider that lists none). */
  virtual Roe<std::vector<MeshNodeHit>> ListMeshNodes() { return std::vector<MeshNodeHit>{}; }
};

} // namespace pp::mesh
