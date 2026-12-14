// SPDX-License-Identifier: MIT
#include "platform/fake/FakeWindowEnumerator.h"

#include "platform/WindowEnumerator.h"

#include <QList>
#include <QRect>
#include <QTest>

using eidetic::platform::FakeWindowEnumerator;
using eidetic::platform::WindowDescription;
using eidetic::platform::WindowEnumerator;

class TestFakeWindowEnumerator : public QObject
{
    Q_OBJECT

private slots:
    void returnsConfiguredWindowsInOrder();
    void countsSnapshots();
};

void TestFakeWindowEnumerator::returnsConfiguredWindowsInOrder()
{
    const QList<WindowDescription> windows{
        { .windowId = 0x30,
          .frameBounds = QRect(-1900, 10, 800, 600),
          .isVisible = true,
          .isMinimized = false,
          .isCloaked = false,
          .processId = 4242 },
        { .windowId = 0x20,
          .frameBounds = QRect(0, 0, 1920, 1040),
          .isVisible = true,
          .isMinimized = true,
          .isCloaked = false,
          .processId = 17 },
        { .windowId = 0x10,
          .frameBounds = QRect(100, 100, 300, 200),
          .isVisible = false,
          .isMinimized = false,
          .isCloaked = true,
          .processId = 17 },
    };
    FakeWindowEnumerator fake;
    fake.setWindows(windows);
    WindowEnumerator &enumerator = fake;
    QCOMPARE(enumerator.snapshotWindows(), windows);
}

void TestFakeWindowEnumerator::countsSnapshots()
{
    FakeWindowEnumerator fake;
    WindowEnumerator &enumerator = fake;
    QCOMPARE(fake.snapshotCount(), 0);
    QVERIFY(enumerator.snapshotWindows().isEmpty());
    QVERIFY(enumerator.snapshotWindows().isEmpty());
    QCOMPARE(fake.snapshotCount(), 2);
}

QTEST_GUILESS_MAIN(TestFakeWindowEnumerator)
#include "tst_FakeWindowEnumerator.moc"
