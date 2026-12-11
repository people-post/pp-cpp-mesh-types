#include "mesh/types/ServiceLoad.h"

#include <cstdio>

int main() {
  std::printf("%s\n", pp::mesh::MeshServiceName(pp::mesh::MeshService::Relay));
  return 0;
}
