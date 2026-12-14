// SPDX-License-Identifier: MIT
#include "platform/fake/FakeShellServices.h"

namespace eidetic::platform {

FakeShellServices::FakeShellServices() = default;

FakeShellServices::~FakeShellServices() = default;

bool FakeShellServices::moveToRecycleBin(const QStringList &paths)
{
    m_recycledPathLists.append(paths);
    return !m_failing;
}

bool FakeShellServices::revealInFileManager(const QString &path)
{
    m_revealedPaths.append(path);
    return !m_failing;
}

bool FakeShellServices::openWithDefaultApplication(const QString &path)
{
    m_openedPaths.append(path);
    return !m_failing;
}

bool FakeShellServices::setStartAtLogin(bool enabled, const QString &executablePath,
                                        const QStringList &arguments)
{
    m_startAtLoginCalls.append(StartAtLoginCall{
            .enabled = enabled, .executablePath = executablePath, .arguments = arguments });
    if (m_failing)
        return false;
    m_startAtLoginEnabled = enabled;
    return true;
}

bool FakeShellServices::isStartAtLoginEnabled() const
{
    return !m_failing && m_startAtLoginEnabled;
}

quintptr FakeShellServices::foregroundWindow() const
{
    return m_foregroundWindow;
}

bool FakeShellServices::restoreForegroundWindow(quintptr windowId)
{
    m_restoredWindows.append(windowId);
    return !m_failing;
}

bool FakeShellServices::makeNonActivating(QWindow &window)
{
    m_nonActivatingWindows.append(QPointer<QWindow>(&window));
    return !m_failing;
}

void FakeShellServices::setFailing(bool failing)
{
    m_failing = failing;
}

void FakeShellServices::setForegroundWindow(quintptr windowId)
{
    m_foregroundWindow = windowId;
}

QList<QStringList> FakeShellServices::recycledPathLists() const
{
    return m_recycledPathLists;
}

QStringList FakeShellServices::revealedPaths() const
{
    return m_revealedPaths;
}

QStringList FakeShellServices::openedPaths() const
{
    return m_openedPaths;
}

QList<FakeShellServices::StartAtLoginCall> FakeShellServices::startAtLoginCalls() const
{
    return m_startAtLoginCalls;
}

QList<quintptr> FakeShellServices::restoredWindows() const
{
    return m_restoredWindows;
}

QList<QPointer<QWindow>> FakeShellServices::nonActivatingWindows() const
{
    return m_nonActivatingWindows;
}

} // namespace eidetic::platform
