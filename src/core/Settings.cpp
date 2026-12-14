// SPDX-License-Identifier: MIT
#include "core/Settings.h"

#include "core/DataRoot.h"
#include "core/UtcTimestamp.h"

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileDevice>
#include <QFileInfo>
#include <QLatin1StringView>
#include <QLockFile>
#include <QLoggingCategory>
#include <QMetaType>
#include <QSaveFile>
#include <QSettings>
#include <QStringView>
#include <QTemporaryDir>
#include <QVariant>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>

namespace eidetic::core {

using namespace Qt::StringLiterals;

namespace {

Q_STATIC_LOGGING_CATEGORY(lcSettings, "eidetic.core.settings")

enum class SettingsKey : std::uint8_t {
    Version,
    HotkeyBinding,
    IngestEnabled,
    PreviewEnabled,
    HistoryCap,
    StartAtLoginEnabled,
    UpdateCheckEnabled,
    UpdateCheckLastCheckedAt,
    FirstRunCompleted,
    GalleryFirstCloseNoticeShown,
};

// The stored text forms of a boolean value.
constexpr QStringView trueText = u"true";
constexpr QStringView falseText = u"false";

struct KeyDeclaration
{
    SettingsKey id;
    QStringView key;
    // The default value in its stored text form.
    QStringView defaultText;
};

// The only declaration of settings keys and default values in the repository
// (tasking decision K03; STYLE-vocabulary.md, "Settings keys"). Every getter
// and setter names its key through SettingsKey and reads its default from
// this table.
constexpr std::array keyTable{
    // D31
    KeyDeclaration{ .id = SettingsKey::Version, .key = u"settings/version", .defaultText = u"1" },
    // D10
    KeyDeclaration{ .id = SettingsKey::HotkeyBinding,
                    .key = u"hotkey/binding",
                    .defaultText = u"Shift+F11" },
    // D06, L17
    KeyDeclaration{
            .id = SettingsKey::IngestEnabled, .key = u"ingest/enabled", .defaultText = falseText },
    // D12
    KeyDeclaration{
            .id = SettingsKey::PreviewEnabled, .key = u"preview/enabled", .defaultText = trueText },
    // D22
    KeyDeclaration{ .id = SettingsKey::HistoryCap, .key = u"history/cap", .defaultText = u"1000" },
    // story 68, R13
    KeyDeclaration{ .id = SettingsKey::StartAtLoginEnabled,
                    .key = u"startAtLogin/enabled",
                    .defaultText = falseText },
    // D14, OQ3
    KeyDeclaration{ .id = SettingsKey::UpdateCheckEnabled,
                    .key = u"updateCheck/enabled",
                    .defaultText = trueText },
    // D14; empty means no update check has run
    KeyDeclaration{ .id = SettingsKey::UpdateCheckLastCheckedAt,
                    .key = u"updateCheck/lastCheckedAt",
                    .defaultText = u"" },
    // L36
    KeyDeclaration{ .id = SettingsKey::FirstRunCompleted,
                    .key = u"firstRun/completed",
                    .defaultText = falseText },
    // R17
    KeyDeclaration{ .id = SettingsKey::GalleryFirstCloseNoticeShown,
                    .key = u"gallery/firstCloseNoticeShown",
                    .defaultText = falseText },
};

constexpr bool tableOrderMatchesSettingsKey()
{
    for (std::size_t i = 0; i < keyTable.size(); ++i) {
        if (static_cast<std::size_t>(keyTable[i].id) != i)
            return false;
    }
    return true;
}
static_assert(tableOrderMatchesSettingsKey(), "keyTable rows must follow SettingsKey order");

const KeyDeclaration &declarationOf(SettingsKey key)
{
    return keyTable[static_cast<std::size_t>(key)];
}

// The file names of the private copies inside the temporary folder of one
// operation. See the comment on Settings in Settings.h.
constexpr auto readCopyName = "read.ini"_L1;
constexpr auto stagedCopyName = "staged.ini"_L1;
constexpr auto checkCopyName = "check.ini"_L1;

QString keyName(SettingsKey key)
{
    return declarationOf(key).key.toString();
}

QString copyPath(const QTemporaryDir &folder, QLatin1StringView name)
{
    return folder.path() + u'/' + name;
}

// Returns the bytes of the file at path, an empty array when no file exists
// there, or std::nullopt when an entry exists there that cannot be read.
std::optional<QByteArray> readFileBytes(const QString &path)
{
    QFile file(path);
    if (!file.exists())
        return QByteArray();
    if (!file.open(QIODevice::ReadOnly))
        return std::nullopt;
    QByteArray bytes = file.readAll();
    if (file.error() != QFileDevice::NoError)
        return std::nullopt;
    return bytes;
}

bool writeFileBytes(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size())
        return false;
    file.close();
    return file.error() == QFileDevice::NoError;
}

// Returns the stored value of key in the private copy at path, or an invalid
// QVariant when the copy does not hold key. This function holds the only
// QSettings::value call in the repository.
QVariant readCopyValue(const QString &path, SettingsKey key)
{
    const QSettings settings(path, QSettings::IniFormat);
    return settings.value(keyName(key));
}

// Returns the text of a stored value, the table default text for an absent
// value, or std::nullopt when QSettings decodes the value as something other
// than text, for example an unquoted comma list.
std::optional<QString> storedTextOf(const QVariant &stored, SettingsKey key)
{
    if (!stored.isValid())
        return declarationOf(key).defaultText.toString();
    if (stored.metaType() != QMetaType::fromType<QString>())
        return std::nullopt;
    return stored.toString();
}

// Returns the stored text of key in the settings file, read from a private
// copy. When the file cannot be read, or the copy cannot be written, logs a
// warning and returns the table default text, as for an absent file.
std::optional<QString> readStoredText(const QString &filePath, SettingsKey key)
{
    const std::optional<QByteArray> bytes = readFileBytes(filePath);
    if (bytes && bytes->isEmpty())
        return declarationOf(key).defaultText.toString();
    const QTemporaryDir folder;
    const QString path = copyPath(folder, readCopyName);
    if (!bytes || !folder.isValid() || !writeFileBytes(path, *bytes)) {
        qCWarning(lcSettings,
                  "The settings file %ls cannot be read; the default value of %ls is used",
                  qUtf16Printable(filePath), qUtf16Printable(keyName(key)));
        return declarationOf(key).defaultText.toString();
    }
    return storedTextOf(readCopyValue(path, key), key);
}

std::optional<bool> parseBoolean(const QString &text)
{
    // QVariant::toBool is not used: it converts every string other than an
    // empty string, "0", and "false" to true (qmetatype.cpp, convertToBool,
    // at Qt v6.12.1), so "garbage" would turn ingest on.
    if (text.compare(trueText, Qt::CaseInsensitive) == 0)
        return true;
    if (text.compare(falseText, Qt::CaseInsensitive) == 0)
        return false;
    return std::nullopt;
}

std::optional<int> parsePositiveInteger(const QString &text)
{
    bool ok = false;
    const int value = text.toInt(&ok, 10);
    if (!ok || value < 1)
        return std::nullopt;
    return value;
}

std::optional<HotkeyBinding> parseHotkeyBinding(const QString &text)
{
    return HotkeyBinding::parse(text);
}

// The outer optional is empty when the text is unreadable; the inner optional
// is empty when no update check has run.
std::optional<std::optional<QDateTime>> parseLastCheckedAt(const QString &text)
{
    if (text.isEmpty())
        return std::optional<std::optional<QDateTime>>(std::in_place);
    std::optional<QDateTime> time = parseUtcTimestamp(text);
    if (!time)
        return std::nullopt;
    return std::optional<std::optional<QDateTime>>(std::in_place, *std::move(time));
}

// Reads key, parses its stored text with parse, and applies the
// unreadable-value policy: a warning and the parsed table default.
template <typename T>
T readValue(const QString &filePath, SettingsKey key, std::optional<T> (*parse)(const QString &))
{
    const std::optional<QString> stored = readStoredText(filePath, key);
    if (stored) {
        if (std::optional<T> value = parse(*stored))
            return *std::move(value);
        qCWarning(lcSettings,
                  "The settings key %ls holds the unreadable value \"%ls\"; the default value "
                  "is used",
                  qUtf16Printable(keyName(key)), qUtf16Printable(*stored));
    } else {
        qCWarning(lcSettings,
                  "The settings key %ls holds a value that is not text; the default value is used",
                  qUtf16Printable(keyName(key)));
    }
    // The table default always parses; a failure is a programmer error.
    std::optional<T> fallback = parse(declarationOf(key).defaultText.toString());
    Q_ASSERT(fallback);
    return *std::move(fallback);
}

// Returns the settings/version text that a write records: the stored version
// when it is readable and greater than Settings::currentVersion, otherwise
// Settings::currentVersion. The version is therefore never lowered. path names
// a private copy.
QString versionTextForWrite(const QString &path)
{
    const std::optional<QString> stored =
            storedTextOf(readCopyValue(path, SettingsKey::Version), SettingsKey::Version);
    if (stored) {
        const std::optional<int> version = parsePositiveInteger(*stored);
        if (version && *version > Settings::currentVersion)
            return QString::number(*version);
    }
    return QString::number(Settings::currentVersion);
}

// Returns current, the text of the settings file, with key set to text and
// settings/version set, or std::nullopt. QSettings writes a private copy, and
// a second private copy confirms the result. The QSettings status is not
// evidence of the write: QSettingsPrivate::setStatus keeps the first error,
// so the FormatError of a malformed file hides a later AccessError
// (qsettings.cpp, at Qt v6.12.1).
std::optional<QByteArray> updatedFileText(const QByteArray &current, SettingsKey key,
                                          const QString &text)
{
    const QTemporaryDir folder;
    const QString stagedPath = copyPath(folder, stagedCopyName);
    if (!folder.isValid() || !writeFileBytes(stagedPath, current))
        return std::nullopt;
    const QString versionText = versionTextForWrite(stagedPath);
    {
        QSettings staged(stagedPath, QSettings::IniFormat);
        staged.setValue(keyName(key), text);
        staged.setValue(keyName(SettingsKey::Version), versionText);
        staged.sync();
    }

    std::optional<QByteArray> updated = readFileBytes(stagedPath);
    const QString checkPath = copyPath(folder, checkCopyName);
    if (!updated || !writeFileBytes(checkPath, *updated))
        return std::nullopt;
    if (readCopyValue(checkPath, key) != QVariant(text)
        || readCopyValue(checkPath, SettingsKey::Version) != QVariant(versionText))
        return std::nullopt;
    return updated;
}

// Writes the stored text of key and the settings/version text. Returns false,
// after a warning, when the settings file was not replaced.
bool writeStoredText(const QString &filePath, SettingsKey key, const QString &text)
{
    const auto failed = [&filePath, key](const char *reason) {
        qCWarning(lcSettings, "The settings key %ls was not written to %ls: %s",
                  qUtf16Printable(keyName(key)), qUtf16Printable(filePath), reason);
        return false;
    };

    // A setter creates the folder of the settings file, as QSettings did
    // (QConfFile::isWritable, qsettings.cpp, at Qt v6.12.1).
    if (!QDir().mkpath(QFileInfo(filePath).absolutePath()))
        return failed("its folder cannot be created");
    // The lock file keeps another writer out between the read and the
    // replacement. QSettings uses the same lock file name.
    QLockFile lock(filePath + u".lock"_s);
    if (!lock.lock())
        return failed("its lock file cannot be created");
    const std::optional<QByteArray> current = readFileBytes(filePath);
    if (!current)
        return failed("the file cannot be read");
    const std::optional<QByteArray> updated = updatedFileText(*current, key, text);
    if (!updated)
        return failed("the new file text cannot be prepared");
    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly) || file.write(*updated) != updated->size()
        || !file.commit())
        return failed("the file cannot be replaced");
    return true;
}

