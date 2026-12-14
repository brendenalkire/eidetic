// SPDX-License-Identifier: MIT
#include "core/SidecarCodec.h"

#include "core/Annotation.h"
#include "core/CaptureRecord.h"
#include "core/Shape.h"

#include <QByteArray>
#include <QColor>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QRegularExpression>
#include <QSet>
#include <QStringList>
#include <QTest>

#include <array>
#include <cmath>
#include <limits>
#include <optional>
#include <variant>

using namespace Qt::StringLiterals;
using eidetic::core::ArrowShape;
using eidetic::core::CaptureId;
using eidetic::core::CaptureMode;
using eidetic::core::CaptureRecord;
using eidetic::core::HighlightShape;
using eidetic::core::Origin;
using eidetic::core::ParseResult;
using eidetic::core::PixelateShape;
using eidetic::core::PreservedFields;
using eidetic::core::RectangleShape;
using eidetic::core::SerializeResult;
using eidetic::core::Shape;
using eidetic::core::SidecarCodec;
using eidetic::core::SidecarParseError;
using eidetic::core::UnsupportedShape;

namespace {

// Returns the JSON that serialize writes. When serialize refuses the record,
// records a test failure and returns an empty array.
QByteArray serializedJson(const CaptureRecord &record, const PreservedFields &preserved)
{
    const SerializeResult result = SidecarCodec::serialize(record, preserved);
    if (!result.json) {
        QTest::qFail(qPrintable(u"serialize refused the record at "_s + result.errorField),
                     __FILE__, __LINE__);
        return { };
    }
    return *result.json;
}

// The 14 top-level keys of sidecar schema version 1 (PRD decision R04).
const QStringList &knownTopLevelKeys()
{
    static const QStringList keys{
        u"schema"_s, u"id"_s,          u"createdAt"_s, u"lastCapturedAt"_s, u"width"_s,
        u"height"_s, u"contentHash"_s, u"origin"_s,    u"captureMode"_s,    u"recovered"_s,
        u"tags"_s,   u"pinned"_s,      u"note"_s,      u"shapes"_s,
    };
    return keys;
}

QString fixturesDir()
{
    return QString::fromUtf8(EIDETIC_TEST_SIDECAR_FIXTURES_DIR);
}

QByteArray readFixture(const QString &name)
{
    QFile file(fixturesDir() + u'/' + name);
    if (!file.open(QIODevice::ReadOnly))
        qFatal("Cannot open the sidecar fixture %ls", qUtf16Printable(name));
    return file.readAll();
}

QJsonObject jsonObjectOf(const QByteArray &json)
{
    return QJsonDocument::fromJson(json).object();
}

QByteArray jsonBytesOf(const QJsonObject &object)
{
    return QJsonDocument(object).toJson(QJsonDocument::Indented);
}

// The compact JSON text of one value, for byte comparison (tasking decision
// K13: QJsonValue::operator== compares an integer and a double as doubles).
QByteArray compactText(const QJsonValue &value)
{
    return QJsonDocument(QJsonArray{ value }).toJson(QJsonDocument::Compact);
}

QJsonValue jsonValueOf(const QByteArray &text)
{
    return QJsonDocument::fromJson("[" + text + "]").array().at(0);
}

// Returns object with the value at path replaced, or removed when value is
// empty. path is "key", "key[i]", or "key[i].member".
QJsonObject withValueAt(QJsonObject object, const QString &path,
                        const std::optional<QJsonValue> &value)
{
    static const QRegularExpression pathForm(u"^(\\w+)(?:\\[(\\d+)\\](?:\\.(\\w+))?)?$"_s);
    const QRegularExpressionMatch match = pathForm.match(path);
    if (!match.hasMatch())
        qFatal("Unsupported test path %ls", qUtf16Printable(path));
    const QString key = match.captured(1);
    if (!match.hasCaptured(2)) {
        if (value)
            object.insert(key, *value);
        else
            object.remove(key);
        return object;
    }
    QJsonArray array = object.value(key).toArray();
    const qsizetype index = match.captured(2).toLongLong();
    if (!match.hasCaptured(3)) {
        if (value)
            array[index] = *value;
        else
            array.removeAt(index);
    } else {
        QJsonObject element = array.at(index).toObject();
        if (value)
            element.insert(match.captured(3), *value);
        else
            element.remove(match.captured(3));
        array[index] = element;
    }
    object.insert(key, array);
    return object;
}

void verifyColor(const QColor &color, int red, int green, int blue, int alpha)
{
    QCOMPARE(color.red(), red);
    QCOMPARE(color.green(), green);
    QCOMPARE(color.blue(), blue);
    QCOMPARE(color.alpha(), alpha);
}

// Compares each coordinate with double equality: QPointF::operator== and
// QCOMPARE on qreal are fuzzy and would hide a precision loss.
void verifyExactly(qreal actual, qreal expected)
{
    QVERIFY2(actual == expected,
             qPrintable(u"%1 != %2"_s.arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)));
}

