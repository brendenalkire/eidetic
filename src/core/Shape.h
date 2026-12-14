// SPDX-License-Identifier: MIT
#pragma once

#include <QColor>
#include <QJsonObject>
#include <QPointF>
#include <QRectF>
#include <QString>

#include <variant>

namespace eidetic::core {

// The shape types of sidecar schema version 1 (PRD decisions D07 and R04;
// tasking decision S03). Geometry is in the original's physical pixel
// coordinates. The member initializers only give the members a defined value:
// no shape type holds a domain default such as a default color or the default
// block size 16, and no shape type enforces the block-size floor of 10, which
// Flattener enforces (TD05).
//
// unknownFields holds the members of a sidecar shape object that the type does
// not define, so that a member added by a newer build survives a rewrite by
// this build. SidecarCodec is the only code that fills and writes it.

struct ArrowShape
{
    QString id;
    QColor color;
    qreal strokeWidth = 0;
    QPointF from;
    QPointF to;
    QJsonObject unknownFields;

    friend bool operator==(const ArrowShape &lhs, const ArrowShape &rhs) = default;
};

struct RectangleShape
{
    QString id;
    QColor color;
    qreal strokeWidth = 0;
    QRectF rect;
    QJsonObject unknownFields;

    friend bool operator==(const RectangleShape &lhs, const RectangleShape &rhs) = default;
};

// A translucent highlight: a filled rectangle whose color's alpha channel sets
// its translucency.
struct HighlightShape
{
    QString id;
    QColor color;
    QRectF rect;
    QJsonObject unknownFields;

    friend bool operator==(const HighlightShape &lhs, const HighlightShape &rhs) = default;
};

// A pixelate shape (a redaction).
struct PixelateShape
{
    QString id;
    QRectF rect;
    int blockSize = 0;
    QJsonObject unknownFields;

    friend bool operator==(const PixelateShape &lhs, const PixelateShape &rhs) = default;
};

// A shape whose type this build does not know, kept whole so that a rewrite
// does not damage it.
struct UnsupportedShape
{
    QJsonObject json;

    friend bool operator==(const UnsupportedShape &lhs, const UnsupportedShape &rhs) = default;
};

using Shape =
        std::variant<ArrowShape, RectangleShape, HighlightShape, PixelateShape, UnsupportedShape>;

} // namespace eidetic::core