QString booleanText(bool value)
{
    return (value ? trueText : falseText).toString();
}

} // namespace

Settings::Settings(const DataRoot &root) : m_settingsFilePath(root.settingsFilePath()) { }

QStringList Settings::declaredKeys()
{
    QStringList keys;
    keys.reserve(static_cast<qsizetype>(keyTable.size()));
    for (const KeyDeclaration &declaration : keyTable)
        keys.append(declaration.key.toString());
    return keys;
}

HotkeyBinding Settings::hotkeyBinding() const
{
    return readValue(m_settingsFilePath, SettingsKey::HotkeyBinding, &parseHotkeyBinding);
}

bool Settings::setHotkeyBinding(const HotkeyBinding &binding)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::HotkeyBinding, binding.toString());
}

bool Settings::isIngestEnabled() const
{
    return readValue(m_settingsFilePath, SettingsKey::IngestEnabled, &parseBoolean);
}

bool Settings::setIngestEnabled(bool enabled)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::IngestEnabled, booleanText(enabled));
}

bool Settings::isPreviewEnabled() const
{
    return readValue(m_settingsFilePath, SettingsKey::PreviewEnabled, &parseBoolean);
}

bool Settings::setPreviewEnabled(bool enabled)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::PreviewEnabled, booleanText(enabled));
}

