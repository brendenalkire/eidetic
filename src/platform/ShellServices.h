// SPDX-License-Identifier: MIT
#pragma once

#include <QString>
#include <QStringList>
#include <QtTypes>

class QWindow;

namespace eidetic::platform {

// ShellServices: Recycle Bin, reveal, open with default application,
// start-at-login, foreground restore, non-activating show (PRD module map).
// The Win32 implementation is in src/platform/win/ (Tranches 11, 15, and 17);
// FakeShellServices in src/platform/fake/ serves tests. Each bool function
// returns false when the operation fails.
class ShellServices
{
public:
    virtual ~ShellServices();

    ShellServices(const ShellServices &) = delete;
    ShellServices &operator=(const ShellServices &) = delete;

    [[nodiscard]] virtual bool moveToRecycleBin(const QStringList &paths) = 0;
    [[nodiscard]] virtual bool revealInFileManager(const QString &path) = 0;
    [[nodiscard]] virtual bool openWithDefaultApplication(const QString &path) = 0;
    [[nodiscard]] virtual bool setStartAtLogin(bool enabled, const QString &executablePath,
                                               const QStringList &arguments) = 0;
    [[nodiscard]] virtual bool isStartAtLoginEnabled() const = 0;
    // An opaque native window value, used for identity only.
    [[nodiscard]] virtual quintptr foregroundWindow() const = 0;
    [[nodiscard]] virtual bool restoreForegroundWindow(quintptr windowId) = 0;
    [[nodiscard]] virtual bool makeNonActivating(QWindow &window) = 0;

protected:
    ShellServices() = default;
};

} // namespace eidetic::platform
