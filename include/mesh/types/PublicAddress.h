#pragma once

// Moved to pp-cpp-common: `common/net/PublicAddress.h`, `pp::common::net` (v1.8.0), with the same rules. This header
// forwards to it, so `#include "mesh/types/PublicAddress.h"` and `pp::mesh::IsPublicIPv4` keep compiling until each
// caller moves to common's at its own step; it leaves this repo at its next major.
#include "common/net/PublicAddress.h"

namespace pp::mesh {

using ::pp::common::net::IsPublicIPv4;
using ::pp::common::net::IsPublicIPv6;

} // namespace pp::mesh
