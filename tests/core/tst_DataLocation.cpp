// SPDX-License-Identifier: MIT
#include "core/DataLocation.h"
#include "core/DataRoot.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QString>
#include <QStringList>
#include <QSysInfo>
#include <QTemporaryDir>
#include <QTest>

#include <optional>
#include <utility>
#include <type_traits>

using namespace Qt::StringLiterals;
using eidetic::core::DataLocation;
using eidetic::core::DataLocationKind;
using eidetic::core::DataRoot;

// Only DataLocation constructs a DataRoot (tasking decision K02, lock item
// LK-03). Each assertion stops compilation if a public constructor appears.
static_assert(!std::is_default_constructible_v<DataRoot>);
static_assert(!std::is_constructible_v<DataRoot, QString, DataLocationKind>);
static_assert(!std::is_constructible_v<DataRoot, QString>);
static_assert(!std::is_default_constructible_v<DataLocation>);
static_assert(std::is_copy_constructible_v<DataRoot>);

namespace {

// Returns the installed data root that PRD decision D23 names, or an empty
// string on a kernel that the decision does not cover (tasking decision K11).
QString expectedInstalledPath()
{
    const QString kernel = QSysInfo::kernelType();
    if (kernel == u"winnt"_s)
        return QDir::fromNativeSeparators(qEnvironmentVariable("LOCALAPPDATA")) + u"/Eidetic"_s;
    if (kernel == u"darwin"_s)
        return QDir::homePath() + u"/Library/Application Support/Eidetic"_s;
    return { };
}

bool writeMarker(const QString &directory)
{
    QFile marker(directory + u"/eidetic.portable"_s);
    return marker.open(QIODevice::WriteOnly);
}

void expectCriticalMessage()
{
    QTest::ignoreMessage(QtCriticalMsg,
                         QRegularExpression(u"^Cannot resolve the data root: the executable "
                                            u"directory .* is not an absolute path$"_s));
}

} // namespace

// Expected values are literals from PRD decisions D09, D23, and R03 and tasking
// decisions K01 and K02.
class TestDataLocation : public QObject
{
    Q_OBJECT

private slots:
    void resolvesPortableDataFolderBesideMarker();
    void resolvesInstalledDataFolderWithoutMarker();
    void rejectsRelativeExecutableDir();
    void rejectsEmptyExecutableDir();
    void rejectsDriveRelativeExecutableDir();
    void ignoresMarkerDirectory();
    void resolveCreatesNoFolder();
    void dataRootNamesLayoutPaths();
    void normalizesSeparatorsAndTrailingSlash();
    void comparesDataRootsByValue();
};

void TestDataLocation::resolvesPortableDataFolderBesideMarker()
{
    // The temporary directory is not the test executable's directory, so an
    // implementation that ignores its argument fails here.
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(writeMarker(executableDir.path()));

    const std::optional<DataRoot> root = DataLocation::resolve(executableDir.path());
    if (!root)
        QFAIL("the portable data root was not resolved");
    QCOMPARE(root->kind(), DataLocationKind::Portable);
    QVERIFY(root->isPortable());
    QCOMPARE(root->path(), executableDir.path() + u"/data"_s);
}

void TestDataLocation::resolvesInstalledDataFolderWithoutMarker()
{
    const QString expected = expectedInstalledPath();
    if (expected.isEmpty())
        QSKIP("PRD decision D23 names no installed data root for this kernel");
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());

    const std::optional<DataRoot> root = DataLocation::resolve(executableDir.path());
    if (!root)
        QFAIL("the installed data root was not resolved");
    QCOMPARE(root->kind(), DataLocationKind::Installed);
    QVERIFY(!root->isPortable());
    QCOMPARE(root->path(), expected);
}

void TestDataLocation::rejectsRelativeExecutableDir()
{
    // The working directory holds a marker, so that an implementation that
    // resolves a relative path against it returns <working directory>/data.
    const QTemporaryDir workingDir;
    QVERIFY(workingDir.isValid());
    QVERIFY(writeMarker(workingDir.path()));
    QVERIFY(QDir(workingDir.path()).mkdir(u"bin"_s));
    QVERIFY(writeMarker(workingDir.path() + u"/bin"_s));

    const QString previous = QDir::currentPath();
    const auto restoreWorkingDir = qScopeGuard([&previous] { QDir::setCurrent(previous); });
    QVERIFY(QDir::setCurrent(workingDir.path()));

    expectCriticalMessage();
    QVERIFY(!DataLocation::resolve(u"."_s).has_value());
    expectCriticalMessage();
    QVERIFY(!DataLocation::resolve(u"bin"_s).has_value());
}

void TestDataLocation::rejectsEmptyExecutableDir()
{
    expectCriticalMessage();
    QVERIFY(!DataLocation::resolve(QString()).has_value());
}