void verifyRect(const QRectF &rect, qreal x, qreal y, qreal width, qreal height)
{
    verifyExactly(rect.x(), x);
    verifyExactly(rect.y(), y);
    verifyExactly(rect.width(), width);
    verifyExactly(rect.height(), height);
}

// Checks the shapes of one per-type fixture against the literal values
// written in it (tasking Task 7).
void verifyFixtureShapes(const QString &fixture, const QList<Shape> &shapes)
{
    if (fixture == u"schema1-arrow.json"_s) {
        QCOMPARE(shapes.size(), 1);
        const auto *arrow = std::get_if<ArrowShape>(&shapes.at(0));
        QVERIFY(arrow);
        QCOMPARE(arrow->id, u"s1"_s);
        verifyColor(arrow->color, 0xE5, 0x39, 0x35, 0xFF);
        verifyExactly(arrow->strokeWidth, 4);
        verifyExactly(arrow->from.x(), 10.25);
        verifyExactly(arrow->from.y(), 20.5);
        verifyExactly(arrow->to.x(), 123.456789012345);
        verifyExactly(arrow->to.y(), 120.0625);
        QVERIFY(arrow->unknownFields.isEmpty());
    } else if (fixture == u"schema1-rectangle.json"_s) {
        QCOMPARE(shapes.size(), 1);
        const auto *rectangle = std::get_if<RectangleShape>(&shapes.at(0));
        QVERIFY(rectangle);
        QCOMPARE(rectangle->id, u"s1"_s);
        verifyColor(rectangle->color, 0x1E, 0x88, 0xE5, 0xCC);
        verifyExactly(rectangle->strokeWidth, 2.5);
        verifyRect(rectangle->rect, 12.5, 8.0, 300.75, 150.25);
    } else if (fixture == u"schema1-highlight.json"_s) {
        QCOMPARE(shapes.size(), 1);
        const auto *highlight = std::get_if<HighlightShape>(&shapes.at(0));
        QVERIFY(highlight);
        QCOMPARE(highlight->id, u"s1"_s);
        verifyColor(highlight->color, 0xFF, 0xEB, 0x3B, 0x66);
        verifyRect(highlight->rect, 0.0, 0.0, 640.0, 48.5);
    } else if (fixture == u"schema1-pixelate.json"_s) {
        QCOMPARE(shapes.size(), 2);
        const auto *first = std::get_if<PixelateShape>(&shapes.at(0));
        const auto *second = std::get_if<PixelateShape>(&shapes.at(1));
        QVERIFY(first);
        QVERIFY(second);
        QCOMPARE(first->id, u"s1"_s);
        verifyRect(first->rect, 40.0, 40.0, 300.0, 60.0);
        QCOMPARE(first->blockSize, 16);
        QCOMPARE(second->id, u"s2"_s);
        verifyRect(second->rect, 400.5, 10.0, 120.0, 30.0);
        QCOMPARE(second->blockSize, 8);
    } else {
        QFAIL("unhandled fixture");
    }
}

// Compares the compact JSON text of every top-level key of before that
// SidecarCodec does not know with the same key in after.
void verifyUnknownKeysSurvive(const QJsonObject &before, const QJsonObject &after)
{
    for (const QString &key : before.keys()) {
        if (knownTopLevelKeys().contains(key))
            continue;
        QVERIFY2(after.contains(key), qPrintable(key));
        QCOMPARE(compactText(after.value(key)), compactText(before.value(key)));
    }
}

void verifyRejected(const ParseResult &result, SidecarParseError error, const QString &field)
{
    QCOMPARE(result.error, error);
    QCOMPARE(result.errorField, field);
    QVERIFY(!result.isOk());
    QVERIFY(!result.sidecar.has_value());
}

} // namespace

class TestSidecarCodec : public QObject
{
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void roundTripsEachShapeType_data();
    void roundTripsEachShapeType();
    void keepsBlockSizeBelowFloor();
    void readsColorAsRedGreenBlueAlpha();
    void writesContentHashInLowercase();
    void writesCurrentSchemaForNewCapture();
    void writesReadableSidecar();
    void keepsTagsAsWritten();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void rejectsNonJsonInput_data();
    void rejectsNonJsonInput();
    void rejectsNonObjectInput();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void reportsEachMissingKey_data();
    void reportsEachMissingKey();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void reportsEachInvalidValue_data();
    void reportsEachInvalidValue();
    void preservesUnknownTopLevelFields();
    void keepsUnsupportedShapeInPlace();
    void keepsUnknownMembersOfKnownShape();
    void readsNewerSchemaAndKeepsIt();
    void everyFixtureSurvivesRewrite();
    void refusesRecordThatParseRejects();
    void writtenSidecarParsesForEveryAcceptedRecord();
};

