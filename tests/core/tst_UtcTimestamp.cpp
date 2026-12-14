// SPDX-License-Identifier: MIT
#include "core/UtcTimestamp.h"

#include <QDate>
#include <QDateTime>
#include <QTest>
#include <QTime>
#include <QTimeZone>

using namespace Qt::StringLiterals;
using eidetic::core::formatUtcTimestamp;
using eidetic::core::parseUtcTimestamp;

// Expected values are literals from PRD decision R04 and tasking decision K05a.
class TestUtcTimestamp : public QObject
{
    Q_OBJECT

private slots:
    void formatsUtcWithMilliseconds();
    void formatsWholeSecondWithZeroMilliseconds();
    void parsesWrittenForm();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void rejectsOtherIsoForms_data();
    void rejectsOtherIsoForms();
};

void TestUtcTimestamp::formatsUtcWithMilliseconds()
{
    const QDateTime time(QDate(2026, 12, 11), QTime(16, 3, 24, 512),
                         QTimeZone::fromSecondsAheadOfUtc(-8 * 3600));
    QCOMPARE(formatUtcTimestamp(time), u"2026-12-12T00:03:24.512Z"_s);
}

void TestUtcTimestamp::formatsWholeSecondWithZeroMilliseconds()
{
    const QDateTime time(QDate(2026, 1, 2), QTime(3, 4, 5), QTimeZone::UTC);
    QCOMPARE(formatUtcTimestamp(time), u"2026-01-02T03:04:05.000Z"_s);
}

void TestUtcTimestamp::parsesWrittenForm()
{
    const std::optional<QDateTime> time = parseUtcTimestamp(u"2026-12-12T00:03:24.512Z");
    if (!time)
        QFAIL("the written form was rejected");
    QCOMPARE(*time, QDateTime(QDate(2026, 12, 12), QTime(0, 3, 24, 512), QTimeZone::UTC));
    QCOMPARE(time->timeRepresentation(), QTimeZone(QTimeZone::UTC));
    QCOMPARE(formatUtcTimestamp(*time), u"2026-12-12T00:03:24.512Z"_s);
}

void TestUtcTimestamp::rejectsOtherIsoForms_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("no milliseconds") << u"2026-12-12T00:03:24Z"_s;
    QTest::newRow("lowercase z") << u"2026-12-12T00:03:24.512z"_s;
    QTest::newRow("+00:00") << u"2026-12-12T00:03:24.512+00:00"_s;
    QTest::newRow("space separator") << u"2026-12-12 00:03:24.512Z"_s;
    QTest::newRow("no zone") << u"2026-12-12T00:03:24.512"_s;
    QTest::newRow("empty") << QString();
    QTest::newRow("final line feed") << u"2026-12-12T00:03:24.512Z\n"_s;
    QTest::newRow("February 30") << u"2026-02-30T00:03:24.512Z"_s;
    QTest::newRow("hour 25") << u"2026-12-12T25:03:24.512Z"_s;
    QTest::newRow("hour 24") << u"2026-12-12T24:00:00.000Z"_s;
}

void TestUtcTimestamp::rejectsOtherIsoForms()
{
    QFETCH(QString, text);
    QVERIFY(!parseUtcTimestamp(text).has_value());
}

QTEST_GUILESS_MAIN(TestUtcTimestamp)
#include "tst_UtcTimestamp.moc"
