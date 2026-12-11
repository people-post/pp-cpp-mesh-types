#include "mesh/types/MediaChannel.h"

#include <gtest/gtest.h>

namespace pp::mesh {
namespace {

// One byte: kind in the high nibble, level in the low one.
TEST(MediaChannelTest, KindAndLevelShareOneByte) {
  EXPECT_EQ(kMediaChannelAudio, 0x00);
  EXPECT_EQ(VideoChannel(1), 0x11);
  EXPECT_EQ(VideoChannel(2), 0x12);
  EXPECT_EQ(VideoChannel(kMaxVideoLevel), 0x1F);
  EXPECT_TRUE(IsAudioChannel(kMediaChannelAudio));
  EXPECT_FALSE(IsVideoChannel(kMediaChannelAudio));
  EXPECT_TRUE(IsVideoChannel(VideoChannel(2)));
  EXPECT_EQ(VideoLevelOf(VideoChannel(2)), 2);
  EXPECT_EQ(VideoLevelOf(kMediaChannelAudio), 0);
}

TEST(MediaChannelTest, OnlyLevelsOneToFifteenAreVideo) {
  EXPECT_FALSE(IsVideoChannel(0x10)) << "level 0 is not a video level";
  EXPECT_FALSE(IsVideoChannel(0x21)) << "a data channel";
  EXPECT_FALSE(IsVideoChannel(0x31)) << "unknown kind";
  EXPECT_FALSE(IsVideoChannel(0x0111)) << "the relay's u16 high byte is 0";
  EXPECT_FALSE(IsAudioChannel(0x01)) << "audio has no level";
  EXPECT_FALSE(IsVideoLevel(0));
  EXPECT_FALSE(IsVideoLevel(16));
}

// The data track (pp-specs traffic-classes TC009): kind 2, the low nibble the application's channel.
TEST(MediaChannelTest, DataChannelsAreKindTwo) {
  EXPECT_EQ(DataChannel(0), 0x20);
  EXPECT_EQ(DataChannel(kMaxDataChannel), 0x2F);
  EXPECT_TRUE(IsDataChannel(0x20));
  EXPECT_TRUE(IsDataChannel(DataChannel(7)));
  EXPECT_EQ(DataChannelNumberOf(DataChannel(7)), 7);
  EXPECT_FALSE(IsDataChannel(kMediaChannelAudio));
  EXPECT_FALSE(IsDataChannel(VideoChannel(1)));
  EXPECT_FALSE(IsDataChannel(0x30)) << "a reserved kind";
  EXPECT_FALSE(IsDataChannel(0x0120)) << "the relay's u16 high byte is 0";
  EXPECT_FALSE(IsAudioChannel(DataChannel(0)));
}

} // namespace
} // namespace pp::mesh
