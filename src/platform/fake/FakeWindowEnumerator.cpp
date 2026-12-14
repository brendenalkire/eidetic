// SPDX-License-Identifier: MIT
#include "platform/fake/FakeWindowEnumerator.h"

namespace eidetic::platform {

FakeWindowEnumerator::FakeWindowEnumerator() = default;

FakeWindowEnumerator::~FakeWindowEnumerator() = default;

QList<WindowDescription> FakeWindowEnumerator::snapshotWindows()
{
    ++m_snapshotCount;
    return m_windows;
}

void FakeWindowEnumerator::setWindows(const QList<WindowDescription> &windows)
{
    m_windows = windows;
}

int FakeWindowEnumerator::snapshotCount() const
{
    return m_snapshotCount;
}

} // namespace eidetic::platform