void TestSidecarCodec::roundTripsEachShapeType_data()
{
    QTest::addColumn<QString>("fixture");
    QTest::newRow("arrow") << u"schema1-arrow.json"_s;
    QTest::newRow("rectangle") << u"schema1-rectangle.json"_s;
    QTest::newRow("highlight") << u"schema1-highlight.json"_s;
    QTest::newRow("pixelate") << u"schema1-pixelate.json"_s;
}

void TestSidecarCodec::roundTripsEachShapeType()
{
    QFETCH(QString, fixture);
    const ParseResult parsed = SidecarCodec::parse(readFixture(fixture));
    if (!parsed.sidecar)
        QFAIL(qPrintable(u"the fixture was rejected at "_s + parsed.errorField));
    verifyFixtureShapes(fixture, parsed.sidecar->record.annotation.shapes);
    if (QTest::currentTestFailed())
        return;

    const QByteArray written = serializedJson(parsed.sidecar->record, parsed.sidecar->preserved);
    const ParseResult reparsed = SidecarCodec::parse(written);
    if (!reparsed.sidecar)
        QFAIL(qPrintable(u"the written sidecar was rejected at "_s + reparsed.errorField));
    verifyFixtureShapes(fixture, reparsed.sidecar->record.annotation.shapes);
    if (QTest::currentTestFailed())
        return;
    QCOMPARE(reparsed.sidecar->record, parsed.sidecar->record);
    QCOMPARE(reparsed.sidecar->preserved, parsed.sidecar->preserved);

    const QByteArray rewritten =
            serializedJson(reparsed.sidecar->record, reparsed.sidecar->preserved);
    QCOMPARE(rewritten, written);
}

void TestSidecarCodec::keepsBlockSizeBelowFloor()
{
    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-pixelate.json"_s));
    if (!parsed.sidecar)
        QFAIL("the pixelate fixture was rejected");
    const auto *small = std::get_if<PixelateShape>(&parsed.sidecar->record.annotation.shapes.at(1));
    QVERIFY(small);
    QCOMPARE(small->blockSize, 8);

    const QJsonObject written =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    const QJsonValue blockSize =
            written.value(u"shapes"_s).toArray().at(1).toObject().value(u"blockSize"_s);
    QCOMPARE(compactText(blockSize), "[8]"_ba);
}

void TestSidecarCodec::readsColorAsRedGreenBlueAlpha()
{
    const QJsonObject arrow = jsonObjectOf(readFixture(u"schema1-arrow.json"_s));
    const ParseResult parsed = SidecarCodec::parse(
            jsonBytesOf(withValueAt(arrow, u"shapes[0].color"_s, QJsonValue(u"#11223344"_s))));
    if (!parsed.sidecar)
        QFAIL("the sidecar was rejected");
    const auto *shape = std::get_if<ArrowShape>(&parsed.sidecar->record.annotation.shapes.at(0));
    QVERIFY(shape);
    verifyColor(shape->color, 0x11, 0x22, 0x33, 0x44);
    if (QTest::currentTestFailed())
        return;
    const QJsonObject written =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    QCOMPARE(written.value(u"shapes"_s).toArray().at(0).toObject().value(u"color"_s).toString(),
             u"#11223344"_s);

    const ParseResult lowercase = SidecarCodec::parse(
            jsonBytesOf(withValueAt(arrow, u"shapes[0].color"_s, QJsonValue(u"#e53935ff"_s))));
    if (!lowercase.sidecar)
        QFAIL("the sidecar with a lowercase color was rejected");
    const QJsonObject rewritten =
            jsonObjectOf(serializedJson(lowercase.sidecar->record, lowercase.sidecar->preserved));
    QCOMPARE(rewritten.value(u"shapes"_s).toArray().at(0).toObject().value(u"color"_s).toString(),
             u"#E53935FF"_s);
}

void TestSidecarCodec::writesContentHashInLowercase()
{
    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-clipboard.json"_s));
    if (!parsed.sidecar)
        QFAIL("the clipboard fixture was rejected");
    QCOMPARE(parsed.sidecar->record.contentHash,
             QByteArray::fromHex(
                     "5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c"));
    QCOMPARE(parsed.sidecar->record.contentHash.size(), 32);
    const QJsonObject written =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    QCOMPARE(written.value(u"contentHash"_s).toString(),
             u"sha256:5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c"_s);
}

void TestSidecarCodec::writesCurrentSchemaForNewCapture()
{
    QCOMPARE(SidecarCodec::currentSchema, 1);
    const PreservedFields fresh;
    QCOMPARE(fresh.schema, 1);
    QVERIFY(fresh.unknownFields.isEmpty());

    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-arrow.json"_s));
    if (!parsed.sidecar)
        QFAIL("the arrow fixture was rejected");
    const QJsonObject written = jsonObjectOf(serializedJson(parsed.sidecar->record, fresh));
    QCOMPARE(compactText(written.value(u"schema"_s)), "[1]"_ba);
}

