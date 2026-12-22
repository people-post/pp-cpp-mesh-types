// The addresses a node keeps as worth dialling from off its network (DialWorthyMultiaddrs), from a list read off a
// row, a record or an offer (one per line).

#include "fuzz_lines.h"

#include "mesh/types/DialWorthyMultiaddrs.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  const std::vector<std::string> lines = pp::mesh::fuzz::Lines(data, size);
  const std::vector<std::string> kept = pp::mesh::DialWorthyMultiaddrs(lines);
  if (kept.size() > lines.size() || (kept.empty() && !lines.empty())) {
    std::abort(); // it only drops, and never every address
  }
  return 0;
}
