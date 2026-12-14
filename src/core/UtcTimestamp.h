// SPDX-License-Identifier: MIT
#pragma once

#include <QDateTime>
#include <QString>
#include <QStringView>

#include <optional>

namespace eidetic::core {

// formatUtcTimestamp and parseUtcTimestamp are the single authoritative
// implementation of the stored timestamp text, for example
// 2026-12-12T00:03:24.512Z. SidecarCodec stores createdAt and lastCapturedAt
// with them, and Settings stores updateCheck/lastCheckedAt with them. No other
// code formats or parses stored timestamp text. tst_UtcTimestamp fails if
// either function accepts or writes another form.

// Returns time in UTC with millisecond precision and the suffix Z. Returns an
// empty string for an invalid time.
[[nodiscard]] QString formatUtcTimestamp(const QDateTime &time);

// Returns the UTC time that text names, or std::nullopt unless text has
// exactly the form that formatUtcTimestamp writes, names a valid time, and is
// the text that formatUtcTimestamp writes for that time (24:00:00.000 is
// rejected).
// QDateTime::fromString with Qt::ISODateWithMs alone also accepts a space
// separator, a lowercase z, a numeric offset, and no zone (qdatetime.cpp,
// QDateTime::fromString, at Qt v6.12.1), so the form is checked first.
[[nodiscard]] std::optional<QDateTime> parseUtcTimestamp(QStringView text);

} // namespace eidetic::core
