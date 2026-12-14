// SPDX-License-Identifier: MIT
#include "core/SidecarCodec.h"

#include "core/UtcTimestamp.h"

#include <QColor>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonValue>
#include <QLatin1StringView>
#include <QPointF>
#include <QRectF>
#include <QRegularExpression>
#include <QSet>
#include <QStringView>

#include <algorithm>
#include <array>
#include <climits>
#include <cmath>
#include <optional>
#include <utility>
#include <variant>

namespace eidetic::core {

using namespace Qt::StringLiterals;

namespace {

// Sidecar keys of schema version 1 (PRD decision R04).
constexpr auto schemaKey = "schema"_L1;
constexpr auto idKey = "id"_L1;
constexpr auto createdAtKey = "createdAt"_L1;
constexpr auto lastCapturedAtKey = "lastCapturedAt"_L1;
constexpr auto widthKey = "width"_L1;
constexpr auto heightKey = "height"_L1;
constexpr auto contentHashKey = "contentHash"_L1;
constexpr auto originKey = "origin"_L1;
constexpr auto captureModeKey = "captureMode"_L1;
constexpr auto recoveredKey = "recovered"_L1;
constexpr auto tagsKey = "tags"_L1;
constexpr auto pinnedKey = "pinned"_L1;
constexpr auto noteKey = "note"_L1;
constexpr auto shapesKey = "shapes"_L1;

constexpr std::array knownTopLevelKeys{
    schemaKey, idKey,          createdAtKey, lastCapturedAtKey, widthKey,
    heightKey, contentHashKey, originKey,    captureModeKey,    recoveredKey,
    tagsKey,   pinnedKey,      noteKey,      shapesKey,
};

// Shape members of schema version 1 (tasking decision S03).
constexpr auto typeMember = "type"_L1;
constexpr auto idMember = "id"_L1;
constexpr auto colorMember = "color"_L1;
constexpr auto strokeWidthMember = "strokeWidth"_L1;
constexpr auto fromMember = "from"_L1;
constexpr auto toMember = "to"_L1;
constexpr auto rectMember = "rect"_L1;
constexpr auto blockSizeMember = "blockSize"_L1;

constexpr auto arrowType = "arrow"_L1;
constexpr auto rectangleType = "rectangle"_L1;
constexpr auto highlightType = "highlight"_L1;
constexpr auto pixelateType = "pixelate"_L1;

constexpr auto eideticOrigin = "eidetic"_L1;
constexpr auto clipboardOrigin = "clipboard"_L1;

constexpr auto regionMode = "region"_L1;
constexpr auto windowMode = "window"_L1;
constexpr auto fullscreenMode = "fullscreen"_L1;

constexpr auto contentHashPrefix = "sha256:"_L1;

struct Failure
{
    SidecarParseError error = SidecarParseError::None;
    QString field;
};

// An empty Outcome means that the step succeeded.
using Outcome = std::optional<Failure>;

Outcome missing(const QString &field)
{
    return Failure{ .error = SidecarParseError::MissingField, .field = field };
}

Outcome invalid(const QString &field)
{
    return Failure{ .error = SidecarParseError::InvalidField, .field = field };
}

QString memberPath(const QString &parent, QLatin1StringView member)
{
    return parent + u'.' + member;
}

QString elementPath(QLatin1StringView array, qsizetype index)
{
    return QString(array) + u'[' + QString::number(index) + u']';
}

// Returns the integral value of a JSON number in [minimum, INT_MAX], or
// std::nullopt. A string, a fraction, and an out-of-range number are rejected.
std::optional<int> integralValue(const QJsonValue &value, int minimum)
{
    if (!value.isDouble())
        return std::nullopt;
    const double number = value.toDouble();
    if (!std::isfinite(number) || std::trunc(number) != number || number < minimum
        || number > INT_MAX)
        return std::nullopt;
    return static_cast<int>(number);
}

std::optional<double> finiteNumber(const QJsonValue &value)
{
    if (!value.isDouble())
        return std::nullopt;
    const double number = value.toDouble();
    if (!std::isfinite(number))
        return std::nullopt;
    return number;
}

// Returns the numbers of an array of exactly count finite numbers.
std::optional<QList<double>> finiteNumbers(const QJsonValue &value, qsizetype count)
{
    if (!value.isArray())
        return std::nullopt;
    const QJsonArray array = value.toArray();
    if (array.size() != count)
        return std::nullopt;
    QList<double> numbers;
    numbers.reserve(count);
    for (const auto &element : array) {
        const std::optional<double> number = finiteNumber(element);
        if (!number)
            return std::nullopt;
        numbers.append(*number);
    }
    return numbers;
}

// Reads #RRGGBBAA. QColor::fromString is not used, because Qt reads
// eight-digit color text as #AARRGGBB (qcolor.cpp, HexArgb, at Qt v6.12.1).
std::optional<QColor> readColor(const QJsonValue &value)
{
    static const QRegularExpression colorForm(
            QRegularExpression::anchoredPattern(u"#[0-9A-Fa-f]{8}"_s));
    if (!value.isString())
        return std::nullopt;
    const QString text = value.toString();
    if (!colorForm.matchView(text).hasMatch())
        return std::nullopt;
    const auto channel = [&text](qsizetype index) {
        return static_cast<int>(QStringView(text).sliced(1 + (2 * index), 2).toUInt(nullptr, 16));
    };
    return QColor(channel(0), channel(1), channel(2), channel(3));
}

// Writes #RRGGBBAA with uppercase digits. QColor::name is not used; see
// readColor.
QString colorText(const QColor &color)
{
    return QString::asprintf("#%02X%02X%02X%02X", color.red(), color.green(), color.blue(),
                             color.alpha());
}

std::optional<QByteArray> readContentHash(const QJsonValue &value)
{
    static const QRegularExpression hashForm(
            QRegularExpression::anchoredPattern(u"sha256:[0-9A-Fa-f]{64}"_s));
    if (!value.isString())
        return std::nullopt;
    const QString text = value.toString();
    if (!hashForm.matchView(text).hasMatch())
        return std::nullopt;
    return QByteArray::fromHex(text.sliced(contentHashPrefix.size()).toLatin1());
}

std::optional<Origin> readOrigin(const QJsonValue &value)
{
    if (!value.isString())
        return std::nullopt;
    const QString text = value.toString();
    if (text == eideticOrigin)
        return Origin::Eidetic;
    if (text == clipboardOrigin)
        return Origin::Clipboard;
    return std::nullopt;
}

QLatin1StringView originText(Origin origin)
{
    switch (origin) {
    case Origin::Eidetic:
        return eideticOrigin;
    case Origin::Clipboard:
        return clipboardOrigin;
    }
    Q_UNREACHABLE_RETURN(eideticOrigin);
}

// The outer optional is empty when the value is invalid; the inner optional
// is empty for JSON null.
std::optional<std::optional<CaptureMode>> readCaptureMode(const QJsonValue &value)
{
    using Result = std::optional<std::optional<CaptureMode>>;
    if (value.isNull())
        return Result(std::in_place);
    if (!value.isString())
        return std::nullopt;
    const QString text = value.toString();
    if (text == regionMode)
        return Result(std::in_place, CaptureMode::Region);
    if (text == windowMode)
        return Result(std::in_place, CaptureMode::Window);
    if (text == fullscreenMode)
        return Result(std::in_place, CaptureMode::Fullscreen);
    return std::nullopt;
}

QLatin1StringView captureModeText(CaptureMode mode)
{
    switch (mode) {
    case CaptureMode::Region:
        return regionMode;
    case CaptureMode::Window:
        return windowMode;
    case CaptureMode::Fullscreen:
        return fullscreenMode;
    }
    Q_UNREACHABLE_RETURN(regionMode);
}

// Reads the members of one known shape object. Members that the shape type
// defines are removed from members as they are read, so that members holds the
// unknown members afterwards.
class ShapeMembers
{
public:
    ShapeMembers(QJsonObject members, QString path)
        : m_members(std::move(members)), m_path(std::move(path))
    {
        m_members.remove(typeMember);
    }

