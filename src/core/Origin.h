// SPDX-License-Identifier: MIT
#pragma once

#include <cstdint>

namespace eidetic::core {

// How a capture entered history (STYLE-vocabulary.md, "origin"). The sidecar
// text of each value is mapped only in SidecarCodec.cpp.
enum class Origin : std::uint8_t { Eidetic, Clipboard };

} // namespace eidetic::core
