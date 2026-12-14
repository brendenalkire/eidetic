// SPDX-License-Identifier: MIT
#include "core/Annotation.h"
#include "core/Shape.h"

#include <QColor>
#include <QJsonObject>
#include <QJsonValue>
#include <QPointF>
#include <QRectF>
#include <QTest>

using namespace Qt::StringLiterals;
using eidetic::core::Annotation;
using eidetic::core::ArrowShape;
using eidetic::core::HighlightShape;
using eidetic::core::PixelateShape;
using eidetic::core::RectangleShape;
using eidetic::core::Shape;
using eidetic::core::UnsupportedShape;

namespace {

ArrowShape arrow()
{
    return ArrowShape{ .id = u"s1"_s,
                       .color = QColor(0xE5, 0x39, 0x35, 0xFF),
                       .strokeWidth = 4,
                       .from = QPointF(10, 20),
                       .to = QPointF(200, 120),
                       .unknownFields = { } };
}

RectangleShape rectangle()
{
    return RectangleShape{ .id = u"s2"_s,
                           .color = QColor(0x1E, 0x88, 0xE5, 0xCC),
                           .strokeWidth = 2.5,
                           .rect = QRectF(12.5, 8, 300.75, 150.25),
                           .unknownFields = { } };
}

HighlightShape highlight()
{
    return HighlightShape{ .id = u"s3"_s,
                           .color = QColor(0xFF, 0xEB, 0x3B, 0x66),
                           .rect = QRectF(0, 0, 640, 48.5),
                           .unknownFields = { } };
}

PixelateShape pixelate()
{
    return PixelateShape{
        .id = u"s4"_s, .rect = QRectF(40, 40, 300, 60), .blockSize = 16, .unknownFields = { }
    };
}

UnsupportedShape callout()
{
    return UnsupportedShape{ .json = QJsonObject{ { u"type"_s, u"callout"_s },
                                                  { u"id"_s, u"s9"_s },
                                                  { u"text"_s, u"later"_s } } };
}

} // namespace

class TestAnnotation : public QObject
{
    Q_OBJECT

private slots:
    void reportsUnsupportedShapes();
    void reportsNoUnsupportedShapesForKnownTypes();
    void comparesShapesByValue();
    void keepsDrawingOrder();
};

void TestAnnotation::reportsUnsupportedShapes()
{
    const Annotation first{ .shapes = { callout(), arrow(), pixelate() } };
    const Annotation middle{ .shapes = { arrow(), callout(), pixelate() } };
    const Annotation last{ .shapes = { arrow(), pixelate(), callout() } };
    const Annotation only{ .shapes = { callout() } };
    QVERIFY(first.hasUnsupportedShapes());
    QVERIFY(middle.hasUnsupportedShapes());
    QVERIFY(last.hasUnsupportedShapes());
    QVERIFY(only.hasUnsupportedShapes());
}

void TestAnnotation::reportsNoUnsupportedShapesForKnownTypes()
{
    const Annotation known{ .shapes = { arrow(), rectangle(), highlight(), pixelate() } };
    QVERIFY(!known.hasUnsupportedShapes());
    const Annotation empty;
    QVERIFY(!empty.hasUnsupportedShapes());
}

void TestAnnotation::comparesShapesByValue()
{
    const Annotation first{ .shapes = { arrow(), rectangle(), highlight(), pixelate(),
                                        callout() } };
    Annotation second{ .shapes = { arrow(), rectangle(), highlight(), pixelate(), callout() } };
    QVERIFY(first == second);

    ArrowShape changed = arrow();
    changed.unknownFields.insert(u"futureHeadStyle"_s, u"open"_s);
    second.shapes[0] = changed;
    QVERIFY(!(first == second));

    Annotation third{ .shapes = { arrow(), rectangle(), highlight(), pixelate(), callout() } };
    QJsonObject json = callout().json;
    json.insert(u"text"_s, u"changed"_s);
    third.shapes[4] = UnsupportedShape{ .json = json };
    QVERIFY(!(first == third));

    Annotation fourth{ .shapes = { arrow(), rectangle(), highlight(), pixelate(), callout() } };
    PixelateShape smaller = pixelate();
    smaller.blockSize = 8;
    fourth.shapes[3] = smaller;
    QVERIFY(!(first == fourth));
}

void TestAnnotation::keepsDrawingOrder()
{
    const Annotation forward{ .shapes = { arrow(), pixelate() } };
    const Annotation reversed{ .shapes = { pixelate(), arrow() } };
    QVERIFY(!(forward == reversed));
    QVERIFY(std::holds_alternative<ArrowShape>(forward.shapes.at(0)));
    QVERIFY(std::holds_alternative<PixelateShape>(forward.shapes.at(1)));
}

QTEST_GUILESS_MAIN(TestAnnotation)
#include "tst_Annotation.moc"
