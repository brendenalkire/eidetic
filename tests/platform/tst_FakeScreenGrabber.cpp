// SPDX-License-Identifier: MIT
#include "platform/fake/FakeScreenGrabber.h"

#include "platform/ScreenGrabber.h"

#include <QImage>
#include <QRect>
#include <QTest>

#include <optional>

using namespace Qt::StringLiterals;
using eidetic::platform::FakeScreenGrabber;
using eidetic::platform::FrozenFrame;
using eidetic::platform::ScreenGrabber;
using eidetic::platform::ScreenInfo;

class TestFakeScreenGrabber : public QObject
{
    Q_OBJECT

private slots:
    void returnsConfiguredFrame();
    void returnsNothingWithoutFrame();
    void countsGrabs();
};

void TestFakeScreenGrabber::returnsConfiguredFrame()
{
    const ScreenInfo left{ .screenName = u"left"_s,
                           .physicalGeometry = QRect(-1920, 0, 1920, 1080),
                           .scaleFactor = 1.0 };
    const ScreenInfo right{ .screenName = u"right"_s,
                            .physicalGeometry = QRect(0, 0, 3840, 2160),
                            .scaleFactor = 1.5 };
    FrozenFrame frame{ .screens = { left, right },
                       .images = { QImage(1920, 1080, QImage::Format_RGB32),
                                   QImage(3840, 2160, QImage::Format_RGB32) } };

    FakeScreenGrabber fake;
    fake.setFrame(frame);
    ScreenGrabber &grabber = fake;
    const std::optional<FrozenFrame> grabbed = grabber.grabFrozenFrame();
    if (!grabbed)
        QFAIL("the configured frame was not returned");
    QCOMPARE(grabbed->screens, frame.screens);
    QCOMPARE(grabbed->images.size(), 2);
    for (qsizetype i = 0; i < grabbed->screens.size(); ++i)
        QCOMPARE(grabbed->images.at(i).size(), grabbed->screens.at(i).physicalGeometry.size());
}

void TestFakeScreenGrabber::returnsNothingWithoutFrame()
{
    FakeScreenGrabber fake;
    ScreenGrabber &grabber = fake;
    QVERIFY(!grabber.grabFrozenFrame().has_value());
    fake.setFrame(FrozenFrame{ });
    QVERIFY(grabber.grabFrozenFrame().has_value());
    fake.setFrame(std::nullopt);
    QVERIFY(!grabber.grabFrozenFrame().has_value());
}

void TestFakeScreenGrabber::countsGrabs()
{
    FakeScreenGrabber fake;
    ScreenGrabber &grabber = fake;
    QCOMPARE(fake.grabCount(), 0);
    QVERIFY(!grabber.grabFrozenFrame().has_value());
    QVERIFY(!grabber.grabFrozenFrame().has_value());
    QCOMPARE(fake.grabCount(), 2);
}

QTEST_GUILESS_MAIN(TestFakeScreenGrabber)
#include "tst_FakeScreenGrabber.moc"
