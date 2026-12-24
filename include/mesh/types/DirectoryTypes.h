#pragma once

/**
 * The directory's node list: the mesh nodes it lists (MeshNodeHit) and the devices under a node's Account ID
 * (DirectoryEndpoint). The people words (a person's hit, the contact's ids, the icon) and the two people calls left in
 * v3.0.0; they are not this repo's.
 */

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace pp::mesh {

/** One device under an Account ID. `updated_at` is Unix ms. */
struct DirectoryEndpoint {
  std::string peer_id;
  std::vector<std::string> multiaddrs;
  int64_t updated_at = 0;
  /**
   * The relays holding this device's reservations (RelayNames.h): PeerIds, best first, at most kMaxNamedRelays, kept as
   * NamedRelays keeps them. A device nothing can dial directly has relays and no multiaddrs. Empty: none named (a
   * directory or device from before the field), dialed as before.
   */
  std::vector<std::string> relays;
};

struct MeshCapabilitiesAd {
  bool circuit_relay = false;
  bool media_relay = false;
  bool dht = false;
  /** Prepared ahead of the ledger transport: directory/config only until it ships. */
  bool ledger_gateway = false;
};

struct MeshNodeHit {
  /** The node's Account ID (`account:…`): its directory row's key. */
  std::string account_id;
  std::optional<std::string> nickname;
  std::vector<DirectoryEndpoint> endpoints;
  MeshCapabilitiesAd capabilities;
  std::string expires_at;
  /** person | mesh_node; default mesh_node for ListMeshNodes rows. */
  std::string entity_kind;
  /** Monotonic directory/chain seq; 0 when provider omits. */
  int64_t seq = 0;
  /**
   * The account's keys and their binding, as a key card carries them (pp-specs `vectors/account_card_vectors.json`,
   * `kem_binding_vectors.json`): `signing_public_key_b64` and `kem_public_key_b64` are typed blobs (the algorithm id
   * byte, then the key); `kem_binding_b64` is the KEM binding v2 blob, `u8 2 ‖ ext area ‖ LenBytes signature (typed)`,
   * the account's signature binding the KEM key to it. The mesh carries them for the app and verifies nothing in them.
   */
  std::optional<std::string> signing_public_key_b64;
  std::optional<std::string> kem_public_key_b64;
  std::optional<std::string> kem_binding_b64;
  /**
   * A key or the binding names an algorithm, or the binding a version, this build does not know: the bytes are kept
   * as received, and the app reads the peer as "needs a newer app" rather than as having bad keys.
   */
  bool keys_update_needed = false;
  /**
   * What the node says it runs: claims, so they may exclude it from candidates (a wire mismatch, a missing
   * feature), never rank it higher. 0 / empty = not said (an older node or directory): dialed as before.
   */
  int amp_wire = 0;
  std::string node_version;
  std::vector<std::string> features;
};

} // namespace pp::mesh
