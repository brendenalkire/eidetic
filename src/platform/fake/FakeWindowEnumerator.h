// SPDX-License-Identifier: MIT
#pragma once

#include "platform/WindowEnumerator.h"

#include <QList>

namespace eidetic::platform {

// A WindowEnumerator for tests. It returns the list given to setWindows, in
// the given order, and counts calls.
class FakeWindowEnumerator : public WindowEnumerator
{
public:
    FakeWindowEnumerator();
    ~FakeWindowEnumerator() override;

    [[nodiscard]] QList<WindowDescription> snapshotWindows() override;

    void setWindows(const QList<WindowDescription> &windows);
    [[nodiscard]] int snapshotCount() const;

private:
    QList<WindowDescription> m_windows;
    int m_snapshotCount = 0;
};

} // namespace eidetic::platform