void TestSidecarCodec::writesReadableSidecar()
{
    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-arrow.json"_s));
    if (!parsed.sidecar)
        QFAIL("the arrow fixture was rejected");
    const QByteArray written = serializedJson(parsed.sidecar->record, parsed.sidecar->preserved);
    QVERIFY(written.startsWith("{\n    \""));
    QVERIFY(written.endsWith("}\n"));
    QVERIFY(!written.contains('\r'));
    QVERIFY(written.contains("\"schema\": 1"));

    const QJsonDocument document = QJsonDocument::fromJson(written);
    QVERIFY(document.isObject());
    QStringList keys = document.object().keys();
    QStringList expected = knownTopLevelKeys();
    keys.sort();
    expected.sort();
    QCOMPARE(keys, expected);
}

void TestSidecarCodec::keepsTagsAsWritten()
{
    const QJsonObject arrow = jsonObjectOf(readFixture(u"schema1-arrow.json"_s));
    const QJsonArray tags{ u" a "_s, u"A"_s, u""_s };
    const ParseResult parsed =
            SidecarCodec::parse(jsonBytesOf(withValueAt(arrow, u"tags"_s, tags)));
    if (!parsed.sidecar)
        QFAIL("the sidecar was rejected");
    QCOMPARE(parsed.sidecar->record.tags, QStringList({ u" a "_s, u"A"_s, u""_s }));
    const QJsonObject written =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    QCOMPARE(compactText(written.value(u"tags"_s)), compactText(tags));
}

void TestSidecarCodec::rejectsNonJsonInput_data()
{
    QTest::addColumn<QString>("fixture");
    QTest::newRow("empty") << u"malformed/empty.json"_s;
    QTest::newRow("truncated") << u"malformed/truncated.json"_s;
}

void TestSidecarCodec::rejectsNonJsonInput()
{
    QFETCH(QString, fixture);
    const ParseResult result = SidecarCodec::parse(readFixture(fixture));
    verifyRejected(result, SidecarParseError::NotJson, QString());
    QVERIFY(!result.errorDetail.isEmpty());
}

void TestSidecarCodec::rejectsNonObjectInput()
{
    const ParseResult result = SidecarCodec::parse(readFixture(u"malformed/not-an-object.json"_s));
    verifyRejected(result, SidecarParseError::NotObject, QString());
}

void TestSidecarCodec::reportsEachMissingKey_data()
{
    QTest::addColumn<QString>("key");
    for (const QString &key : knownTopLevelKeys())
        QTest::newRow(qPrintable(key)) << key;
}

void TestSidecarCodec::reportsEachMissingKey()
{
    QFETCH(QString, key);
    const QJsonObject arrow = jsonObjectOf(readFixture(u"schema1-arrow.json"_s));
    QVERIFY(arrow.contains(key));
    const ParseResult result =
            SidecarCodec::parse(jsonBytesOf(withValueAt(arrow, key, std::nullopt)));
    verifyRejected(result, SidecarParseError::MissingField, key);
}

