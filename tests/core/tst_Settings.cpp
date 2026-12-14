// SPDX-License-Identifier: MIT
#include "core/DataLocation.h"
#include "core/DataRoot.h"
#include "core/HotkeyBinding.h"
#include "core/Settings.h"

#include <QByteArray>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QTime>
#include <QTimeZone>

#include <optional>

using namespace Qt::StringLiterals;
using eidetic::core::DataLocation;
using eidetic::core::DataRoot;
using eidetic::core::HotkeyBinding;
using eidetic::core::Settings;

namespace {

// Builds a data root through the portable marker (tasking decision K11), so
// that no test writes under the installed data root.
std::optional<DataRoot> portableRoot(const QTemporaryDir &executableDir)
{
    QFile marker(executableDir.path() + u"/eidetic.portable"_s);
    if (!marker.open(QIODevice::WriteOnly))
        return std::nullopt;
    marker.close();
    return DataLocation::resolve(executableDir.path());
}

bool writeRawFile(const QString &filePath, const QByteArray &text)
{
    if (!QDir().mkpath(QFileInfo(filePath).absolutePath()))
        return false;
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    return file.write(text) == text.size();
}

QByteArray readRawFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return { };
    return file.readAll();
}

QString storedValue(const DataRoot &root, const QString &key)
{
    const QSettings settings(root.settingsFilePath(), QSettings::IniFormat);
    return settings.value(key).toString();
}

void expectUnreadableWarning(const QString &key)
{
    QTest::ignoreMessage(QtWarningMsg,
                         QRegularExpression(u"^The settings key "_s
                                            + QRegularExpression::escape(key) + u" holds "_s));
}

void expectWriteFailure(const QString &key)
{
    QTest::ignoreMessage(QtWarningMsg,
                         QRegularExpression(u"^The settings key "_s
                                            + QRegularExpression::escape(key)
                                            + u" was not written to "_s));
}

// Makes the file at path read-only and returns a guard that makes it writable
// again, so that QTemporaryDir can remove it.
auto makeReadOnly(const QString &path)
{
    const QFile::Permissions writable = QFile::permissions(path);
    QFile::setPermissions(path, QFile::ReadOwner | QFile::ReadUser);
    return qScopeGuard([path, writable] { QFile::setPermissions(path, writable); });
}

} // namespace

// Expected keys and defaults are literals from tasking decision K03 and the
// decisions it cites (D06, D10, D12, D14, D22, D31, L36, R13, R17).
class TestSettings : public QObject
{
    Q_OBJECT

private slots:
    void ingestIsOffOnMissingDataRoot();
    void ingestIsOffOnEmptyDataRoot();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void unreadableIngestValueReadsAsOff_data();
    void unreadableIngestValueReadsAsOff();
    void readsBooleanTextCaseInsensitively();
    void declaresExactlyTheApprovedKeys();
    void everyKeyReadsItsDecidedDefault();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void unreadableValueWarnsAndUsesDefault_data();
    void unreadableValueWarnsAndUsesDefault();
    void valueThatIsNotTextWarnsAndUsesDefault();
    void getterDoesNotWriteFile();
    void writeKeepsUndeclaredKeys();
    void writeKeepsNewerSettingsVersion();
    void writeRecordsCurrentVersion();
    void writeFailureReturnsFalse();
    void writeSucceedsAfterEarlierFailure();
    void rejectsInvalidSetterArguments();
    void writeThenReadEveryKey();
    void failedWriteLeavesNoPendingValue();
    void writeToMalformedReadOnlyFileReturnsFalse();
    void writeRepairsMalformedWritableFile();
    void storesHotkeyBindingWithComma();
};

void TestSettings::ingestIsOffOnMissingDataRoot()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(!QFileInfo::exists(root->path()));

    const Settings settings(*root);
    QVERIFY(!settings.isIngestEnabled());
    QVERIFY(!QFileInfo::exists(root->path()));
}

void TestSettings::ingestIsOffOnEmptyDataRoot()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(QDir().mkpath(root->path()));

    const Settings settings(*root);
    QVERIFY(!settings.isIngestEnabled());
    QVERIFY(QDir(root->path()).isEmpty(QDir::AllEntries | QDir::NoDotAndDotDot));
}

void TestSettings::unreadableIngestValueReadsAsOff_data()
{
    QTest::addColumn<QByteArray>("storedText");
    QTest::newRow("garbage") << "garbage"_ba;
    QTest::newRow("yes") << "yes"_ba;
    QTest::newRow("1") << "1"_ba;
    QTest::newRow("on") << "on"_ba;
    QTest::newRow("empty text") << QByteArray();
}

void TestSettings::unreadableIngestValueReadsAsOff()
{
    QFETCH(QByteArray, storedText);
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(), "[ingest]\nenabled=" + storedText + "\n"));

    const Settings settings(*root);
    expectUnreadableWarning(u"ingest/enabled"_s);
    QVERIFY(!settings.isIngestEnabled());
}

