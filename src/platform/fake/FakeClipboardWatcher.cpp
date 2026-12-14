// SPDX-License-Identifier: MIT
#include "platform/fake/FakeClipboardWatcher.h"

namespace eidetic::platform {

FakeClipboardWatcher::FakeClipboardWatcher(QObject *parent) : ClipboardWatcher(parent) { }

FakeClipboardWatcher::~FakeClipboardWatcher() = default;

void FakeClipboardWatcher::setWatching(bool watching)
{
    m_watching = watching;
}

bool FakeClipboardWatcher::isWatching() const
{
    return m_watching;
}

void FakeClipboardWatcher::emitChange(const ClipboardChange &change)
{
    if (m_watching)
        emit changed(change);
}

} // namespace eidetic::platform
