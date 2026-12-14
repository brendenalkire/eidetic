// SPDX-License-Identifier: MIT
#pragma once

#include <QList>
#include <QRect>
#include <QtTypes>

namespace eidetic::platform {

// One top-level window. windowId is an opaque native window value used for
// identity only; frameBounds is in physical virtual-desktop pixels.
struct WindowDescription
{
    quintptr windowId = 0;
    QRect frameBounds;
    bool isVisible = false;
    bool isMinimized = false;
    bool isCloaked = false;
    qint64 processId = 0;

    friend bool operator==(const WindowDescription &lhs, const WindowDescription &rhs) = default;
};

// WindowEnumerator: snapshot visible windows with frame bounds and z-order
// (PRD module map). The Win32 implementation is in src/platform/win/
// (Tranche 9); FakeWindowEnumerator in src/platform/fake/ serves tests.
class WindowEnumerator
{
public:
    virtual ~WindowEnumerator();

    WindowEnumerator(const WindowEnumerator &) = delete;
    WindowEnumerator &operator=(const WindowEnumerator &) = delete;

    // Returns the top-level windows in z-order, topmost first, unfiltered.
    // The platform-neutral filtering function belongs to Tranche 9.
    [[nodiscard]] virtual QList<WindowDescription> snapshotWindows() = 0;

protected:
    WindowEnumerator() = default;
};

} // namespace eidetic::platform
