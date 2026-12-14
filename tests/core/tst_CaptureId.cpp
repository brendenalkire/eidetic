// SPDX-License-Identifier: MIT
#include "core/CaptureId.h"

#include <QDate>
#include <QDateTime>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSet>
#include <QTest>
#include <QTime>
#include <QTimeZone>

using namespace Qt::StringLiterals;
using eidetic::core::CaptureId;

// Expected values are literals from PRD decision R02 and tasking decision K05.
class TestCaptureId : public QObject
{
    Q_OBJECT

private slots:
    void generatesUtcFormWithSixHexDigits();
    void generatesSuffixInRangeForSeveralSeeds();
    void generatesSameIdFromSameSeed();
    void parsesCanonicalId();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void rejectsNonCanonicalIds_data();
    void rejectsNonCanonicalIds();
    void ordersByCreationTime();
    void ordersSameSecondBySuffix();
    void reportsCreationTime();
    void defaultIdIsNull();
    void hashesEqualIdsEqually();
};

void TestCaptureId::generatesUtcFormWithSixHexDigits()
{
    // 2026-12-11T16:03:24.512 at UTC-8 is 2026-12-12T00:03:24.512 UTC.
    const QDateTime createdAt(QDate(2026, 12, 11), QTime(16, 3, 24, 512),
                              QTimeZone::fromSecondsAheadOfUtc(-8 * 3600));
    QRandomGenerator random(42);
    const QString text = CaptureId::generate(createdAt, random).toString();
    QCOMPARE(text.size(), 23);
    QVERIFY2(text.startsWith(u"20261212T000324Z-"_s), qPrintable(text));
    static const QRegularExpression suffixForm(u"^[0-9a-f]{6}$"_s);
    QVERIFY2(suffixForm.match(text.sliced(17)).hasMatch(), qPrintable(text));
    QVERIFY(CaptureId::parse(text).has_value());
}

void TestCaptureId::generatesSuffixInRangeForSeveralSeeds()
{
    const QDateTime createdAt(QDate(2026, 12, 12), QTime(0, 3, 24), QTimeZone::UTC);
    static const QRegularExpression idForm(u"^20261212T000324Z-[0-9a-f]{6}$"_s);
    for (const quint32 seed : { 0u, 1u, 7u, 42u, 1000u, 4294967295u }) {
        QRandomGenerator random(seed);
        for (int i = 0; i < 100; ++i) {
            const QString text = CaptureId::generate(createdAt, random).toString();
            QVERIFY2(idForm.match(text).hasMatch(), qPrintable(text));
            bool ok = false;
            const uint suffix = text.sliced(17).toUInt(&ok, 16);
            QVERIFY(ok);
            QVERIFY(suffix < 0x1000000u);
        }
    }
}

void TestCaptureId::generatesSameIdFromSameSeed()
{
    const QDateTime createdAt(QDate(2026, 12, 12), QTime(0, 3, 24, 512), QTimeZone::UTC);
    QRandomGenerator first(42);
    QRandomGenerator second(42);
    QCOMPARE(CaptureId::generate(createdAt, first), CaptureId::generate(createdAt, second));
}

void TestCaptureId::parsesCanonicalId()
{
    const std::optional<CaptureId> id = CaptureId::parse(u"20261212T000324Z-7f3a9c");
    if (!id)
        QFAIL("the canonical capture ID was rejected");
    QVERIFY(!id->isNull());
    QCOMPARE(id->toString(), u"20261212T000324Z-7f3a9c"_s);
}

void TestCaptureId::rejectsNonCanonicalIds_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("empty") << QString();
    QTest::newRow("uppercase digit") << u"20261212T000324Z-7F3a9c"_s;
    QTest::newRow("22 characters") << u"20261212T000324Z-7f3a9"_s;
    QTest::newRow("24 characters") << u"20261212T000324Z-7f3a9c0"_s;
    QTest::newRow("month 13") << u"20261312T000324Z-7f3a9c"_s;
    QTest::newRow("February 30") << u"20260230T000324Z-7f3a9c"_s;
    QTest::newRow("hour 24") << u"20261212T240000Z-7f3a9c"_s;
    QTest::newRow("second 60") << u"20261212T000360Z-7f3a9c"_s;
    QTest::newRow("missing Z") << u"20261212T0003240-7f3a9c"_s;
    QTest::newRow("lowercase z") << u"20261212T000324z-7f3a9c"_s;
    QTest::newRow("space") << u"20261212T000324Z 7f3a9c"_s;
    QTest::newRow("non-ASCII digit") << u"2026121٢T000324Z-7f3a9c"_s;
    QTest::newRow("hexadecimal letter in time") << u"20261212T00032aZ-7f3a9c"_s;
}

void TestCaptureId::rejectsNonCanonicalIds()
{
    QFETCH(QString, text);
    QVERIFY(!CaptureId::parse(text).has_value());
}

void TestCaptureId::ordersByCreationTime()
{
    const QDateTime earlier(QDate(2026, 12, 31), QTime(23, 59, 59, 999), QTimeZone::UTC);
    const QDateTime later = earlier.addSecs(1);
    QRandomGenerator random(42);
    const CaptureId first = CaptureId::generate(earlier, random);
    const CaptureId second = CaptureId::generate(later, random);
    QVERIFY(first < second);
    QVERIFY(first.toString() < second.toString());
}

void TestCaptureId::ordersSameSecondBySuffix()
{
    const std::optional<CaptureId> lower = CaptureId::parse(u"20261212T000324Z-00000f");
    const std::optional<CaptureId> higher = CaptureId::parse(u"20261212T000324Z-0000f0");
    if (!lower || !higher)
        QFAIL("a canonical capture ID was rejected");
    QVERIFY(*lower < *higher);
}

void TestCaptureId::reportsCreationTime()
{
    const std::optional<CaptureId> id = CaptureId::parse(u"20261212T000324Z-7f3a9c");
    if (!id)
        QFAIL("the canonical capture ID was rejected");
    QCOMPARE(id->creationTime(), QDateTime(QDate(2026, 12, 12), QTime(0, 3, 24), QTimeZone::UTC));
    QCOMPARE(id->creationTime().timeRepresentation(), QTimeZone(QTimeZone::UTC));

    const QDateTime createdAt(QDate(2026, 12, 12), QTime(0, 3, 24, 512), QTimeZone::UTC);
    QRandomGenerator random(42);
    QCOMPARE(CaptureId::generate(createdAt, random).creationTime(),
             QDateTime(QDate(2026, 12, 12), QTime(0, 3, 24), QTimeZone::UTC));
}

void TestCaptureId::defaultIdIsNull()
{
    const CaptureId id;
    QVERIFY(id.isNull());
    QVERIFY(id.toString().isEmpty());
    QVERIFY(!id.creationTime().isValid());
}

void TestCaptureId::hashesEqualIdsEqually()
{
    const std::optional<CaptureId> first = CaptureId::parse(u"20261212T000324Z-7f3a9c");
    const std::optional<CaptureId> second = CaptureId::parse(u"20261212T000324Z-7f3a9c");
    if (!first || !second)
        QFAIL("the canonical capture ID was rejected");
    QCOMPARE(qHash(*first), qHash(*second));
    const QSet<CaptureId> ids{ *first, *second };
    QCOMPARE(ids.size(), 1);
}

QTEST_GUILESS_MAIN(TestCaptureId)
#include "tst_CaptureId.moc"
