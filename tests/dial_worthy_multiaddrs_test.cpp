#include "mesh/types/DialWorthyMultiaddrs.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

// What a node publishes and what a reader dials leaves out a container's or a LAN's address beside a public one; a
// LAN-only list stays.
TEST(DialWorthyMultiaddrsTest, LocalAddressesGoBesideAPublicOne) {
  const std::string container = "/ip4/172.17.0.2/udp/443/adp/2/p2p/12D3KooWNode";
  const std::string loopback = "/ip4/127.0.0.1/udp/443/adp/2/p2p/12D3KooWNode";
  const std::string ula = "/ip6/fd12::5/udp/443/adp/2/p2p/12D3KooWNode";
  const std::string pub = "/ip4/54.198.185.139/udp/443/adp/2/p2p/12D3KooWNode";
  const std::string named = "/dns4/relay.example/udp/443/adp/2/p2p/12D3KooWNode";
  EXPECT_EQ(pp::mesh::DialWorthyMultiaddrs({container, loopback, pub, ula, named}),
            (std::vector<std::string>{pub, named}));
  EXPECT_EQ(pp::mesh::DialWorthyMultiaddrs({container, ula}), (std::vector<std::string>{container, ula}));
  EXPECT_TRUE(pp::mesh::DialWorthyMultiaddrs({}).empty());
}
