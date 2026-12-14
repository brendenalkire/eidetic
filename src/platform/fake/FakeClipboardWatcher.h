// SPDX-License-Identifier: MIT
#pragma once

#include "platform/ClipboardWatcher.h"

#include <QObject>

namespace eidetic::platform {

// A ClipboardWatcher for tests. It stores the watching state, which starts
// off. emitChange emits changed only while watching is on, as the
// ClipboardWatcher rule requires.
class FakeClipboardWatcher : public ClipboardWatcher
{
    Q_OBJECT

public:
    explicit FakeClipboardWatcher(QObject *parent = nullptr);
    ~FakeClipboardWatcher() override;

    void setWatching(bool watching) override;
    [[nodiscard]] bool isWatching() const override;

    void emitChange(const ClipboardChange &change);

private:
    bool m_watching = false;
};

} // namespace eidetic::platform
