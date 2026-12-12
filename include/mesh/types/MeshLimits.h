#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace pp::mesh {

/**
 * A host's limits, in one place (v2.0): the link table, Amp's budgets, the io lane's turn budget and the live paths'
 * timers. Vocabulary, so a config (an app's, an operator's `mesh.limits`) can carry it below the mesh. One struct twice
 * in the library that runs the mesh: a role's preset (PresetFor: every field set) and a host's overrides
 * (MeshHostConfig::limits: each field set replaces the preset's, one unset keeps it); EffectiveLimits merges the two —
 * what the host runs with, every field set (MeshHost::Limits, the operator snapshot's `limits`). For an Amp budget, 0
 * turns that limit off (Amp's meaning). An honest peer stays far under every budget; past one, a datagram is dropped
 * (its dialer resends) or an open refused — a delay, not a failure, for the honest.
 */
struct MeshLimits {
  // The link table.

  /** Links in Amp's table: one per peer, a serving node's one per client (kServerMaxLinks; was capacity.links). */
  std::optional<size_t> max_links;
  /** Inbound handshakes pending at once: under half the table, so a flood cannot fill it. */
  std::optional<size_t> max_pending_inbound;

  // Amp's budgets (each per window of 1 s but the rekey interval).

  /**
   * Datagrams naming no association from one source (an IPv4 address, an IPv6 /64) a second. A serving node's is
   * generous: one carrier CGNAT address fronts hundreds of phones, which redial together after a carrier blip, each
   * hello resent up to 6 times — 256 lets ~40 fresh handshakes a second through from one address.
   */
  std::optional<uint32_t> per_source;
  /** Sources counted in one window. */
  std::optional<size_t> max_sources;
  /**
   * Plain datagrams one association takes before it has keys. Amp seals only once the whole handshake is done, and
   * its chunks are resent and acked plain until then, so the need grows with the RTT: measured (park_test's slow
   * seeds) 64 passes at 100 ms, not at 200; 96 at 1.5 s; 128 at 2 s. 256 for every role leaves room.
   */
  std::optional<uint32_t> per_association;
  /**
   * Channel opens one peer may send a second. A serving node's allows a relay in front of many clients opening a
   * circuit's carrier channel each to it, and a hosted ledger's RPC, one channel a request: honest clients measured
   * ~125 a second each, a ledger relay forwards thousands a second to its beacon.
   */
  std::optional<uint32_t> opens;
  /** A peer's rekey requests answered at most this often (Amp rekeys only when asked; one held completes late). */
  std::optional<std::chrono::milliseconds> min_rekey_interval;
  /**
   * A link whose sends go unanswered this long is probed, and let go if the probe goes unanswered (Amp's
   * unanswered_send_window, v2.4): 15 s for every role — both ends of a link must be as patient, since an end that let
   * go discards the other's packets without a word. Shorter frees a vanished peer sooner and turns a longer outage of
   * the sender's own network into a redial. 0: never probed for it.
   */
  std::optional<std::chrono::milliseconds> unanswered_send_window;

  // The io lane.

  /**
   * How long one turn of the io lane runs its posted tasks and timers before it yields to the socket, the link walk
   * and keepalives (Amp's SetTurnBudget; the rest run in the next turn, at once). A device's lane carries the app's
   * bursts — a reconnect storm, a large sync — that must not starve its calls: 10 ms for every role (a burst on a
   * node's lane must not starve its keepalives either). 0: no budget.
   */
  std::optional<std::chrono::microseconds> turn_budget;

  // The live paths' timers (mesh/live: LivePaths).

  /** A heartbeat on the active path at least this often (500 ms), and on a standby (10 s). */
  std::optional<std::chrono::milliseconds> active_heartbeat;
  std::optional<std::chrono::milliseconds> standby_heartbeat;
  /** The active path silent this long fails over to the standby (1.5 s), and is lost (3 s). */
  std::optional<std::chrono::milliseconds> active_silence_failover;
  std::optional<std::chrono::milliseconds> active_silence_lost;
  /** How long a set that lost its last path waits for a new one before it is gone (30 s). */
  std::optional<std::chrono::milliseconds> reconnect_window;
  /** How long a migration's handshake may take once its control channel is open (5 s). */
  std::optional<std::chrono::milliseconds> migrate_timeout;
};

} // namespace pp::mesh
