// SPDX-License-Identifier: MIT
#pragma once

#include "platform/ScreenGrabber.h"

#include <optional>

namespace eidetic::platform {

// A ScreenGrabber for tests. It returns the frame given to setFrame, or
// std::nullopt before setFrame, and counts calls.
class FakeScreenGrabber : public ScreenGrabber
{
public:
    FakeScreenGrabber();
    ~FakeScreenGrabber() override;

    [[nodiscard]] std::optional<FrozenFrame> grabFrozenFrame() override;

    void setFrame(std::optional<FrozenFrame> frame);
    [[nodiscard]] int grabCount() const;

private:
    std::optional<FrozenFrame> m_frame;
    int m_grabCount = 0;
};

} // namespace eidetic::platform
