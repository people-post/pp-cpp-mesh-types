#include "mesh/types/IDirectoryClient.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace pp::mesh {
namespace {

// Since v3.0.0 the client is the node list's only: no people call is left to implement.
static_assert(!std::is_abstract_v<IDirectoryClient>, "a client need implement nothing but what it lists");

TEST(DirectoryClientTest, AClientThatListsNothingListsNoNodes) {
  IDirectoryClient client;
  auto nodes = client.ListMeshNodes();
  ASSERT_TRUE(static_cast<bool>(nodes));
  EXPECT_TRUE(nodes->empty());
}

TEST(DirectoryClientTest, AClientListsItsNodesWithTheirDevices) {
  struct OneNode : IDirectoryClient {
    Roe<std::vector<MeshNodeHit>> ListMeshNodes() override {
      MeshNodeHit node;
      node.account_id = "account:node";
      node.endpoints.push_back({"12D3KooWDevice", {"/ip4/203.0.113.7/udp/4001"}, 1'700'000'000'000, {"12D3KooWRelay"}});
      node.capabilities.circuit_relay = true;
      return std::vector<MeshNodeHit>{node};
    }
  };
  OneNode client;
  IDirectoryClient& as_client = client;
  auto nodes = as_client.ListMeshNodes();
  ASSERT_TRUE(static_cast<bool>(nodes));
  ASSERT_EQ(nodes->size(), 1u);
  const MeshNodeHit& node = nodes->front();
  EXPECT_EQ(node.account_id, "account:node");
  ASSERT_EQ(node.endpoints.size(), 1u);
  EXPECT_EQ(node.endpoints[0].peer_id, "12D3KooWDevice");
  EXPECT_EQ(node.endpoints[0].relays, std::vector<std::string>{"12D3KooWRelay"});
  EXPECT_TRUE(node.capabilities.circuit_relay);
}

} // namespace
} // namespace pp::mesh
