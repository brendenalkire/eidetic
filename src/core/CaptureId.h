// SPDX-License-Identifier: MIT
#pragma once

#include <QDateTime>
#include <QString>
#include <QStringView>

#include <compare>
#include <cstddef>
#include <optional>

class QRandomGenerator;

namespace eidetic::core {

// CaptureId is the single authoritative implementation of the capture ID form
// (PRD decision R02): the UTC creation time as yyyyMMdd'T'HHmmss'Z', a hyphen,
// and six lowercase hexadecimal digits, for example 20261212T000324Z-7f3a9c.
// SidecarCodec reads and writes capture IDs only through CaptureId; no other
// code formats, parses, or orders capture IDs. CaptureId reads no clock and no
// file system. tst_CaptureId fails if the form, the parse rules, or the order
// change.
class CaptureId
{
public:
    // Creates a null capture ID. generate and parse never return one.
    CaptureId() = default;

    // Formats createdAt in UTC, followed by a suffix that random draws from
    // [0, 2^24). The caller reads its clock once and passes the same instant
    // to the sidecar's createdAt. An invalid createdAt is a programmer error.
    [[nodiscard]] static CaptureId generate(const QDateTime &createdAt, QRandomGenerator &random);

    // Accepts only the exact 23-character form with a valid calendar date and
    // time. Uppercase hexadecimal digits are rejected, so that each capture ID
    // has one spelling on a case-insensitive file system.
    [[nodiscard]] static std::optional<CaptureId> parse(QStringView text);

    [[nodiscard]] bool isNull() const;
    [[nodiscard]] QString toString() const;

    // Returns the UTC time encoded in the capture ID, to the second, or an
    // invalid QDateTime for a null capture ID.
    [[nodiscard]] QDateTime creationTime() const;

    // The text order equals the creation-time order at one-second resolution;
    // capture IDs created in the same second are ordered by their suffix.
    friend bool operator==(const CaptureId &lhs, const CaptureId &rhs) = default;
    friend std::strong_ordering operator<=>(const CaptureId &lhs, const CaptureId &rhs) = default;

private:
    explicit CaptureId(QString text);

    QString m_text;
};

[[nodiscard]] size_t qHash(const CaptureId &id, size_t seed = 0) noexcept;

} // namespace eidetic::core