    // Removes and returns member name, or returns std::nullopt after
    // recording a MissingField failure.
    std::optional<QJsonValue> take(QLatin1StringView name)
    {
        if (!m_members.contains(name)) {
            m_failure = missing(memberPath(m_path, name));
            return std::nullopt;
        }
        return m_members.take(name);
    }

    void fail(QLatin1StringView name) { m_failure = invalid(memberPath(m_path, name)); }

    std::optional<QString> readId()
    {
        const std::optional<QJsonValue> value = take(idMember);
        if (!value)
            return std::nullopt;
        if (!value->isString() || value->toString().isEmpty()) {
            fail(idMember);
            return std::nullopt;
        }
        return value->toString();
    }

    std::optional<QColor> readColorMember()
    {
        const std::optional<QJsonValue> value = take(colorMember);
        if (!value)
            return std::nullopt;
        std::optional<QColor> color = readColor(*value);
        if (!color)
            fail(colorMember);
        return color;
    }

    std::optional<qreal> readStrokeWidth()
    {
        const std::optional<QJsonValue> value = take(strokeWidthMember);
        if (!value)
            return std::nullopt;
        const std::optional<double> width = finiteNumber(*value);
        if (!width || *width <= 0) {
            fail(strokeWidthMember);
            return std::nullopt;
        }
        return width;
    }