void TestSidecarCodec::reportsEachInvalidValue_data()
{
    QTest::addColumn<QString>("fixture");
    QTest::addColumn<QString>("path");
    // The replacement value as JSON text; empty text removes the member.
    QTest::addColumn<QByteArray>("replacement");
    QTest::addColumn<SidecarParseError>("error");
    QTest::addColumn<QString>("field");

    const QString arrow = u"schema1-arrow.json"_s;
    const QString rectangle = u"schema1-rectangle.json"_s;
    const QString pixelate = u"schema1-pixelate.json"_s;
    const QString clipboard = u"schema1-clipboard.json"_s;
    const SidecarParseError invalidField = SidecarParseError::InvalidField;
    const SidecarParseError missingField = SidecarParseError::MissingField;
    const SidecarParseError unsupportedSchema = SidecarParseError::UnsupportedSchema;

    QTest::newRow("id uppercase digit")
            << arrow << u"id"_s << "\"20261212T000324Z-7F3A9C\""_ba << invalidField << u"id"_s;
    QTest::newRow("createdAt without Z")
            << arrow << u"createdAt"_s << "\"2026-12-12T00:03:24.512\""_ba << invalidField
            << u"createdAt"_s;
    QTest::newRow("width 0") << arrow << u"width"_s << "0"_ba << invalidField << u"width"_s;
    QTest::newRow("width string") << arrow << u"width"_s << "\"1920\""_ba << invalidField
                                  << u"width"_s;
    QTest::newRow("height 2.5") << arrow << u"height"_s << "2.5"_ba << invalidField << u"height"_s;
    QTest::newRow("contentHash md5")
            << arrow << u"contentHash"_s
            << "\"md5:3f9a1c0e5b7d2a4f6e8c1b3d5f7a9c2e4b6d8f0a1c3e5b7d9f2a4c6e8b0d1f3a\""_ba
            << invalidField << u"contentHash"_s;
    QTest::newRow("contentHash 63 digits")
            << arrow << u"contentHash"_s
            << "\"sha256:3f9a1c0e5b7d2a4f6e8c1b3d5f7a9c2e4b6d8f0a1c3e5b7d9f2a4c6e8b0d1f3\""_ba
            << invalidField << u"contentHash"_s;
    QTest::newRow("origin camera")
            << arrow << u"origin"_s << "\"camera\""_ba << invalidField << u"origin"_s;
    QTest::newRow("captureMode scroll")
            << arrow << u"captureMode"_s << "\"scroll\""_ba << invalidField << u"captureMode"_s;
    QTest::newRow("captureMode region with origin clipboard")
            << clipboard << u"captureMode"_s << "\"region\""_ba << invalidField << u"captureMode"_s;
    QTest::newRow("recovered string")
            << arrow << u"recovered"_s << "\"no\""_ba << invalidField << u"recovered"_s;
    QTest::newRow("tags not an array")
            << arrow << u"tags"_s << "\"invoice\""_ba << invalidField << u"tags"_s;
    QTest::newRow("tags holding 5")
            << arrow << u"tags"_s << "[\"invoice\", 5]"_ba << invalidField << u"tags[1]"_s;
    QTest::newRow("pinned 1") << arrow << u"pinned"_s << "1"_ba << invalidField << u"pinned"_s;
    QTest::newRow("note 5") << arrow << u"note"_s << "5"_ba << invalidField << u"note"_s;
    QTest::newRow("shapes not an array")
            << arrow << u"shapes"_s << "{}"_ba << invalidField << u"shapes"_s;
    QTest::newRow("shape not an object")
            << arrow << u"shapes[0]"_s << "\"arrow\""_ba << invalidField << u"shapes[0]"_s;
    QTest::newRow("shape without type") << arrow << u"shapes[0]"_s << R"({"id": "s1"})"_ba
                                        << missingField << u"shapes[0].type"_s;
    QTest::newRow("shape type not a string")
            << arrow << u"shapes[0].type"_s << "5"_ba << invalidField << u"shapes[0].type"_s;
    QTest::newRow("arrow without to")
            << arrow << u"shapes[0].to"_s << QByteArray() << missingField << u"shapes[0].to"_s;
    QTest::newRow("arrow from with three numbers")
            << arrow << u"shapes[0].from"_s << "[10.25, 20.5, 1]"_ba << invalidField
            << u"shapes[0].from"_s;
    QTest::newRow("arrow from with a string")
            << arrow << u"shapes[0].from"_s << "[10.25, \"20.5\"]"_ba << invalidField
            << u"shapes[0].from"_s;
    QTest::newRow("shape id empty")
            << arrow << u"shapes[0].id"_s << "\"\""_ba << invalidField << u"shapes[0].id"_s;
    QTest::newRow("color #FFF") << arrow << u"shapes[0].color"_s << "\"#FFF\""_ba << invalidField
                                << u"shapes[0].color"_s;
    QTest::newRow("color #GG0000FF") << arrow << u"shapes[0].color"_s << "\"#GG0000FF\""_ba
                                     << invalidField << u"shapes[0].color"_s;
    QTest::newRow("strokeWidth 0") << arrow << u"shapes[0].strokeWidth"_s << "0"_ba << invalidField
                                   << u"shapes[0].strokeWidth"_s;
    QTest::newRow("strokeWidth -1") << arrow << u"shapes[0].strokeWidth"_s << "-1"_ba
                                    << invalidField << u"shapes[0].strokeWidth"_s;
    QTest::newRow("rect width -5")
            << rectangle << u"shapes[0].rect"_s << "[12.5, 8.0, -5, 150.25]"_ba << invalidField
            << u"shapes[0].rect"_s;
    QTest::newRow("blockSize 16.5") << pixelate << u"shapes[0].blockSize"_s << "16.5"_ba
                                    << invalidField << u"shapes[0].blockSize"_s;
    QTest::newRow("blockSize 0") << pixelate << u"shapes[0].blockSize"_s << "0"_ba << invalidField
                                 << u"shapes[0].blockSize"_s;
    QTest::newRow("two shapes with id s1")
            << pixelate << u"shapes[1].id"_s << "\"s1\""_ba << invalidField << u"shapes[1].id"_s;
    QTest::newRow("schema string")
            << arrow << u"schema"_s << "\"1\""_ba << unsupportedSchema << u"schema"_s;
    QTest::newRow("schema 0") << arrow << u"schema"_s << "0"_ba << unsupportedSchema << u"schema"_s;
    QTest::newRow("schema -1") << arrow << u"schema"_s << "-1"_ba << unsupportedSchema
                               << u"schema"_s;
}