void TestSettings::readsBooleanTextCaseInsensitively()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(),
                         "[ingest]\nenabled=TRUE\n[preview]\nenabled=False\n"));

    QTest::failOnWarning(QRegularExpression(u".*"_s));
    const Settings settings(*root);
    QVERIFY(settings.isIngestEnabled());
    QVERIFY(!settings.isPreviewEnabled());
}

void TestSettings::declaresExactlyTheApprovedKeys()
{
    const QStringList approved{
        u"settings/version"_s,    u"hotkey/binding"_s,
        u"ingest/enabled"_s,      u"preview/enabled"_s,
        u"history/cap"_s,         u"startAtLogin/enabled"_s,
        u"updateCheck/enabled"_s, u"updateCheck/lastCheckedAt"_s,
        u"firstRun/completed"_s,  u"gallery/firstCloseNoticeShown"_s,
    };
    QCOMPARE(Settings::declaredKeys(), approved);
    QCOMPARE(Settings::currentVersion, 1);
}

void TestSettings::everyKeyReadsItsDecidedDefault()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");

    QTest::failOnWarning(QRegularExpression(u".*"_s));
    const Settings settings(*root);
    QCOMPARE(settings.hotkeyBinding().toString(), u"Shift+F11"_s);
    QCOMPARE(settings.hotkeyBinding().combination(),
             QKeyCombination(Qt::ShiftModifier, Qt::Key_F11));
    QCOMPARE(settings.isIngestEnabled(), false);
    QCOMPARE(settings.isPreviewEnabled(), true);
    QCOMPARE(settings.historyCap(), 1000);
    QCOMPARE(settings.isStartAtLoginEnabled(), false);
    QCOMPARE(settings.isUpdateCheckEnabled(), true);
    QVERIFY(!settings.lastUpdateCheckAt().has_value());
    QCOMPARE(settings.isFirstRunCompleted(), false);
    QCOMPARE(settings.hasShownGalleryFirstCloseNotice(), false);
    QVERIFY(!QFileInfo::exists(root->path()));
}

void TestSettings::unreadableValueWarnsAndUsesDefault_data()
{
    QTest::addColumn<QByteArray>("iniText");
    QTest::addColumn<QString>("key");
    QTest::newRow("boolean garbage") << "[preview]\nenabled=garbage\n"_ba << u"preview/enabled"_s;
    QTest::newRow("history cap 0") << "[history]\ncap=0\n"_ba << u"history/cap"_s;
    QTest::newRow("history cap abc") << "[history]\ncap=abc\n"_ba << u"history/cap"_s;
    QTest::newRow("hotkey Ctrl+Alt") << "[hotkey]\nbinding=Ctrl+Alt\n"_ba << u"hotkey/binding"_s;
    QTest::newRow("last check yesterday")
            << "[updateCheck]\nlastCheckedAt=yesterday\n"_ba << u"updateCheck/lastCheckedAt"_s;
}

void TestSettings::unreadableValueWarnsAndUsesDefault()
{
    QFETCH(QByteArray, iniText);
    QFETCH(QString, key);
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(), iniText));

    const Settings settings(*root);
    expectUnreadableWarning(key);
    if (key == u"preview/enabled"_s)
        QCOMPARE(settings.isPreviewEnabled(), true);
    else if (key == u"history/cap"_s)
        QCOMPARE(settings.historyCap(), 1000);
    else if (key == u"hotkey/binding"_s)
        QCOMPARE(settings.hotkeyBinding().toString(), u"Shift+F11"_s);
    else if (key == u"updateCheck/lastCheckedAt"_s)
        QVERIFY(!settings.lastUpdateCheckAt().has_value());
    else
        QFAIL("unhandled data row");
    QCOMPARE(readRawFile(root->settingsFilePath()), iniText);
}

void TestSettings::valueThatIsNotTextWarnsAndUsesDefault()
{
    // QSettings reads an unquoted comma list as a QStringList.
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(), "[ingest]\nenabled=true, true\n"));

    const Settings settings(*root);
    expectUnreadableWarning(u"ingest/enabled"_s);
    QVERIFY(!settings.isIngestEnabled());
}

