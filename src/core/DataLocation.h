// SPDX-License-Identifier: MIT
#pragma once

#include "core/DataRoot.h"

#include <QString>

#include <optional>

namespace eidetic::core {

// DataLocation is the sole resolver of installed versus portable data paths
// (PRD module map). DataLocation::resolve is the single authoritative resolver
// of the data root and the only code that calls QStandardPaths (CI gate G8,
// rule standard-paths). Settings, CaptureStore, HistoryIndex, ThumbnailCache,
// ExportService, and the log sink receive the resolved DataRoot and never
// resolve a data root themselves. tst_DataLocation fails if the portable or
// installed root changes, if a relative or empty directory resolves, or if
// resolve creates a folder.
class DataLocation
{
public:
    DataLocation() = delete;

    // Returns the portable data root <executableDir>/data when a regular file
    // eidetic.portable exists in executableDir (PRD decision D09); otherwise
    // the installed data root, QStandardPaths::GenericDataLocation plus
    // /Eidetic, which is %LOCALAPPDATA%\Eidetic on Windows (D23;
    // qstandardpaths_win.cpp at Qt v6.12.1).
    //
    // Returns std::nullopt, after a critical log message, when executableDir
    // is empty, relative, or drive-relative (C:bin, or /bin on Windows), or
    // when the standard location is empty. It never
    // falls back to the roaming folder or to the working directory. It
    // creates, opens, and writes no file or folder. The caller passes the
    // executable directory; resolve does not read
    // QCoreApplication::applicationDirPath().
    [[nodiscard]] static std::optional<DataRoot> resolve(const QString &executableDir);
};

} // namespace eidetic::core
