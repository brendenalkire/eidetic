// SPDX-License-Identifier: MIT
#include "core/CaptureId.h"

#include <QDate>
#include <QHashFunctions>
#include <QRandomGenerator>
#include <QTime>
#include <QTimeZone>

#include <utility>

namespace eidetic::core {

using namespace Qt::StringLiterals;

namespace {

constexpr qsizetype textLength = 23;
constexpr qsizetype timeSeparatorIndex = 8;
constexpr qsizetype zoneIndex = 15;
constexpr qsizetype suffixSeparatorIndex = 16;
constexpr qsizetype suffixIndex = 17;
constexpr int suffixDigits = 6;
constexpr quint32 suffixLimit = 0x01000000; // 2^24

bool isAsciiDigit(QChar c)
{
    return c >= u'0' && c <= u'9';
}

bool isLowercaseHexDigit(QChar c)
{
    return isAsciiDigit(c) || (c >= u'a' && c <= u'f');
}

bool hasDigitsOnly(QStringView text)
{
    for (const QChar c : text) {
        if (!isAsciiDigit(c))
            return false;
    }
    return true;
}

int decimalValue(QStringView digits)
{
    return digits.toInt(nullptr, 10);
}

QDate dateOf(QStringView text)
{
    return { decimalValue(text.sliced(0, 4)), decimalValue(text.sliced(4, 2)),
             decimalValue(text.sliced(6, 2)) };
}

QTime timeOf(QStringView text)
{
    return { decimalValue(text.sliced(9, 2)), decimalValue(text.sliced(11, 2)),
             decimalValue(text.sliced(13, 2)) };
}

} // namespace

CaptureId::CaptureId(QString text) : m_text(std::move(text)) { }

CaptureId CaptureId::generate(const QDateTime &createdAt, QRandomGenerator &random)
{
    Q_ASSERT(createdAt.isValid());
    const quint32 suffix = random.bounded(suffixLimit);
    QString text = createdAt.toUTC().toString(u"yyyyMMdd'T'HHmmss'Z'"_s) + u'-'
            + QString::number(suffix, 16).rightJustified(suffixDigits, u'0');
    Q_ASSERT(text.size() == textLength);
    return CaptureId(std::move(text));
}

std::optional<CaptureId> CaptureId::parse(QStringView text)
{
    if (text.size() != textLength)
        return std::nullopt;
    if (text[timeSeparatorIndex] != u'T' || text[zoneIndex] != u'Z'
        || text[suffixSeparatorIndex] != u'-')
        return std::nullopt;
    if (!hasDigitsOnly(text.sliced(0, timeSeparatorIndex))
        || !hasDigitsOnly(text.sliced(timeSeparatorIndex + 1, zoneIndex - timeSeparatorIndex - 1)))
        return std::nullopt;
    for (const QChar c : text.sliced(suffixIndex)) {
        if (!isLowercaseHexDigit(c))
            return std::nullopt;
    }
    if (!dateOf(text).isValid() || !timeOf(text).isValid())
        return std::nullopt;
    return CaptureId(text.toString());
}

bool CaptureId::isNull() const
{
    return m_text.isEmpty();
}

QString CaptureId::toString() const
{
    return m_text;
}

QDateTime CaptureId::creationTime() const
{
    if (isNull())
        return { };
    return { dateOf(m_text), timeOf(m_text), QTimeZone::UTC };
}

size_t qHash(const CaptureId &id, size_t seed) noexcept
{
    return qHash(id.toString(), seed);
}

} // namespace eidetic::core
