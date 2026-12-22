#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace pp::mesh::fuzz {

/** The input as lines (at most `max_lines`), as a list carried in a row, record or offer reaches its reader. */
inline std::vector<std::string> Lines(const uint8_t* data, const size_t size, const size_t max_lines = 64) {
  const std::string text(reinterpret_cast<const char*>(data), size);
  std::vector<std::string> lines;
  size_t at = 0;
  while (at <= text.size() && lines.size() < max_lines) {
    const size_t end = text.find('\n', at);
    lines.push_back(text.substr(at, end == std::string::npos ? std::string::npos : end - at));
    if (end == std::string::npos) {
      break;
    }
    at = end + 1;
  }
  return lines;
}

} // namespace pp::mesh::fuzz
