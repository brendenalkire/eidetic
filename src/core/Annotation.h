// SPDX-License-Identifier: MIT
#pragma once

#include "core/Shape.h"

#include <QList>

namespace eidetic::core {

// The ordered set of shapes attached to one capture (STYLE-vocabulary.md,
// "annotation"). The list order is the drawing order. An UnsupportedShape
// keeps its position in the list, so that Flattener and the viewer know where
// it lies in the drawing order.
struct Annotation
{
    QList<Shape> shapes;

    // Returns true when the list holds at least one UnsupportedShape.
    [[nodiscard]] bool hasUnsupportedShapes() const;

    friend bool operator==(const Annotation &lhs, const Annotation &rhs) = default;
};

} // namespace eidetic::core