void TestSettings::getterDoesNotWriteFile()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    const QByteArray iniText = "[ingest]\nenabled=garbage\n[history]\ncap=250\n"_ba;
    QVERIFY(writeRawFile(root->settingsFilePath(), iniText));
    const QDateTime modifiedBefore = QFileInfo(root->settingsFilePath()).lastModified();

    const Settings settings(*root);
    expectUnreadableWarning(u"ingest/enabled"_s);
    QVERIFY(!settings.isIngestEnabled());
    QCOMPARE(settings.historyCap(), 250);
    QCOMPARE(settings.hotkeyBinding().toString(), u"Shift+F11"_s);
    QCOMPARE(settings.isPreviewEnabled(), true);
    QCOMPARE(settings.isStartAtLoginEnabled(), false);
    QCOMPARE(settings.isUpdateCheckEnabled(), true);
    QVERIFY(!settings.lastUpdateCheckAt().has_value());
    QCOMPARE(settings.isFirstRunCompleted(), false);
    QCOMPARE(settings.hasShownGalleryFirstCloseNotice(), false);

    QCOMPARE(readRawFile(root->settingsFilePath()), iniText);
    QCOMPARE(QFileInfo(root->settingsFilePath()).lastModified(), modifiedBefore);
    QCOMPARE(QDir(root->path()).entryList(QDir::AllEntries | QDir::NoDotAndDotDot),
             QStringList{ u"settings.ini"_s });
}

void TestSettings::writeKeepsUndeclaredKeys()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(),
                         "[future]\nfeature=enabled\n[history]\ncap=250\n"));

    Settings settings(*root);
    QVERIFY(settings.setIngestEnabled(true));
    QCOMPARE(storedValue(*root, u"future/feature"_s), u"enabled"_s);
    QCOMPARE(storedValue(*root, u"history/cap"_s), u"250"_s);
    QCOMPARE(storedValue(*root, u"ingest/enabled"_s), u"true"_s);
}

void TestSettings::writeKeepsNewerSettingsVersion()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(), "[settings]\nversion=7\n"));

    Settings settings(*root);
    QVERIFY(settings.setPreviewEnabled(false));
    QCOMPARE(storedValue(*root, u"settings/version"_s), u"7"_s);
    QCOMPARE(storedValue(*root, u"preview/enabled"_s), u"false"_s);
}

void TestSettings::writeRecordsCurrentVersion()
{
    for (const QByteArray &initial :
         { QByteArray(), "[settings]\nversion=abc\n"_ba, "[settings]\nversion=0\n"_ba }) {
        const QTemporaryDir executableDir;
        QVERIFY(executableDir.isValid());
        const std::optional<DataRoot> root = portableRoot(executableDir);
        if (!root)
            QFAIL("the portable data root was not resolved");
        if (!initial.isEmpty())
            QVERIFY(writeRawFile(root->settingsFilePath(), initial));

        Settings settings(*root);
        QVERIFY(settings.setFirstRunCompleted(true));
        QCOMPARE(storedValue(*root, u"settings/version"_s), u"1"_s);
    }
}

void TestSettings::writeFailureReturnsFalse()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(QDir().mkpath(root->settingsFilePath()));

    Settings settings(*root);
    expectWriteFailure(u"ingest/enabled"_s);
    QVERIFY(!settings.setIngestEnabled(true));
    QVERIFY(QFileInfo(root->settingsFilePath()).isDir());
}

void TestSettings::writeSucceedsAfterEarlierFailure()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(QDir().mkpath(root->settingsFilePath()));

    Settings settings(*root);
    expectWriteFailure(u"ingest/enabled"_s);
    QVERIFY(!settings.setIngestEnabled(true));
    QVERIFY(QDir(root->settingsFilePath()).removeRecursively());
    QVERIFY(settings.setIngestEnabled(true));
    QVERIFY(settings.isIngestEnabled());
    QVERIFY(QFileInfo(root->settingsFilePath()).isFile());
}

void TestSettings::rejectsInvalidSetterArguments()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");

    Settings settings(*root);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression(u"^The history cap 0 is below 1"_s));
    QVERIFY(!settings.setHistoryCap(0));
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression(u"^The history cap -5 is below 1"_s));
    QVERIFY(!settings.setHistoryCap(-5));
    QTest::ignoreMessage(QtWarningMsg,
                         QRegularExpression(u"^The last update-check time is invalid"_s));
    QVERIFY(!settings.setLastUpdateCheckAt(QDateTime()));
    QVERIFY(!QFileInfo::exists(root->settingsFilePath()));
}

