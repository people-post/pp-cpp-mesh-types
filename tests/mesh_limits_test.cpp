#include "mesh/types/MeshConfigTypes.h"
#include "mesh/types/MeshLimits.h"

#include <gtest/gtest.h>

#include <type_traits>

// MeshLimits (v2.0) is the overrides' vocabulary: unset means "the role's preset", so a default one overrides nothing.
TEST(MeshLimitsTest, ADefaultOneOverridesNothing) {
  const pp::mesh::MeshLimits limits;
  EXPECT_FALSE(limits.max_links || limits.max_pending_inbound || limits.per_source || limits.max_sources ||
               limits.per_association || limits.opens || limits.min_rekey_interval || limits.unanswered_send_window ||
               limits.turn_budget);
}

// The live paths' six timers left MeshLimits in v3.0.0: the library that runs the paths holds its own.
template <typename T>
constexpr bool kHasLiveTimers =
    requires(T t) { t.active_heartbeat; } || requires(T t) { t.standby_heartbeat; } ||
    requires(T t) { t.active_silence_failover; } || requires(T t) { t.active_silence_lost; } ||
    requires(T t) { t.reconnect_window; } || requires(T t) { t.migrate_timeout; };
static_assert(!kHasLiveTimers<pp::mesh::MeshLimits>, "the live paths' timers are not MeshLimits' since v3.0.0");
struct LiveTimerProbe {
  int reconnect_window;
};
static_assert(kHasLiveTimers<LiveTimerProbe>, "the check sees a member named reconnect_window");

// The link table's size left the services' capacity (v2.0): it is MeshLimits::max_links.
template <typename T>
constexpr bool kHasLinks = requires(T t) { t.links; };
static_assert(!kHasLinks<pp::mesh::MeshCapacityConfig>, "capacity.links is MeshLimits::max_links since v2.0");
struct HasLinksProbe {
  int links;
};
static_assert(kHasLinks<HasLinksProbe>, "the check sees a member named links");