void TestDataLocation::rejectsDriveRelativeExecutableDir()
{
    // On Windows, C:bin names bin in the working directory of drive C, and
    // /bin names bin at the root of the working directory's drive. Both pass
    // QDir::isRelativePath there. The working directory holds bin with a
    // marker, so that an implementation that accepts them returns a portable
    // root. On other kernels, C:bin is relative, and /bin is absolute.
    const QTemporaryDir workingDir;
    QVERIFY(workingDir.isValid());
    QVERIFY(QDir(workingDir.path()).mkdir(u"bin"_s));
    QVERIFY(writeMarker(workingDir.path() + u"/bin"_s));

    const QString previous = QDir::currentPath();
    const auto restoreWorkingDir = qScopeGuard([&previous] { QDir::setCurrent(previous); });
    QVERIFY(QDir::setCurrent(workingDir.path()));

    const bool isWindows = QSysInfo::kernelType() == u"winnt"_s;
    const QString drive = isWindows ? workingDir.path().left(2) : u"C:"_s;
    QStringList dirs{ drive + u"bin"_s, drive + u"bin/"_s };
    if (isWindows) {
        const QString rootedBin = workingDir.path().sliced(2) + u"/bin"_s;
        dirs << rootedBin << QDir::toNativeSeparators(rootedBin);
    }
    for (const QString &dir : std::as_const(dirs)) {
        expectCriticalMessage();
        QVERIFY2(!DataLocation::resolve(dir).has_value(), qPrintable(dir));
    }
}

void TestDataLocation::ignoresMarkerDirectory()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(QDir(executableDir.path()).mkdir(u"eidetic.portable"_s));

    const std::optional<DataRoot> root = DataLocation::resolve(executableDir.path());
    if (!root)
        QFAIL("the installed data root was not resolved");
    QCOMPARE(root->kind(), DataLocationKind::Installed);
    QVERIFY(!root->path().startsWith(executableDir.path()));
    const QString expected = expectedInstalledPath();
    if (!expected.isEmpty())
        QCOMPARE(root->path(), expected);
}

void TestDataLocation::resolveCreatesNoFolder()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(writeMarker(executableDir.path()));
    const std::optional<DataRoot> portable = DataLocation::resolve(executableDir.path());
    if (!portable)
        QFAIL("the portable data root was not resolved");
    QVERIFY(!QFileInfo::exists(executableDir.path() + u"/data"_s));
    QCOMPARE(QDir(executableDir.path()).entryList(QDir::AllEntries | QDir::NoDotAndDotDot),
             QStringList{ u"eidetic.portable"_s });

    // The installed root is only read: its existence is the same before and
    // after resolve.
    const QTemporaryDir otherDir;
    QVERIFY(otherDir.isValid());
    const QString expected = expectedInstalledPath();
    const bool existedBefore = !expected.isEmpty() && QFileInfo::exists(expected);
    const std::optional<DataRoot> installed = DataLocation::resolve(otherDir.path());
    if (!installed)
        QFAIL("the installed data root was not resolved");
    QCOMPARE(QFileInfo::exists(installed->path()), existedBefore);
    QVERIFY(QDir(otherDir.path()).isEmpty(QDir::AllEntries | QDir::NoDotAndDotDot));
}

void TestDataLocation::dataRootNamesLayoutPaths()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(writeMarker(executableDir.path()));
    const std::optional<DataRoot> root = DataLocation::resolve(executableDir.path());
    if (!root)
        QFAIL("the portable data root was not resolved");

    const QString base = executableDir.path() + u"/data"_s;
    QCOMPARE(root->path(), base);
    QCOMPARE(root->settingsFilePath(), base + u"/settings.ini"_s);
    QCOMPARE(root->capturesPath(), base + u"/captures"_s);
    QCOMPARE(root->indexFilePath(), base + u"/index/index.sqlite"_s);
    QCOMPARE(root->thumbnailsPath(), base + u"/cache/thumbnails"_s);
    QCOMPARE(root->tempPath(), base + u"/temp"_s);
    QCOMPARE(root->logsPath(), base + u"/logs"_s);
    QCOMPARE(root->layoutVersionFilePath(), base + u"/layout-version"_s);
}

void TestDataLocation::normalizesSeparatorsAndTrailingSlash()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(writeMarker(executableDir.path()));
    QVERIFY(QDir(executableDir.path()).mkdir(u"bin"_s));

    // Native separators are backslashes on Windows.
    const QString input =
            QDir::toNativeSeparators(executableDir.path() + u"/bin/.."_s) + QDir::separator();
    const std::optional<DataRoot> root = DataLocation::resolve(input);
    if (!root)
        QFAIL("the portable data root was not resolved");
    QCOMPARE(root->path(), executableDir.path() + u"/data"_s);
    QVERIFY(!root->path().contains(u'\\'));
    QVERIFY(!root->path().endsWith(u'/'));
}

void TestDataLocation::comparesDataRootsByValue()
{
    const QTemporaryDir executableDir;
    QVERIFY(executableDir.isValid());
    QVERIFY(writeMarker(executableDir.path()));
    const std::optional<DataRoot> first = DataLocation::resolve(executableDir.path());
    const std::optional<DataRoot> second = DataLocation::resolve(executableDir.path() + u"/"_s);
    if (!first || !second)
        QFAIL("the portable data root was not resolved");
    DataRoot copy = *second;
    copy = *first;
    QVERIFY(copy == *second);
}

QTEST_GUILESS_MAIN(TestDataLocation)
#include "tst_DataLocation.moc"