void TestSettings::writeThenReadEveryKey()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    const std::optional<HotkeyBinding> binding = HotkeyBinding::parse(u"Ctrl+Alt+S"_s);
    if (!binding)
        QFAIL("Ctrl+Alt+S was rejected");
    const QDateTime checkedAt(QDate(2026, 12, 12), QTime(0, 3, 24, 512), QTimeZone::UTC);

    {
        Settings writer(*root);
        QVERIFY(writer.setHotkeyBinding(*binding));
        QVERIFY(writer.setIngestEnabled(true));
        QVERIFY(writer.setPreviewEnabled(false));
        QVERIFY(writer.setHistoryCap(250));
        QVERIFY(writer.setStartAtLoginEnabled(true));
        QVERIFY(writer.setUpdateCheckEnabled(false));
        QVERIFY(writer.setLastUpdateCheckAt(checkedAt));
        QVERIFY(writer.setFirstRunCompleted(true));
        QVERIFY(writer.setGalleryFirstCloseNoticeShown(true));
    }

    QTest::failOnWarning(QRegularExpression(u".*"_s));
    const Settings reader(*root);
    QCOMPARE(reader.hotkeyBinding(), *binding);
    QCOMPARE(reader.isIngestEnabled(), true);
    QCOMPARE(reader.isPreviewEnabled(), false);
    QCOMPARE(reader.historyCap(), 250);
    QCOMPARE(reader.isStartAtLoginEnabled(), true);
    QCOMPARE(reader.isUpdateCheckEnabled(), false);
    QCOMPARE(reader.lastUpdateCheckAt(), std::optional<QDateTime>(checkedAt));
    QCOMPARE(reader.isFirstRunCompleted(), true);
    QCOMPARE(reader.hasShownGalleryFirstCloseNotice(), true);

    // The file is readable by a person.
    const QString text = QString::fromUtf8(readRawFile(root->settingsFilePath()));
    QVERIFY2(text.contains(u"[ingest]\nenabled=true\n"_s)
                     || text.contains(u"[ingest]\r\nenabled=true\r\n"_s),
             qPrintable(text));
    QVERIFY2(text.contains(u"[settings]\nversion=1\n"_s)
                     || text.contains(u"[settings]\r\nversion=1\r\n"_s),
             qPrintable(text));
    QVERIFY2(text.contains(u"lastCheckedAt=2026-12-12T00:03:24.512Z"_s), qPrintable(text));
    QVERIFY2(text.contains(u"binding=Ctrl+Alt+S"_s), qPrintable(text));
}

void TestSettings::failedWriteLeavesNoPendingValue()
{
    // Qt keeps the unwritten values of a failed write in its cache entry for
    // an existing, non-empty file. Neither a getter nor a later setter may
    // read or write them.
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    const QString path = root->settingsFilePath();
    QVERIFY(writeRawFile(path, "[history]\ncap=250\n"));

    Settings settings(*root);
    {
        const auto writable = makeReadOnly(path);
        expectWriteFailure(u"ingest/enabled"_s);
        QVERIFY(!settings.setIngestEnabled(true));
        QVERIFY(!settings.isIngestEnabled());
    }

    const QByteArray before = readRawFile(path);
    QCOMPARE(before, "[history]\ncap=250\n"_ba);
    QVERIFY(!settings.isIngestEnabled());
    QCOMPARE(settings.historyCap(), 250);
    QCOMPARE(readRawFile(path), before);

    QVERIFY(settings.setPreviewEnabled(false));
    QVERIFY(!settings.isIngestEnabled());
    QVERIFY2(!readRawFile(path).contains("ingest"), readRawFile(path).constData());
}

void TestSettings::writeToMalformedReadOnlyFileReturnsFalse()
{
    // A group name with two slashes makes QSettings report FormatError, which
    // would hide the AccessError of the failed write.
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    const QString path = root->settingsFilePath();
    const QByteArray iniText = "[future/deep/group]\nvalue=1\n[history]\ncap=250\n"_ba;
    QVERIFY(writeRawFile(path, iniText));

    Settings settings(*root);
    const auto writable = makeReadOnly(path);
    expectWriteFailure(u"ingest/enabled"_s);
    QVERIFY(!settings.setIngestEnabled(true));
    QVERIFY(!settings.isIngestEnabled());
    QCOMPARE(readRawFile(path), iniText);
}

void TestSettings::writeRepairsMalformedWritableFile()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QVERIFY(writeRawFile(root->settingsFilePath(),
                         "[future/deep/group]\nvalue=1\n[history]\ncap=250\n"));

    Settings settings(*root);
    QVERIFY(settings.setIngestEnabled(true));
    QVERIFY(settings.isIngestEnabled());
    QCOMPARE(settings.historyCap(), 250);
}

void TestSettings::storesHotkeyBindingWithComma()
{
    // QSettings writes a value that contains a comma in quotes; the binding
    // must read back as the same binding, not as a list.
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    const std::optional<DataRoot> root = portableRoot(executableDir);
    if (!root)
        QFAIL("the portable data root was not resolved");
    const std::optional<HotkeyBinding> binding =
            HotkeyBinding::fromCombination(QKeyCombination(Qt::ControlModifier, Qt::Key_Comma));
    if (!binding)
        QFAIL("Ctrl+, was rejected");

    Settings settings(*root);
    QVERIFY(settings.setHotkeyBinding(*binding));
    QTest::failOnWarning(QRegularExpression(u".*"_s));
    QCOMPARE(settings.hotkeyBinding(), *binding);
}

QTEST_GUILESS_MAIN(TestSettings)
#include "tst_Settings.moc"