    std::optional<QPointF> readPoint(QLatin1StringView name)
    {
        const std::optional<QJsonValue> value = take(name);
        if (!value)
            return std::nullopt;
        const std::optional<QList<double>> numbers = finiteNumbers(*value, 2);
        if (!numbers) {
            fail(name);
            return std::nullopt;
        }
        return QPointF(numbers->at(0), numbers->at(1));
    }

    std::optional<QRectF> readRect()
    {
        const std::optional<QJsonValue> value = take(rectMember);
        if (!value)
            return std::nullopt;
        const std::optional<QList<double>> numbers = finiteNumbers(*value, 4);
        if (!numbers || numbers->at(2) <= 0 || numbers->at(3) <= 0) {
            fail(rectMember);
            return std::nullopt;
        }
        return QRectF(numbers->at(0), numbers->at(1), numbers->at(2), numbers->at(3));
    }

    // Accepts any integral block size from 1: a stored block size below the
    // floor of 10 is kept, because Flattener enforces the floor (TD05).
    std::optional<int> readBlockSize()
    {
        const std::optional<QJsonValue> value = take(blockSizeMember);
        if (!value)
            return std::nullopt;
        std::optional<int> blockSize = integralValue(*value, 1);
        if (!blockSize)
            fail(blockSizeMember);
        return blockSize;
    }

