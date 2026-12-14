// SPDX-License-Identifier: MIT
#pragma once

#include <cstdint>

namespace eidetic::core {

// How a click or drag on the overlay selects pixels from the frozen frame
// (STYLE-vocabulary.md, "capture mode"). The sidecar text of each value is
// mapped only in SidecarCodec.cpp.
enum class CaptureMode : std::uint8_t { Region, Window, Fullscreen };

} // namespace eidetic::core
