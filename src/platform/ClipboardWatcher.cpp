// SPDX-License-Identifier: MIT
#include "platform/ClipboardWatcher.h"

namespace eidetic::platform {

ClipboardWatcher::ClipboardWatcher(QObject *parent) : QObject(parent) { }

ClipboardWatcher::~ClipboardWatcher() = default;

} // namespace eidetic::platform
