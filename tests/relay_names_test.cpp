#include "mesh/types/RelayNames.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace {

// crypto's golden PeerIds (1952 × 0x42, 1952 × 0x01) and three more of the same form.
const std::string kA = "QmTWkSQAcGsETogTFKrPJ3GzdHG3vP9UwXVyp2HeK9YBvP";
const std::string kB = "QmeKYz9h9AozszFqAkRzwxx4xGheEMYRVrLHuh7EMG7Bie";
const std::string kC = "QmYwAPJzv5CZsnA625s3Xf2nemtYgPpHdWEz79ojWnPbdG";
const std::string kD = "QmXoypizjW3WknFiJnKLwHCnL72vedxjQkDDP1mXWo6uco";
const std::string kE = "QmUNLLsPACCz1vLxQVkXqqLX5R1X345qqfHbsf67hvA3Nn";

} // namespace

TEST(RelayNamesTest, PeerIdTextIsQmAndBase58) {
  EXPECT_TRUE(pp::mesh::IsPeerIdText(kA));
  EXPECT_TRUE(pp::mesh::IsPeerIdText(kB));
  EXPECT_FALSE(pp::mesh::IsPeerIdText(""));
  EXPECT_FALSE(pp::mesh::IsPeerIdText(kA.substr(0, 45)));
  EXPECT_FALSE(pp::mesh::IsPeerIdText(kA + "x"));
  EXPECT_FALSE(pp::mesh::IsPeerIdText("12D3KooWQmTWkSQAcGsETogTFKrPJ3GzdHG3vP9UwXVyp")); // another form, not pp's
  std::string zero = kA;
  zero[10] = '0'; // outside the alphabet, as are O, I and l
  EXPECT_FALSE(pp::mesh::IsPeerIdText(zero));
  EXPECT_FALSE(pp::mesh::IsPeerIdText("/ip4/203.0.113.5/udp/443/adp/2/p2p/" + kA));
}

// The link contract's rule (pp-specs LINK.md `relays`): drop what is not a PeerId, the host itself and repeats; keep the
// first four of the rest, in order.
TEST(RelayNamesTest, ReaderKeepsTheFirstFourValidOnes) {
  EXPECT_EQ(pp::mesh::NamedRelays({kA, "not-a-peer", kB, kA, kC}, kC), (std::vector<std::string>{kA, kB}));
  EXPECT_EQ(pp::mesh::NamedRelays({"", kA, kB, kC, kD, kE}), (std::vector<std::string>{kA, kB, kC, kD}));
  // A dropped entry takes no place.
  EXPECT_EQ(pp::mesh::NamedRelays({"x", "y", kA, kA, kB, kC, kD}), (std::vector<std::string>{kA, kB, kC, kD}));
  EXPECT_TRUE(pp::mesh::NamedRelays({}).empty());
  EXPECT_EQ(pp::mesh::kMaxNamedRelays, 4u);
}
