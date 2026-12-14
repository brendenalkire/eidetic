// SPDX-License-Identifier: MIT
#pragma once

#include "platform/ShellServices.h"

#include <QList>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QWindow>
#include <QtTypes>

namespace eidetic::platform {

// A ShellServices for tests. It records every call in order and returns the
// foreground window value given to setForegroundWindow. setFailing(true) makes
// every bool function return false while it still records the call.
// isStartAtLoginEnabled reports the last setStartAtLogin value that succeeded.
class FakeShellServices : public ShellServices
{
public:
    struct StartAtLoginCall
    {
        bool enabled = false;
        QString executablePath;
        QStringList arguments;

        friend bool operator==(const StartAtLoginCall &lhs, const StartAtLoginCall &rhs) = default;
    };

    FakeShellServices();
    ~FakeShellServices() override;

    [[nodiscard]] bool moveToRecycleBin(const QStringList &paths) override;
    [[nodiscard]] bool revealInFileManager(const QString &path) override;
    [[nodiscard]] bool openWithDefaultApplication(const QString &path) override;
    [[nodiscard]] bool setStartAtLogin(bool enabled, const QString &executablePath,
                                       const QStringList &arguments) override;
    [[nodiscard]] bool isStartAtLoginEnabled() const override;
    [[nodiscard]] quintptr foregroundWindow() const override;
    [[nodiscard]] bool restoreForegroundWindow(quintptr windowId) override;
    [[nodiscard]] bool makeNonActivating(QWindow &window) override;

    void setFailing(bool failing);
    void setForegroundWindow(quintptr windowId);

    [[nodiscard]] QList<QStringList> recycledPathLists() const;
    [[nodiscard]] QStringList revealedPaths() const;
    [[nodiscard]] QStringList openedPaths() const;
    [[nodiscard]] QList<StartAtLoginCall> startAtLoginCalls() const;
    [[nodiscard]] QList<quintptr> restoredWindows() const;
    [[nodiscard]] QList<QPointer<QWindow>> nonActivatingWindows() const;

private:
    bool m_failing = false;
    bool m_startAtLoginEnabled = false;
    quintptr m_foregroundWindow = 0;
    QList<QStringList> m_recycledPathLists;
    QStringList m_revealedPaths;
    QStringList m_openedPaths;
    QList<StartAtLoginCall> m_startAtLoginCalls;
    QList<quintptr> m_restoredWindows;
    QList<QPointer<QWindow>> m_nonActivatingWindows;
};

} // namespace eidetic::platform
