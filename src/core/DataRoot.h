// SPDX-License-Identifier: MIT
#pragma once

#include <QString>

#include <cstdint>

namespace eidetic::core {

enum class DataLocationKind : std::uint8_t { Installed, Portable };

// DataRoot names the data root that DataLocation::resolve chose and the
// top-level paths of the data-folder layout (PRD decision R03). Its accessors
// are the single authoritative implementation of those paths: Settings,
// CaptureStore, HistoryIndex, ThumbnailCache, ExportService, and the log sink
// call them and never append an R03 folder or file name to path() themselves.
// Only DataLocation constructs a DataRoot, so that no module can invent a data
// root. DataRoot creates no folder. tst_DataLocation fails if a DataRoot can be
// constructed elsewhere or if an accessor names a different path.
//
// Every path is absolute and cleaned, uses "/" separators, and has no
// trailing separator.
class DataRoot
{
public:
    [[nodiscard]] QString path() const;
    [[nodiscard]] DataLocationKind kind() const;
    [[nodiscard]] bool isPortable() const;

    // The settings file of the R03 layout.
    [[nodiscard]] QString settingsFilePath() const;
    // The folder of captures.
    [[nodiscard]] QString capturesPath() const;
    // The index file.
    [[nodiscard]] QString indexFilePath() const;
    // The thumbnail cache folder.
    [[nodiscard]] QString thumbnailsPath() const;
    // The folder of temporary files.
    [[nodiscard]] QString tempPath() const;
    // The folder of log files.
    [[nodiscard]] QString logsPath() const;
    // The file that holds the data-folder layout version.
    [[nodiscard]] QString layoutVersionFilePath() const;

    friend bool operator==(const DataRoot &lhs, const DataRoot &rhs) = default;

private:
    friend class DataLocation;

    DataRoot(QString path, DataLocationKind kind);

    QString m_path;
    DataLocationKind m_kind;
};

} // namespace eidetic::core
