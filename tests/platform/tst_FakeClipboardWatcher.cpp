// SPDX-License-Identifier: MIT
#include "platform/fake/FakeClipboardWatcher.h"

#include "platform/ClipboardWatcher.h"

#include <QSignalSpy>
#include <QTest>

using eidetic::platform::ClipboardChange;
using eidetic::platform::ClipboardWatcher;
using eidetic::platform::FakeClipboardWatcher;

class TestFakeClipboardWatcher : public QObject
{
    Q_OBJECT

private slots:
    void startsNotWatching();
    void emitsOnlyWhileWatching();
    void deliversChangeFields();
};

void TestFakeClipboardWatcher::startsNotWatching()
{
    FakeClipboardWatcher fake;
    const ClipboardWatcher &watcher = fake;
    QVERIFY(!watcher.isWatching());
}

void TestFakeClipboardWatcher::emitsOnlyWhileWatching()
{
    FakeClipboardWatcher fake;
    ClipboardWatcher &watcher = fake;
    const QSignalSpy spy(&watcher, &ClipboardWatcher::changed);
    QVERIFY(spy.isValid());

    fake.emitChange({ });
    QCOMPARE(spy.count(), 0);

    watcher.setWatching(true);
    QVERIFY(watcher.isWatching());
    fake.emitChange({ });
    QCOMPARE(spy.count(), 1);

    watcher.setWatching(false);
    QVERIFY(!watcher.isWatching());
    fake.emitChange({ });
    QCOMPARE(spy.count(), 1);
}

void TestFakeClipboardWatcher::deliversChangeFields()
{
    FakeClipboardWatcher fake;
    ClipboardWatcher &watcher = fake;
    const QSignalSpy spy(&watcher, &ClipboardWatcher::changed);
    QVERIFY(spy.isValid());
    watcher.setWatching(true);

    const ClipboardChange change{ .excludedFromMonitoring = true, .excludedFromHistory = true };
    fake.emitChange(change);
    fake.emitChange({ .excludedFromMonitoring = false, .excludedFromHistory = true });
    QCOMPARE(spy.count(), 2);
    QCOMPARE(spy.at(0).at(0).value<ClipboardChange>(), change);
    const auto second = spy.at(1).at(0).value<ClipboardChange>();
    QVERIFY(!second.excludedFromMonitoring);
    QVERIFY(second.excludedFromHistory);
}

QTEST_GUILESS_MAIN(TestFakeClipboardWatcher)
#include "tst_FakeClipboardWatcher.moc"