    [[nodiscard]] const QJsonObject &unknownMembers() const { return m_members; }
    [[nodiscard]] const Outcome &failure() const { return m_failure; }

private:
    QJsonObject m_members;
    QString m_path;
    Outcome m_failure;
};

// Each reader below reads one known shape type in S03 member order, so that
// the first failure names the first failing member in that order. A reader
// returns std::nullopt after members records the failure.
std::optional<Shape> readArrow(ShapeMembers &members)
{
    const std::optional<QString> id = members.readId();
    if (!id)
        return std::nullopt;
    const std::optional<QColor> color = members.readColorMember();
    if (!color)
        return std::nullopt;
    const std::optional<qreal> strokeWidth = members.readStrokeWidth();
    if (!strokeWidth)
        return std::nullopt;
    const std::optional<QPointF> from = members.readPoint(fromMember);
    if (!from)
        return std::nullopt;
    const std::optional<QPointF> to = members.readPoint(toMember);
    if (!to)
        return std::nullopt;
    return ArrowShape{ .id = *id,
                       .color = *color,
                       .strokeWidth = *strokeWidth,
                       .from = *from,
                       .to = *to,
                       .unknownFields = members.unknownMembers() };
}

std::optional<Shape> readRectangle(ShapeMembers &members)
{
    const std::optional<QString> id = members.readId();
    if (!id)
        return std::nullopt;
    const std::optional<QColor> color = members.readColorMember();
    if (!color)
        return std::nullopt;
    const std::optional<qreal> strokeWidth = members.readStrokeWidth();
    if (!strokeWidth)
        return std::nullopt;
    const std::optional<QRectF> rect = members.readRect();
    if (!rect)
        return std::nullopt;
    return RectangleShape{ .id = *id,
                           .color = *color,
                           .strokeWidth = *strokeWidth,
                           .rect = *rect,
                           .unknownFields = members.unknownMembers() };
}

std::optional<Shape> readHighlight(ShapeMembers &members)
{
    const std::optional<QString> id = members.readId();
    if (!id)
        return std::nullopt;
    const std::optional<QColor> color = members.readColorMember();
    if (!color)
        return std::nullopt;
    const std::optional<QRectF> rect = members.readRect();
    if (!rect)
        return std::nullopt;
    return HighlightShape{
        .id = *id, .color = *color, .rect = *rect, .unknownFields = members.unknownMembers()
    };
}

std::optional<Shape> readPixelate(ShapeMembers &members)
{
    const std::optional<QString> id = members.readId();
    if (!id)
        return std::nullopt;
    const std::optional<QRectF> rect = members.readRect();
    if (!rect)
        return std::nullopt;
    const std::optional<int> blockSize = members.readBlockSize();
    if (!blockSize)
        return std::nullopt;
    return PixelateShape{
        .id = *id, .rect = *rect, .blockSize = *blockSize, .unknownFields = members.unknownMembers()
    };
}

// Reads one known shape of type type. Returns the shape, or std::nullopt with
// failure set.
std::optional<Shape> readKnownShape(QLatin1StringView type, const QJsonObject &object,
                                    const QString &path, Outcome &failure)
{
    ShapeMembers members(object, path);
    std::optional<Shape> shape;
    if (type == arrowType)
        shape = readArrow(members);
    else if (type == rectangleType)
        shape = readRectangle(members);
    else if (type == highlightType)
        shape = readHighlight(members);
    else
        shape = readPixelate(members);
    if (!shape)
        failure = members.failure();
    return shape;
}

QString knownShapeId(const Shape &shape)
{
    return std::visit(
            [](const auto &alternative) -> QString {
                using T = std::decay_t<decltype(alternative)>;
                if constexpr (std::is_same_v<T, UnsupportedShape>)
                    return { };
                else
                    return alternative.id;
            },
            shape);
}

Outcome readShapes(const QJsonValue &value, Annotation &annotation)
{
    if (!value.isArray())
        return invalid(QString(shapesKey));
    const QJsonArray array = value.toArray();
    QSet<QString> knownIds;
    for (qsizetype i = 0; i < array.size(); ++i) {
        const QString path = elementPath(shapesKey, i);
        if (!array.at(i).isObject())
            return invalid(path);
        const QJsonObject object = array.at(i).toObject();
        if (!object.contains(typeMember))
            return missing(memberPath(path, typeMember));
        const QJsonValue typeValue = object.value(typeMember);
        if (!typeValue.isString())
            return invalid(memberPath(path, typeMember));
        const QString type = typeValue.toString();
        QLatin1StringView knownType;
        for (const QLatin1StringView candidate :
             { arrowType, rectangleType, highlightType, pixelateType }) {
            if (type == candidate)
                knownType = candidate;
        }
        if (knownType.isEmpty()) {
            annotation.shapes.append(UnsupportedShape{ .json = object });
            continue;
        }
        Outcome failure;
        std::optional<Shape> shape = readKnownShape(knownType, object, path, failure);
        if (!shape)
            return failure;
        const QString id = knownShapeId(*shape);
        if (knownIds.contains(id))
            return invalid(memberPath(path, idMember));
        knownIds.insert(id);
        annotation.shapes.append(*std::move(shape));
    }
    return std::nullopt;
}

Outcome readTags(const QJsonValue &value, QStringList &tags)
{
    if (!value.isArray())
        return invalid(QString(tagsKey));
    const QJsonArray array = value.toArray();
    for (qsizetype i = 0; i < array.size(); ++i) {
        if (!array.at(i).isString())
            return invalid(elementPath(tagsKey, i));
        // Tags are kept as written; CaptureStore::setTags normalizes them
        // (Tranche 3).
        tags.append(array.at(i).toString());
    }
    return std::nullopt;
}

// Reads the known keys in R04 order into record. The first failure ends the
// read.
Outcome readKnownKeys(const QJsonObject &object, CaptureRecord &record)
{
    const auto require = [&object](QLatin1StringView key) -> std::optional<QJsonValue> {
        if (!object.contains(key))
            return std::nullopt;
        return object.value(key);
    };
    const auto timestamp = [](const QJsonValue &value) -> std::optional<QDateTime> {
        if (!value.isString())
            return std::nullopt;
        return parseUtcTimestamp(value.toString());
    };

    const std::optional<QJsonValue> id = require(idKey);
    if (!id)
        return missing(QString(idKey));
    const std::optional<CaptureId> captureId =
            id->isString() ? CaptureId::parse(id->toString()) : std::nullopt;
    if (!captureId)
        return invalid(QString(idKey));
    record.id = *captureId;

    for (const auto &[key, member] :
         { std::pair{ createdAtKey, &CaptureRecord::createdAt },
           std::pair{ lastCapturedAtKey, &CaptureRecord::lastCapturedAt } }) {
        const std::optional<QJsonValue> value = require(key);
        if (!value)
            return missing(QString(key));
        const std::optional<QDateTime> time = timestamp(*value);
        if (!time)
            return invalid(QString(key));
        record.*member = *time;
    }

    for (const auto &[key, member] : { std::pair{ widthKey, &CaptureRecord::width },
                                       std::pair{ heightKey, &CaptureRecord::height } }) {
        const std::optional<QJsonValue> value = require(key);
        if (!value)
            return missing(QString(key));
        const std::optional<int> size = integralValue(*value, 1);
        if (!size)
            return invalid(QString(key));
        record.*member = *size;
    }

    const std::optional<QJsonValue> contentHash = require(contentHashKey);
    if (!contentHash)
        return missing(QString(contentHashKey));
    const std::optional<QByteArray> digest = readContentHash(*contentHash);
    if (!digest)
        return invalid(QString(contentHashKey));
    record.contentHash = *digest;

    const std::optional<QJsonValue> origin = require(originKey);
    if (!origin)
        return missing(QString(originKey));
    const std::optional<Origin> originValue = readOrigin(*origin);
    if (!originValue)
        return invalid(QString(originKey));
    record.origin = *originValue;

    const std::optional<QJsonValue> captureMode = require(captureModeKey);
    if (!captureMode)
        return missing(QString(captureModeKey));
    const std::optional<std::optional<CaptureMode>> mode = readCaptureMode(*captureMode);
    if (!mode || (record.origin == Origin::Clipboard && mode->has_value()))
        return invalid(QString(captureModeKey));
    record.captureMode = *mode;

    const std::optional<QJsonValue> recovered = require(recoveredKey);
    if (!recovered)
        return missing(QString(recoveredKey));
    if (!recovered->isBool())
        return invalid(QString(recoveredKey));
    record.recovered = recovered->toBool();

    const std::optional<QJsonValue> tags = require(tagsKey);
    if (!tags)
        return missing(QString(tagsKey));
    if (Outcome failure = readTags(*tags, record.tags))
        return failure;

    const std::optional<QJsonValue> pinned = require(pinnedKey);
    if (!pinned)
        return missing(QString(pinnedKey));
    if (!pinned->isBool())
        return invalid(QString(pinnedKey));
    record.pinned = pinned->toBool();

    const std::optional<QJsonValue> note = require(noteKey);
    if (!note)
        return missing(QString(noteKey));
    if (!note->isString())
        return invalid(QString(noteKey));
    record.note = note->toString();

    const std::optional<QJsonValue> shapes = require(shapesKey);
    if (!shapes)
        return missing(QString(shapesKey));
    return readShapes(*shapes, record.annotation);
}

// The forward-migration dispatch. Each case migrates a sidecar of one schema
// version to the next. Schema 1 is the first and current schema, so its case
// is the identity step. A schema above SidecarCodec::currentSchema comes from
// a newer build: it takes no step, and its known fields are read by the
// schema 1 rules (TD07). No case exists for a version that no build writes.
QJsonObject migrateForward(int schema, QJsonObject object)
{
    switch (schema) {
    case 1:
        break;
    default:
        // clang-tidy bugprone-switch-missing-default-case requires this label;
        // it holds no migration step.
        Q_ASSERT(schema > SidecarCodec::currentSchema);
        break;
    }
    return object;
}

ParseResult failed(SidecarParseError error, const QString &field, const QString &detail = { })
{
    return ParseResult{
        .error = error, .errorField = field, .errorDetail = detail, .sidecar = { }
    };
}

// Returns the path of the first shape whose color is not valid. parse cannot
// see such a color: colorText writes it as some valid color.
std::optional<QString> invalidColorPath(const Annotation &annotation)
{
    for (qsizetype i = 0; i < annotation.shapes.size(); ++i) {
        const bool colorIsValid = std::visit(
                [](const auto &alternative) -> bool {
                    if constexpr (requires { alternative.color; })
                        return alternative.color.isValid();
                    else
                        return true;
                },
                annotation.shapes.at(i));
        if (!colorIsValid)
            return memberPath(elementPath(shapesKey, i), colorMember);
    }
    return std::nullopt;
}

QJsonArray pointArray(const QPointF &point)
{
    return QJsonArray{ point.x(), point.y() };
}

QJsonArray rectArray(const QRectF &rect)
{
    return QJsonArray{ rect.x(), rect.y(), rect.width(), rect.height() };
}

QJsonObject shapeObject(const Shape &shape)
{
    return std::visit(
            [](const auto &alternative) -> QJsonObject {
                using T = std::decay_t<decltype(alternative)>;
                if constexpr (std::is_same_v<T, UnsupportedShape>) {
                    return alternative.json;
                } else {
                    QJsonObject object = alternative.unknownFields;
                    object.insert(idMember, alternative.id);
                    if constexpr (std::is_same_v<T, ArrowShape>) {
                        object.insert(typeMember, arrowType);
                        object.insert(colorMember, colorText(alternative.color));
                        object.insert(strokeWidthMember, alternative.strokeWidth);
                        object.insert(fromMember, pointArray(alternative.from));
                        object.insert(toMember, pointArray(alternative.to));
                    } else if constexpr (std::is_same_v<T, RectangleShape>) {
                        object.insert(typeMember, rectangleType);
                        object.insert(colorMember, colorText(alternative.color));
                        object.insert(strokeWidthMember, alternative.strokeWidth);
                        object.insert(rectMember, rectArray(alternative.rect));
                    } else if constexpr (std::is_same_v<T, HighlightShape>) {
                        object.insert(typeMember, highlightType);
                        object.insert(colorMember, colorText(alternative.color));
                        object.insert(rectMember, rectArray(alternative.rect));
                    } else {
                        static_assert(std::is_same_v<T, PixelateShape>);
                        object.insert(typeMember, pixelateType);
                        object.insert(rectMember, rectArray(alternative.rect));
                        object.insert(blockSizeMember, alternative.blockSize);
                    }
                    return object;
                }
            },
            shape);
}

} // namespace

bool ParseResult::isOk() const
{
    return sidecar.has_value();
}

bool SerializeResult::isOk() const
{
    return json.has_value();
}

ParseResult SidecarCodec::parse(const QByteArray &json)
{
    QJsonParseError parseError{ };
    const QJsonDocument document = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError)
        return failed(SidecarParseError::NotJson, { },
                      parseError.errorString() + u" at offset "_s
                              + QString::number(parseError.offset));
    if (!document.isObject())
        return failed(SidecarParseError::NotObject, { });
    QJsonObject object = document.object();

