#include "mesh/types/RelayNames.h"

#include <algorithm>

namespace pp::mesh {
namespace {

constexpr std::string_view kBase58Alphabet = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
constexpr size_t kPeerIdTextSize = 46;

} // namespace

bool IsPeerIdText(std::string_view text) {
  if (text.size() != kPeerIdTextSize || !text.starts_with("Qm")) {
    return false;
  }
  return std::all_of(text.begin(), text.end(),
                     [](char c) { return kBase58Alphabet.find(c) != std::string_view::npos; });
}

std::vector<std::string> NamedRelays(const std::vector<std::string>& relays, std::string_view host_peer_id) {
  std::vector<std::string> kept;
  for (const std::string& relay : relays) {
    if (kept.size() == kMaxNamedRelays) {
      break;
    }
    if (!IsPeerIdText(relay) || relay == host_peer_id || std::find(kept.begin(), kept.end(), relay) != kept.end()) {
      continue;
    }
    kept.push_back(relay);
  }
  return kept;
}

} // namespace pp::mesh