int Settings::historyCap() const
{
    return readValue(m_settingsFilePath, SettingsKey::HistoryCap, &parsePositiveInteger);
}

bool Settings::setHistoryCap(int cap)
{
    if (cap < 1) {
        qCWarning(lcSettings, "The history cap %d is below 1; the settings file is not written",
                  cap);
        return false;
    }
    return writeStoredText(m_settingsFilePath, SettingsKey::HistoryCap, QString::number(cap));
}

bool Settings::isStartAtLoginEnabled() const
{
    return readValue(m_settingsFilePath, SettingsKey::StartAtLoginEnabled, &parseBoolean);
}

bool Settings::setStartAtLoginEnabled(bool enabled)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::StartAtLoginEnabled,
                           booleanText(enabled));
}

bool Settings::isUpdateCheckEnabled() const
{
    return readValue(m_settingsFilePath, SettingsKey::UpdateCheckEnabled, &parseBoolean);
}

bool Settings::setUpdateCheckEnabled(bool enabled)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::UpdateCheckEnabled,
                           booleanText(enabled));
}

std::optional<QDateTime> Settings::lastUpdateCheckAt() const
{
    return readValue(m_settingsFilePath, SettingsKey::UpdateCheckLastCheckedAt,
                     &parseLastCheckedAt);
}

bool Settings::setLastUpdateCheckAt(const QDateTime &time)
{
    if (!time.isValid()) {
        qCWarning(lcSettings,
                  "The last update-check time is invalid; the settings file is not written");
        return false;
    }
    return writeStoredText(m_settingsFilePath, SettingsKey::UpdateCheckLastCheckedAt,
                           formatUtcTimestamp(time));
}

bool Settings::isFirstRunCompleted() const
{
    return readValue(m_settingsFilePath, SettingsKey::FirstRunCompleted, &parseBoolean);
}

bool Settings::setFirstRunCompleted(bool completed)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::FirstRunCompleted,
                           booleanText(completed));
}

bool Settings::hasShownGalleryFirstCloseNotice() const
{
    return readValue(m_settingsFilePath, SettingsKey::GalleryFirstCloseNoticeShown, &parseBoolean);
}

bool Settings::setGalleryFirstCloseNoticeShown(bool shown)
{
    return writeStoredText(m_settingsFilePath, SettingsKey::GalleryFirstCloseNoticeShown,
                           booleanText(shown));
}

} // namespace eidetic::core
