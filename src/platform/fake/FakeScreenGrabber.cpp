// SPDX-License-Identifier: MIT
#include "platform/fake/FakeScreenGrabber.h"

#include <utility>

namespace eidetic::platform {

FakeScreenGrabber::FakeScreenGrabber() = default;

FakeScreenGrabber::~FakeScreenGrabber() = default;

std::optional<FrozenFrame> FakeScreenGrabber::grabFrozenFrame()
{
    ++m_grabCount;
    return m_frame;
}

void FakeScreenGrabber::setFrame(std::optional<FrozenFrame> frame)
{
    m_frame = std::move(frame);
}

int FakeScreenGrabber::grabCount() const
{
    return m_grabCount;
}

} // namespace eidetic::platform
