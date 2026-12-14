// SPDX-License-Identifier: MIT
#include "core/Annotation.h"

#include <algorithm>

namespace eidetic::core {

bool Annotation::hasUnsupportedShapes() const
{
    return std::ranges::any_of(shapes, [](const Shape &shape) {
        return std::holds_alternative<UnsupportedShape>(shape);
    });
}

} // namespace eidetic::core