void TestSidecarCodec::reportsEachInvalidValue()
{
    QFETCH(QString, fixture);
    QFETCH(QString, path);
    QFETCH(QByteArray, replacement);
    QFETCH(SidecarParseError, error);
    QFETCH(QString, field);

    std::optional<QJsonValue> value;
    if (!replacement.isEmpty()) {
        value = jsonValueOf(replacement);
        QVERIFY(!value->isUndefined());
    }
    const QJsonObject changed = withValueAt(jsonObjectOf(readFixture(fixture)), path, value);
    verifyRejected(SidecarCodec::parse(jsonBytesOf(changed)), error, field);
}

void TestSidecarCodec::preservesUnknownTopLevelFields()
{
    const QByteArray fixture = readFixture(u"schema1-unknown-fields.json"_s);
    const ParseResult parsed = SidecarCodec::parse(fixture);
    if (!parsed.sidecar)
        QFAIL(qPrintable(u"the fixture was rejected at "_s + parsed.errorField));

    QStringList preservedKeys = parsed.sidecar->preserved.unknownFields.keys();
    QStringList expectedKeys{
        u"futureString"_s,     u"futureInteger"_s, u"futureMaxInteger"_s, u"futureNegative"_s,
        u"futureDouble"_s,     u"futureBool"_s,    u"futureNull"_s,       u"futureEmptyObject"_s,
        u"futureEmptyArray"_s, u"futureNested"_s,
    };
    preservedKeys.sort();
    expectedKeys.sort();
    QCOMPARE(preservedKeys, expectedKeys);

    const QJsonObject before = jsonObjectOf(fixture);
    const QJsonObject after =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    verifyUnknownKeysSurvive(before, after);
    if (QTest::currentTestFailed())
        return;
    // Literal texts: an integer above 2^53 survives only as an integer, and
    // QJsonValue::operator== would accept 9007199254740992 here.
    QCOMPARE(compactText(after.value(u"futureInteger"_s)), "[9007199254740993]"_ba);
    QCOMPARE(compactText(after.value(u"futureMaxInteger"_s)), "[9223372036854775807]"_ba);
    QCOMPARE(compactText(after.value(u"futureNested"_s)), R"([{"a":[1,{"b":"c"}],"d":2.5}])"_ba);
    QCOMPARE(after.value(u"futureString"_s).toString(), u"naïve \"quoted\" \\ text"_s);
}

void TestSidecarCodec::keepsUnsupportedShapeInPlace()
{
    const QByteArray fixture = readFixture(u"schema1-unknown-fields.json"_s);
    const ParseResult parsed = SidecarCodec::parse(fixture);
    if (!parsed.sidecar)
        QFAIL("the unknown-fields fixture was rejected");
    const QList<Shape> &shapes = parsed.sidecar->record.annotation.shapes;
    QCOMPARE(shapes.size(), 3);
    QVERIFY(std::holds_alternative<ArrowShape>(shapes.at(0)));
    QVERIFY(std::holds_alternative<eidetic::core::UnsupportedShape>(shapes.at(1)));
    QVERIFY(std::holds_alternative<PixelateShape>(shapes.at(2)));
    QVERIFY(parsed.sidecar->record.annotation.hasUnsupportedShapes());

    const QJsonArray before = jsonObjectOf(fixture).value(u"shapes"_s).toArray();
    const QJsonArray after =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved))
                    .value(u"shapes"_s)
                    .toArray();
    QCOMPARE(after.size(), 3);
    QCOMPARE(compactText(after.at(1)), compactText(before.at(1)));
    QCOMPARE(compactText(after.at(1)),
             R"([{"anchor":[5,5],"id":"s2","text":"later","type":"callout"}])"_ba);
    QCOMPARE(after.at(0).toObject().value(u"type"_s).toString(), u"arrow"_s);
    QCOMPARE(after.at(2).toObject().value(u"type"_s).toString(), u"pixelate"_s);
}

void TestSidecarCodec::keepsUnknownMembersOfKnownShape()
{
    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-unknown-fields.json"_s));
    if (!parsed.sidecar)
        QFAIL("the unknown-fields fixture was rejected");
    const auto *arrow = std::get_if<ArrowShape>(&parsed.sidecar->record.annotation.shapes.at(0));
    QVERIFY(arrow);
    QCOMPARE(arrow->unknownFields, QJsonObject({ { u"futureHeadStyle"_s, u"open"_s } }));

    const QJsonObject written =
            jsonObjectOf(serializedJson(parsed.sidecar->record, parsed.sidecar->preserved));
    const QJsonObject shape = written.value(u"shapes"_s).toArray().at(0).toObject();
    QCOMPARE(shape.value(u"futureHeadStyle"_s).toString(), u"open"_s);
    QCOMPARE(shape.value(u"type"_s).toString(), u"arrow"_s);
}