    if (!object.contains(schemaKey))
        return failed(SidecarParseError::MissingField, QString(schemaKey));
    const std::optional<int> schema = integralValue(object.value(schemaKey), 1);
    if (!schema)
        return failed(SidecarParseError::UnsupportedSchema, QString(schemaKey));
    object = migrateForward(*schema, std::move(object));

    ParsedSidecar sidecar;
    sidecar.preserved.schema = *schema;
    if (const Outcome failure = readKnownKeys(object, sidecar.record))
        return failed(failure->error, failure->field);

    QJsonObject unknownFields = object;
    for (const QLatin1StringView key : knownTopLevelKeys)
        unknownFields.remove(key);
    sidecar.preserved.unknownFields = std::move(unknownFields);
    return ParseResult{ .error = SidecarParseError::None,
                        .errorField = { },
                        .errorDetail = { },
                        .sidecar = std::move(sidecar) };
}

SerializeResult SidecarCodec::serialize(const CaptureRecord &record,
                                        const PreservedFields &preserved)
{
    if (std::optional<QString> path = invalidColorPath(record.annotation)) {
        return SerializeResult{ .error = SidecarParseError::InvalidField,
                                .errorField = *std::move(path),
                                .json = { } };
    }

    // A known key replaces an unknown entry of the same name.
    QJsonObject object = preserved.unknownFields;
    object.insert(schemaKey, std::max(preserved.schema, currentSchema));
    object.insert(idKey, record.id.toString());
    object.insert(createdAtKey, formatUtcTimestamp(record.createdAt));
    object.insert(lastCapturedAtKey, formatUtcTimestamp(record.lastCapturedAt));
    object.insert(widthKey, record.width);
    object.insert(heightKey, record.height);
    object.insert(contentHashKey,
                  QString(contentHashPrefix) + QString::fromLatin1(record.contentHash.toHex()));
    object.insert(originKey, originText(record.origin));
    object.insert(captureModeKey,
                  record.captureMode ? QJsonValue(captureModeText(*record.captureMode))
                                     : QJsonValue(QJsonValue::Null));
    object.insert(recoveredKey, record.recovered);
    object.insert(tagsKey, QJsonArray::fromStringList(record.tags));
    object.insert(pinnedKey, record.pinned);
    object.insert(noteKey, record.note);
    QJsonArray shapes;
    for (const Shape &shape : record.annotation.shapes)
        shapes.append(shapeObject(shape));
    object.insert(shapesKey, shapes);
    QByteArray json = QJsonDocument(object).toJson(QJsonDocument::Indented);

    // parse holds the validation rules of the schema. Checking the output with
    // parse keeps those rules in one place: a rule added to parse also
    // constrains serialize.
    const ParseResult check = parse(json);
    if (!check.isOk())
        return SerializeResult{ .error = check.error, .errorField = check.errorField, .json = { } };
    return SerializeResult{ .error = SidecarParseError::None,
                            .errorField = { },
                            .json = std::move(json) };
}

} // namespace eidetic::core
