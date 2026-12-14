// SPDX-License-Identifier: MIT
#include "core/UtcTimestamp.h"

#include <QRegularExpression>
#include <QTimeZone>

namespace eidetic::core {

using namespace Qt::StringLiterals;

QString formatUtcTimestamp(const QDateTime &time)
{
    return time.toUTC().toString(Qt::ISODateWithMs);
}

std::optional<QDateTime> parseUtcTimestamp(QStringView text)
{
    // anchoredPattern matches the whole text; a plain "$" would also accept a
    // final line feed. [0-9] matches ASCII digits only.
    static const QRegularExpression storedForm(QRegularExpression::anchoredPattern(
            u"[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}\\.[0-9]{3}Z"_s));
    if (!storedForm.matchView(text).hasMatch())
        return std::nullopt;
    QDateTime time = QDateTime::fromString(text, Qt::ISODateWithMs);
    if (!time.isValid() || time.timeRepresentation() != QTimeZone::UTC)
        return std::nullopt;
    // fromString reads 24:00:00.000 as midnight of the next day, which
    // formatUtcTimestamp writes differently. Only text that formatUtcTimestamp
    // writes is accepted.
    if (formatUtcTimestamp(time) != text)
        return std::nullopt;
    return time;
}

} // namespace eidetic::core