void TestSidecarCodec::readsNewerSchemaAndKeepsIt()
{
    const QByteArray fixture = readFixture(u"schema2-newer.json"_s);
    const ParseResult parsed = SidecarCodec::parse(fixture);
    if (!parsed.sidecar)
        QFAIL(qPrintable(u"the newer-schema fixture was rejected at "_s + parsed.errorField));
    QVERIFY(parsed.isOk());
    QCOMPARE(parsed.sidecar->preserved.schema, 2);
    QCOMPARE(parsed.sidecar->record.note, u"Written by a newer build"_s);
    QVERIFY(parsed.sidecar->record.annotation.hasUnsupportedShapes());

    const QByteArray written = serializedJson(parsed.sidecar->record, parsed.sidecar->preserved);
    QVERIFY2(written.contains("\"schema\": 2"), written.constData());
    const QJsonObject before = jsonObjectOf(fixture);
    const QJsonObject after = jsonObjectOf(written);
    verifyUnknownKeysSurvive(before, after);
    if (QTest::currentTestFailed())
        return;
    QCOMPARE(compactText(after.value(u"futureField"_s)), R"([{"x":1}])"_ba);
    QCOMPARE(compactText(after.value(u"shapes"_s).toArray().at(0)),
             compactText(before.value(u"shapes"_s).toArray().at(0)));

    const ParseResult reparsed = SidecarCodec::parse(written);
    if (!reparsed.sidecar)
        QFAIL("the rewritten sidecar was rejected");
    QCOMPARE(reparsed.sidecar->preserved.schema, 2);
}

void TestSidecarCodec::everyFixtureSurvivesRewrite()
{
    // The test enumerates the fixture directory instead of naming fixtures, so
    // that a fixture added by a later tranche is covered without a test change.
    const QStringList fixtures = QDir(fixturesDir()).entryList({ u"*.json"_s }, QDir::Files);
    QVERIFY2(fixtures.size() >= 8, qPrintable(fixtures.join(u", "_s)));
    for (const QString &fixture : fixtures) {
        const QByteArray bytes = readFixture(fixture);
        const ParseResult parsed = SidecarCodec::parse(bytes);
        if (!parsed.sidecar)
            QFAIL(qPrintable(fixture + u" was rejected at "_s + parsed.errorField));
        const QByteArray written =
                serializedJson(parsed.sidecar->record, parsed.sidecar->preserved);
        const ParseResult reparsed = SidecarCodec::parse(written);
        if (!reparsed.sidecar)
            QFAIL(qPrintable(fixture + u" was rejected after a rewrite at "_s
                             + reparsed.errorField));
        QVERIFY2(reparsed.sidecar->record == parsed.sidecar->record, qPrintable(fixture));
        QCOMPARE(reparsed.sidecar->preserved.schema, parsed.sidecar->preserved.schema);
        verifyUnknownKeysSurvive(jsonObjectOf(bytes), jsonObjectOf(written));
        if (QTest::currentTestFailed())
            QFAIL(qPrintable(fixture + u" lost an unknown field"_s));
    }
}

