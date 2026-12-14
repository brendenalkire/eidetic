// SPDX-License-Identifier: MIT
#include "core/DataLocation.h"

#include <QDir>
#include <QFileInfo>
#include <QLoggingCategory>
#include <QStandardPaths>

namespace eidetic::core {

using namespace Qt::StringLiterals;

namespace {

Q_STATIC_LOGGING_CATEGORY(lcDataLocation, "eidetic.core.datalocation")

// Returns true when path, a cleaned path with "/" separators, names one folder
// from every working directory. On Windows, QDir::isRelativePath is false for
// the drive-relative path C:bin and the rooted path /bin
// (qfilesystementry.cpp, QFileSystemEntry::isRelative, at Qt v6.12.1), and
// the system resolves both against a working directory. For such a path,
// QFileInfo::absoluteFilePath returns another path. absoluteFilePath writes
// the drive letter in uppercase, so the comparison ignores case.
bool isFullyQualified(const QString &path)
{
    return !path.isEmpty() && !QDir::isRelativePath(path)
            && QFileInfo(path).absoluteFilePath().compare(path, Qt::CaseInsensitive) == 0;
}

} // namespace

std::optional<DataRoot> DataLocation::resolve(const QString &executableDir)
{
    const QString dir = QDir::cleanPath(QDir::fromNativeSeparators(executableDir));
    if (!isFullyQualified(dir)) {
        qCCritical(lcDataLocation,
                   "Cannot resolve the data root: the executable directory \"%ls\" is not an "
                   "absolute path",
                   qUtf16Printable(executableDir));
        return std::nullopt;
    }

    // isFile is false for a directory named eidetic.portable.
    if (QFileInfo(QDir::cleanPath(dir + u"/eidetic.portable"_s)).isFile())
        return DataRoot(QDir::cleanPath(dir + u"/data"_s), DataLocationKind::Portable);

    const QString location = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (location.isEmpty()) {
        qCCritical(lcDataLocation,
                   "Cannot resolve the data root: the generic data location is empty");
        return std::nullopt;
    }
    return DataRoot(QDir::cleanPath(location + u"/Eidetic"_s), DataLocationKind::Installed);
}

} // namespace eidetic::core
