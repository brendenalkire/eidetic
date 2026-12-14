// SPDX-License-Identifier: MIT
#pragma once

#include <QObject>

namespace eidetic::platform {

// One clipboard change. excludedFromMonitoring reports the clipboard format
// ExcludeClipboardContentFromMonitorProcessing; excludedFromHistory reports
// the format CanIncludeInClipboardHistory with value zero (PRD decision R08;
// Tranche 16 verifies the format names). How ClipboardIngestor reads the image
// of a change is decided in Tranche 16. That tranche may extend this type and
// must record the change, because CI gate G8 (rule clipboard-access) blocks
// clipboard() outside the ClipboardPublisher files.
struct ClipboardChange
{
    bool excludedFromMonitoring = false;
    bool excludedFromHistory = false;

    friend bool operator==(const ClipboardChange &lhs, const ClipboardChange &rhs) = default;
};

// ClipboardWatcher: deliver clipboard change notifications and exclusion flags
// (PRD module map). The Win32 implementation is in src/platform/win/
// (Tranche 16); FakeClipboardWatcher in src/platform/fake/ serves tests.
//
// Rule for every implementation: changed is emitted only while watching is
// on, and watching starts off. tst_FakeClipboardWatcher::emitsOnlyWhileWatching
// verifies the rule for the fake.
class ClipboardWatcher : public QObject
{
    Q_OBJECT

public:
    explicit ClipboardWatcher(QObject *parent = nullptr);
    ~ClipboardWatcher() override;

    virtual void setWatching(bool watching) = 0;
    [[nodiscard]] virtual bool isWatching() const = 0;

signals:
    // The parameter type is fully qualified, because a queued connection
    // matches it by its normalized text.
    void changed(const eidetic::platform::ClipboardChange &change);
};

} // namespace eidetic::platform