void TestSidecarCodec::refusesRecordThatParseRejects()
{
    // Each case changes one field of a valid record to a value that parse
    // rejects, or that colorText would write as another color. serialize
    // refuses the record in every build type and names the field.
    struct Case
    {
        const char *name;
        void (*change)(CaptureRecord &record);
        SidecarParseError error;
        QString field;
    };
    const SidecarParseError invalidField = SidecarParseError::InvalidField;
    const std::array cases{
        Case{ .name = "null id",
              .change = [](CaptureRecord &r) { r.id = CaptureId(); },
              .error = invalidField,
              .field = u"id"_s },
        Case{ .name = "invalid createdAt",
              .change = [](CaptureRecord &r) { r.createdAt = QDateTime(); },
              .error = invalidField,
              .field = u"createdAt"_s },
        Case{ .name = "width 0",
              .change = [](CaptureRecord &r) { r.width = 0; },
              .error = invalidField,
              .field = u"width"_s },
        Case{ .name = "contentHash of 31 bytes",
              .change = [](CaptureRecord &r) { r.contentHash.chop(1); },
              .error = invalidField,
              .field = u"contentHash"_s },
        Case{ .name = "capture mode with origin clipboard",
              .change =
                      [](CaptureRecord &r) {
                          r.origin = Origin::Clipboard;
                          r.captureMode = CaptureMode::Region;
                      },
              .error = invalidField,
              .field = u"captureMode"_s },
        Case{ .name = "strokeWidth 0, the member default",
              .change =
                      [](CaptureRecord &r) {
                          std::get<ArrowShape>(r.annotation.shapes[0]).strokeWidth = 0;
                      },
              .error = invalidField,
              .field = u"shapes[0].strokeWidth"_s },
        Case{ .name = "coordinate NaN",
              .change =
                      [](CaptureRecord &r) {
                          std::get<ArrowShape>(r.annotation.shapes[0])
                                  .from.setX(std::numeric_limits<qreal>::quiet_NaN());
                      },
              .error = invalidField,
              .field = u"shapes[0].from"_s },
        Case{ .name = "coordinate infinite",
              .change =
                      [](CaptureRecord &r) {
                          std::get<ArrowShape>(r.annotation.shapes[0])
                                  .to.setY(std::numeric_limits<qreal>::infinity());
                      },
              .error = invalidField,
              .field = u"shapes[0].to"_s },
        Case{ .name = "shape id empty",
              .change =
                      [](CaptureRecord &r) {
                          std::get<ArrowShape>(r.annotation.shapes[0]).id.clear();
                      },
              .error = invalidField,
              .field = u"shapes[0].id"_s },
        Case{ .name = "two shapes with id s1",
              .change =
                      [](CaptureRecord &r) {
                          r.annotation.shapes.append(r.annotation.shapes.at(0));
                      },
              .error = invalidField,
              .field = u"shapes[1].id"_s },
        Case{ .name = "rect height 0",
              .change =
                      [](CaptureRecord &r) {
                          r.annotation.shapes = { RectangleShape{ .id = u"r1"_s,
                                                                  .color = QColor(1, 2, 3, 4),
                                                                  .strokeWidth = 1,
                                                                  .rect = QRectF(0, 0, 10, 0),
                                                                  .unknownFields = { } } };
                      },
              .error = invalidField,
              .field = u"shapes[0].rect"_s },
        Case{ .name = "blockSize 0, the member default",
              .change =
                      [](CaptureRecord &r) {
                          r.annotation.shapes = { PixelateShape{ .id = u"p1"_s,
                                                                 .rect = QRectF(0, 0, 10, 10),
                                                                 .unknownFields = { } } };
                      },
              .error = invalidField,
              .field = u"shapes[0].blockSize"_s },
        Case{ .name = "color not valid, the member default",
              .change =
                      [](CaptureRecord &r) {
                          r.annotation.shapes = { HighlightShape{ .id = u"h1"_s,
                                                                  .rect = QRectF(0, 0, 10, 10),
                                                                  .unknownFields = { } } };
                      },
              .error = invalidField,
              .field = u"shapes[0].color"_s },
        Case{ .name = "unsupported shape without type",
              .change =
                      [](CaptureRecord &r) {
                          r.annotation.shapes = { UnsupportedShape{
                                  .json = QJsonObject{ { u"id"_s, u"u1"_s } } } };
                      },
              .error = SidecarParseError::MissingField,
              .field = u"shapes[0].type"_s },
    };

    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-arrow.json"_s));
    if (!parsed.sidecar)
        QFAIL("the arrow fixture was rejected");
    QVERIFY(SidecarCodec::serialize(parsed.sidecar->record, parsed.sidecar->preserved).isOk());
    for (const Case &testCase : cases) {
        CaptureRecord record = parsed.sidecar->record;
        testCase.change(record);
        const SerializeResult result = SidecarCodec::serialize(record, parsed.sidecar->preserved);
        QVERIFY2(!result.isOk(), testCase.name);
        QVERIFY2(result.error == testCase.error, testCase.name);
        QVERIFY2(result.errorField == testCase.field,
                 qPrintable(QString::fromUtf8(testCase.name) + u": "_s + result.errorField));
    }
}

void TestSidecarCodec::writtenSidecarParsesForEveryAcceptedRecord()
{
    // A record whose shape colors use another color model, or whose times are
    // not in UTC, is still written, and the written sidecar parses.
    const ParseResult parsed = SidecarCodec::parse(readFixture(u"schema1-arrow.json"_s));
    if (!parsed.sidecar)
        QFAIL("the arrow fixture was rejected");
    CaptureRecord record = parsed.sidecar->record;
    std::get<ArrowShape>(record.annotation.shapes[0]).color = QColor::fromHsv(120, 255, 255);
    record.createdAt = record.createdAt.toOffsetFromUtc(-8 * 3600);
    const SerializeResult result = SidecarCodec::serialize(record, parsed.sidecar->preserved);
    if (!result.json)
        QFAIL(qPrintable(u"serialize refused the record at "_s + result.errorField));
    QVERIFY(result.errorField.isEmpty());
    const ParseResult reparsed = SidecarCodec::parse(*result.json);
    if (!reparsed.sidecar)
        QFAIL(qPrintable(u"the written sidecar was rejected at "_s + reparsed.errorField));
    QCOMPARE(reparsed.sidecar->record.createdAt, record.createdAt);
}

QTEST_GUILESS_MAIN(TestSidecarCodec)
#include "tst_SidecarCodec.moc"
