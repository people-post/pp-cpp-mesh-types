#include "mesh/types/AddressDisclosure.h"

#include <gtest/gtest.h>

namespace pp::mesh {
namespace {

AddressDisclosurePolicy PolicyWith(const DirectAudience audience) {
  AddressDisclosurePolicy policy;
  policy.audience = audience;
  policy.contacts = {"QmContact", "QmFriend", "account:friend"};
  policy.friendly = {"QmFriend", "account:friend"};
  policy.blocked = {"QmBlocked"};
  return policy;
}

// Who may learn our address, per audience; Blocked never.
TEST(AddressDisclosureTest, AudienceDecidesWhoIsAllowed) {
  const auto everyone = PolicyWith(DirectAudience::Everyone);
  EXPECT_TRUE(everyone.AllowsDirect("QmStranger"));
  EXPECT_FALSE(everyone.AllowsDirect("QmBlocked")) << "Blocked is never allowed";

  const auto contacts = PolicyWith(DirectAudience::Contacts);
  EXPECT_TRUE(contacts.AllowsDirect("QmContact"));
  EXPECT_TRUE(contacts.AllowsDirect("QmFriend"));
  EXPECT_FALSE(contacts.AllowsDirect("QmStranger"));

  const auto friendly = PolicyWith(DirectAudience::Friendly);
  EXPECT_TRUE(friendly.AllowsDirect("QmFriend"));
  EXPECT_TRUE(friendly.AllowsDirect("account:friend")) << "an account id works like a PeerId";
  EXPECT_FALSE(friendly.AllowsDirect("QmContact"));

  const auto nobody = PolicyWith(DirectAudience::Nobody);
  EXPECT_FALSE(nobody.AllowsDirect("QmFriend"));

  EXPECT_FALSE(everyone.AllowsDirect("")) << "no identity, no disclosure";
}

TEST(AddressDisclosureTest, GateAllowsNothingUntilPublishedAndNullGateAllowsAll) {
  AddressDisclosureGate gate;
  EXPECT_FALSE(gate.AllowsDirect("QmContact"));
  gate.Publish(PolicyWith(DirectAudience::Contacts));
  EXPECT_TRUE(gate.AllowsDirect("QmContact"));
  EXPECT_FALSE(AllowsDirect(&gate, "QmStranger"));
  EXPECT_TRUE(AllowsDirect(nullptr, "QmStranger")) << "unwired callers disclose as before";
}

// Public records (the directory) carry our addresses only for an everyone audience.
TEST(AddressDisclosureTest, BlockedKeysAreKnown) {
  const auto policy = PolicyWith(DirectAudience::Everyone);
  EXPECT_TRUE(policy.IsBlocked("QmBlocked"));
  EXPECT_FALSE(policy.IsBlocked("QmStranger"));
  EXPECT_FALSE(policy.IsBlocked(""));
}

// A withheld key is never allowed our address, under any audience and even as a contact; it is not Blocked.
TEST(AddressDisclosureTest, AWithheldKeyIsNeverAllowedAndIsNotBlocked) {
  for (const auto audience :
       {DirectAudience::Everyone, DirectAudience::Contacts, DirectAudience::Friendly, DirectAudience::Nobody}) {
    auto policy = PolicyWith(audience);
    policy.withheld = {"QmFriend", "QmStranger"};
    EXPECT_FALSE(policy.AllowsDirect("QmFriend")) << DirectAudienceName(audience);
    EXPECT_FALSE(policy.AllowsDirect("QmStranger")) << DirectAudienceName(audience);
    EXPECT_FALSE(policy.IsBlocked("QmFriend")) << "its links are kept";
    EXPECT_FALSE(policy.IsBlocked("QmStranger"));
  }
  auto everyone = PolicyWith(DirectAudience::Everyone);
  everyone.withheld = {"QmStranger"};
  EXPECT_TRUE(everyone.AllowsDirect("QmOther")) << "only the keys it holds";
  AddressDisclosureGate gate;
  gate.Publish(everyone);
  EXPECT_FALSE(gate.AllowsDirect("QmStranger"));
  EXPECT_FALSE(gate.IsBlocked("QmStranger"));
}

TEST(AddressDisclosureTest, OnlyEveryonePublishesAddresses) {
  EXPECT_TRUE(PublishesAddresses(DirectAudience::Everyone));
  EXPECT_FALSE(PublishesAddresses(DirectAudience::Contacts));
  EXPECT_FALSE(PublishesAddresses(DirectAudience::Friendly));
  EXPECT_FALSE(PublishesAddresses(DirectAudience::Nobody));
}

TEST(AddressDisclosureTest, AudienceNamesRoundTrip) {
  for (const auto audience :
       {DirectAudience::Everyone, DirectAudience::Contacts, DirectAudience::Friendly, DirectAudience::Nobody}) {
    EXPECT_EQ(DirectAudienceFromName(DirectAudienceName(audience)), audience);
  }
  EXPECT_FALSE(DirectAudienceFromName("strangers").has_value());
}

} // namespace
} // namespace pp::mesh
