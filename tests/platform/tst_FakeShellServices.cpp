// SPDX-License-Identifier: MIT
#include "platform/fake/FakeShellServices.h"

#include "platform/ShellServices.h"

#include <QList>
#include <QPointer>
#include <QStringList>
#include <QTest>
#include <QWindow>

using namespace Qt::StringLiterals;
using eidetic::platform::FakeShellServices;
using eidetic::platform::ShellServices;

// QTEST_MAIN, because the test constructs a QWindow; CTest runs it on the
// offscreen platform (tasking decision K11).
class TestFakeShellServices : public QObject
{
    Q_OBJECT

private slots:
    void recordsEveryCallInOrder();
    void failingModeReturnsFalseAndRecords();
    void returnsConfiguredForegroundWindow();
};

void TestFakeShellServices::recordsEveryCallInOrder()
{
    FakeShellServices fake;
    ShellServices &shell = fake;
    QWindow window;

    QVERIFY(shell.moveToRecycleBin({ u"C:/data/a.png"_s, u"C:/data/a.json"_s }));
    QVERIFY(shell.moveToRecycleBin({ u"C:/data/b.png"_s }));
    QVERIFY(shell.revealInFileManager(u"C:/data/a.png"_s));
    QVERIFY(shell.openWithDefaultApplication(u"C:/data/temp/a.png"_s));
    QVERIFY(shell.setStartAtLogin(true, u"C:/Eidetic/eidetic.exe"_s, { u"--hidden"_s }));
    QVERIFY(shell.isStartAtLoginEnabled());
    QVERIFY(shell.restoreForegroundWindow(0x1234));
    QVERIFY(shell.makeNonActivating(window));

    const QList<QStringList> recycled{ { u"C:/data/a.png"_s, u"C:/data/a.json"_s },
                                       { u"C:/data/b.png"_s } };
    QCOMPARE(fake.recycledPathLists(), recycled);
    QCOMPARE(fake.revealedPaths(), QStringList{ u"C:/data/a.png"_s });
    QCOMPARE(fake.openedPaths(), QStringList{ u"C:/data/temp/a.png"_s });
    QCOMPARE(fake.startAtLoginCalls().size(), 1);
    QCOMPARE(fake.startAtLoginCalls().at(0),
             FakeShellServices::StartAtLoginCall({ .enabled = true,
                                                   .executablePath = u"C:/Eidetic/eidetic.exe"_s,
                                                   .arguments = { u"--hidden"_s } }));
    QCOMPARE(fake.restoredWindows(), QList<quintptr>{ 0x1234 });
    QCOMPARE(fake.nonActivatingWindows().size(), 1);
    QCOMPARE(fake.nonActivatingWindows().at(0).data(), &window);
}

void TestFakeShellServices::failingModeReturnsFalseAndRecords()
{
    FakeShellServices fake;
    ShellServices &shell = fake;
    QWindow window;
    fake.setFailing(true);

    QVERIFY(!shell.moveToRecycleBin({ u"C:/data/a.png"_s }));
    QVERIFY(!shell.revealInFileManager(u"C:/data/a.png"_s));
    QVERIFY(!shell.openWithDefaultApplication(u"C:/data/temp/a.png"_s));
    QVERIFY(!shell.setStartAtLogin(true, u"C:/Eidetic/eidetic.exe"_s, { u"--hidden"_s }));
    QVERIFY(!shell.isStartAtLoginEnabled());
    QVERIFY(!shell.restoreForegroundWindow(0x99));
    QVERIFY(!shell.makeNonActivating(window));

    QCOMPARE(fake.recycledPathLists().size(), 1);
    QCOMPARE(fake.revealedPaths().size(), 1);
    QCOMPARE(fake.openedPaths().size(), 1);
    QCOMPARE(fake.startAtLoginCalls().size(), 1);
    QCOMPARE(fake.restoredWindows(), QList<quintptr>{ 0x99 });
    QCOMPARE(fake.nonActivatingWindows().size(), 1);

    fake.setFailing(false);
    QVERIFY(!shell.isStartAtLoginEnabled());
}

void TestFakeShellServices::returnsConfiguredForegroundWindow()
{
    FakeShellServices fake;
    const ShellServices &shell = fake;
    QCOMPARE(shell.foregroundWindow(), static_cast<quintptr>(0));
    fake.setForegroundWindow(0xBEEF);
    QCOMPARE(shell.foregroundWindow(), static_cast<quintptr>(0xBEEF));
}

QTEST_MAIN(TestFakeShellServices)
#include "tst_FakeShellServices.moc"
