// SPDX-License-Identifier: MIT
#pragma once

#include "core/CaptureRecord.h"

#include <QByteArray>
#include <QJsonObject>
#include <QString>

#include <cstdint>
#include <optional>

namespace eidetic::core {

enum class SidecarParseError : std::uint8_t {
    None,
    NotJson,
    NotObject,
    MissingField,
    InvalidField,
    UnsupportedSchema,
};

struct PreservedFields;
struct ParseResult;
struct SerializeResult;

// SidecarCodec is the sole reader and writer of the sidecar JSON schema,
// including migration (PRD module map). It parses and writes sidecar schema
// version 1 (PRD decision R04) and is the only code that parses or writes
// sidecar JSON. CaptureStore (Tranche 3) reads a sidecar with parse, changes
// one field of the CaptureRecord, and writes it back with serialize and the
// same PreservedFields; no other code reads or writes sidecar JSON.
//
// It keeps every top-level field and shape type that it does not know, and
// every unknown member of a known shape. It never lowers the schema value of
// a sidecar written by a newer build (TD07). Malformed input is a ParseResult
// error. It performs no file input or output and no logging; it does not
// normalize tags, compute the content hash, enforce the block-size floor, or
// decide recovered. tst_SidecarCodec fails if any of these rules changes.
//
// Preservation guarantee (tasking decision K13): the compact JSON text of each
// preserved value after a rewrite equals the compact JSON text of the value
// that Qt parsed. Qt keeps an integer exactly when it fits in qint64 and reads
// any other number as a double (qjsonparser.cpp, parseNumber, at Qt v6.12.1).
class SidecarCodec
{
public:
    SidecarCodec() = delete;

    static constexpr int currentSchema = 1;

    [[nodiscard]] static ParseResult parse(const QByteArray &json);

    // Writes indented JSON with LF line endings. serialize returns only JSON
    // that parse accepts, so that no capture receives a sidecar that a later
    // read rejects: it parses its own output and reports parse's error
    // instead of returning that output. A record with a null id, an invalid
    // timestamp, a contentHash that is not 32 bytes, a width or height below
    // 1, a capture mode on a capture with origin clipboard, or a shape that
    // parse would reject is therefore refused in every build type. A shape
    // color that is not valid is refused as well, because it would be written
    // as some other color.
    [[nodiscard]] static SerializeResult serialize(const CaptureRecord &record,
                                                   const PreservedFields &preserved);
};

// The parts of a sidecar that CaptureRecord does not hold: the schema value
// and the top-level fields that this build does not know. A
// default-constructed PreservedFields is the argument for a new capture.
struct PreservedFields
{
    int schema = SidecarCodec::currentSchema;
    QJsonObject unknownFields;

    friend bool operator==(const PreservedFields &lhs, const PreservedFields &rhs) = default;
};

struct ParsedSidecar
{
    CaptureRecord record;
    PreservedFields preserved;
};

// sidecar has a value if and only if error is SidecarParseError::None.
// errorField names the key or path of the first failure, for example
// shapes[2].color.
struct ParseResult
{
    SidecarParseError error = SidecarParseError::None;
    QString errorField;
    QString errorDetail;
    std::optional<ParsedSidecar> sidecar;

    // Returns true when sidecar has a value.
    [[nodiscard]] bool isOk() const;
};

// json has a value if and only if error is SidecarParseError::None. error and
// errorField are what parse reports for the JSON that serialize refused to
// return, or InvalidField and the color's path for a shape color that is not
// valid.
struct SerializeResult
{
    SidecarParseError error = SidecarParseError::None;
    QString errorField;
    std::optional<QByteArray> json;

    // Returns true when json has a value.
    [[nodiscard]] bool isOk() const;
};

} // namespace eidetic::core
