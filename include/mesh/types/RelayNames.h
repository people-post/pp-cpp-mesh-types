#pragma once

/**
 * The relays a host names: PeerIds of the nodes holding its reservations, best first, at most kMaxNamedRelays. A host
 * that nothing outside can dial directly is reached through them: a dialer dials a named relay by the host's PeerId,
 * then a punch through the relay may take the link direct. Anything that hands out a host's addresses carries them
 * beside the addresses: a directory row's endpoint (DirectoryEndpoint::relays), a DHT record, a node's link.
 */

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace pp::mesh {

/** At most this many relays are named for one host, everywhere they are carried. */
inline constexpr size_t kMaxNamedRelays = 4;

/**
 * True when `text` has a PeerId's written form: base58btc (the Bitcoin alphabet) of a SHA-256 multihash, which is
 * `Qm` and 44 more characters. The form only; whether a key stands behind it is the link's to find out.
 */
bool IsPeerIdText(std::string_view text);

/**
 * `relays` as a reader keeps them: an entry that is not a PeerId, is `host_peer_id` itself or repeats an earlier one is
 * dropped; of those kept, the first kMaxNamedRelays, in their order. A writer passes its list through it too.
 */
std::vector<std::string> NamedRelays(const std::vector<std::string>& relays, std::string_view host_peer_id = {});

} // namespace pp::mesh
