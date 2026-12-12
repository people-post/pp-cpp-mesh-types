#include "mesh/types/MeshConfigTypes.h"
#include "mesh/types/MeshLimits.h"

#include <gtest/gtest.h>

#include <type_traits>

// MeshLimits (v2.0) is the overrides' vocabulary: unset means "the role's preset", so a default one overrides nothing.
TEST(MeshLimitsTest, ADefaultOneOverridesNothing) {
  const pp::mesh::MeshLimits limits;
  EXPECT_FALSE(limits.max_links || limits.max_pending_inbound || limits.per_source || limits.max_sources ||
               limits.per_association || limits.opens || limits.min_rekey_interval || limits.unanswered_send_window ||
               limits.turn_budget || limits.active_heartbeat || limits.standby_heartbeat ||
               limits.active_silence_failover || limits.active_silence_lost || limits.reconnect_window ||
               limits.migrate_timeout);
}

// The link table's size left the services' capacity (v2.0): it is MeshLimits::max_links.
template <typename T>
constexpr bool kHasLinks = requires(T t) { t.links; };
static_assert(!kHasLinks<pp::mesh::MeshCapacityConfig>, "capacity.links is MeshLimits::max_links since v2.0");
struct HasLinksProbe {
  int links;
};
static_assert(kHasLinks<HasLinksProbe>, "the check sees a member named links");
