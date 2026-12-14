// SPDX-License-Identifier: MIT
#pragma once

#include "core/HotkeyBinding.h"

#include <QDateTime>
#include <QString>
#include <QStringList>

#include <optional>

namespace eidetic::core {

class DataRoot;

// Settings is the sole reader and writer of settings keys and defaults (PRD
// module map). It is the only code that constructs QSettings (CI gate G8,
// rule settings), and the key table in Settings.cpp is the only declaration of
// settings keys and default values. The composition root, HotkeyDialog,
// SettingsDialog, FirstRunDialog, UpdateChecker, and GalleryWindow read and
// write settings only through the typed accessors below and hold no default of
// their own. tst_Settings fails if a key, a default, or a policy below changes.
//
// The file is DataRoot::settingsFilePath(), in INI format. Settings opens
// QSettings only on a private copy of that file in a new temporary folder,
// never on the file itself. Qt keeps one cached QConfFile per file path for
// the life of the process. After a failed write, that entry keeps the
// unwritten values: later QSettings objects on the path read them, and a
// later sync, even one made by a getter, writes them (qsettings.cpp,
// QConfFileSettingsPrivate::syncConfFile and ~QConfFileSettingsPrivate, at Qt
// v6.12.1). A path that no other operation uses gives each operation its own
// entry. A setter prepares the new file text on one copy, confirms it on a
// second copy, and replaces the file with QSaveFile; its return value is the
// result of that replacement.
//
// Unreadable-value policy: when the stored text of a key is unreadable, the
// getter logs a warning that names the key and the stored text, and returns
// the key's default; it does not rewrite the file. Ingest is therefore off
// unless ingest/enabled holds true.
//
// Each setter also writes settings/version: the stored version when it is
// readable and greater than currentVersion, otherwise currentVersion, so the
// version is never lowered. A setter returns false, after a warning, when the
// file could not be replaced; the file and every later read are then
// unchanged. A setter creates the folder of the file when it does not exist.
// Keys that Settings does not declare are kept.
class Settings
{
public:
    static constexpr int currentVersion = 1;

    explicit Settings(const DataRoot &root);

    // Returns the declared settings keys in table order.
    [[nodiscard]] static QStringList declaredKeys();

    [[nodiscard]] HotkeyBinding hotkeyBinding() const;
    [[nodiscard]] bool setHotkeyBinding(const HotkeyBinding &binding);

    [[nodiscard]] bool isIngestEnabled() const;
    [[nodiscard]] bool setIngestEnabled(bool enabled);

    [[nodiscard]] bool isPreviewEnabled() const;
    [[nodiscard]] bool setPreviewEnabled(bool enabled);

    [[nodiscard]] int historyCap() const;
    // Returns false without writing when cap is below 1.
    [[nodiscard]] bool setHistoryCap(int cap);

    [[nodiscard]] bool isStartAtLoginEnabled() const;
    [[nodiscard]] bool setStartAtLoginEnabled(bool enabled);

    [[nodiscard]] bool isUpdateCheckEnabled() const;
    [[nodiscard]] bool setUpdateCheckEnabled(bool enabled);

    // Returns std::nullopt when no update check has run.
    [[nodiscard]] std::optional<QDateTime> lastUpdateCheckAt() const;
    // Returns false without writing when time is invalid.
    [[nodiscard]] bool setLastUpdateCheckAt(const QDateTime &time);

    [[nodiscard]] bool isFirstRunCompleted() const;
    [[nodiscard]] bool setFirstRunCompleted(bool completed);

    [[nodiscard]] bool hasShownGalleryFirstCloseNotice() const;
    [[nodiscard]] bool setGalleryFirstCloseNoticeShown(bool shown);

private:
    QString m_settingsFilePath;
};

} // namespace eidetic::core
