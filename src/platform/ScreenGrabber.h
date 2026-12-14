// SPDX-License-Identifier: MIT
#pragma once

#include <QImage>
#include <QList>
#include <QRect>
#include <QString>

#include <optional>

namespace eidetic::platform {

// One monitor of the frozen frame. screenName equals QScreen::name() of the
// same monitor; physicalGeometry is in physical virtual-desktop pixels.
// Tranche 6 may refine this type when it resolves PRD uncertainty U1, and
// records the change.
struct ScreenInfo
{
    QString screenName;
    QRect physicalGeometry;
    qreal scaleFactor = 1.0;

    friend bool operator==(const ScreenInfo &lhs, const ScreenInfo &rhs) = default;
};

// The pixels of every monitor, read at the moment a capture is triggered.
// images[i] holds the pixels of screens[i], and its size equals
// screens[i].physicalGeometry.size(). The window list that PRD decision D20
// snapshots with the frozen frame comes from WindowEnumerator;
// CaptureController (Tranche 7) holds both.
struct FrozenFrame
{
    QList<ScreenInfo> screens;
    QList<QImage> images;
};

// ScreenGrabber: read the frozen frame of every monitor (PRD module map). The
// Win32 implementation is in src/platform/win/ (Tranche 6);
// FakeScreenGrabber in src/platform/fake/ serves tests.
class ScreenGrabber
{
public:
    virtual ~ScreenGrabber();

    ScreenGrabber(const ScreenGrabber &) = delete;
    ScreenGrabber &operator=(const ScreenGrabber &) = delete;

    // Returns std::nullopt when the monitors cannot be read.
    [[nodiscard]] virtual std::optional<FrozenFrame> grabFrozenFrame() = 0;

protected:
    ScreenGrabber() = default;
};

} // namespace eidetic::platform
