// SPDX-License-Identifier: MIT
#pragma once

#include <QVersionNumber>

namespace eidetic::core {

// Returns the CMake project version of this build, as declared by
// project(Eidetic VERSION ...) in the root CMakeLists.txt (Tranche 1).
[[nodiscard]] QVersionNumber buildVersion();

} // namespace eidetic::core
