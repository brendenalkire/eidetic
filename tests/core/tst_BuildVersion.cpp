// SPDX-License-Identifier: MIT
#include "core/BuildVersion.h"

#include <QLatin1StringView>
#include <QTest>
#include <QVersionNumber>

class TestBuildVersion : public QObject
{
    Q_OBJECT

private slots:
    void equalsCMakeProjectVersion();
    void hasThreeSegments();
    void isNotNull();
};

void TestBuildVersion::equalsCMakeProjectVersion()
{
    QCOMPARE(eidetic::core::buildVersion(),
             QVersionNumber::fromString(QLatin1StringView(EIDETIC_TEST_EXPECTED_VERSION)));
}

void TestBuildVersion::hasThreeSegments()
{
    QCOMPARE(eidetic::core::buildVersion().segmentCount(), 3);
}

void TestBuildVersion::isNotNull()
{
    QVERIFY(!eidetic::core::buildVersion().isNull());
}

QTEST_GUILESS_MAIN(TestBuildVersion)
#include "tst_BuildVersion.moc"
