// SPDX-License-Identifier: MIT
#pragma once

#include "core/HotkeyBinding.h"

#include <QObject>
#include <QString>

#include <cstdint>

namespace eidetic::platform {

enum class HotkeyRegistrationStatus : std::uint8_t { Registered, Conflict, Invalid };

struct HotkeyRegistrationResult
{
    HotkeyRegistrationStatus status = HotkeyRegistrationStatus::Invalid;
    QString reason;
};

// HotkeyService: register, detect conflicts, rebind, deliver hotkey events
// (PRD module map). The Win32 implementation is in src/platform/win/
// (Tranche 8); FakeHotkeyService in src/platform/fake/ serves tests.
//
// Rule for every implementation: when registerBinding does not return
// HotkeyRegistrationStatus::Registered, the previously registered binding
// stays registered. tst_FakeHotkeyService::keepsPreviousBindingOnConflict
// verifies the rule for the fake.
class HotkeyService : public QObject
{
    Q_OBJECT

public:
    explicit HotkeyService(QObject *parent = nullptr);
    ~HotkeyService() override;

    [[nodiscard]] virtual HotkeyRegistrationResult
    registerBinding(const eidetic::core::HotkeyBinding &binding) = 0;
    virtual void unregister() = 0;

signals:
    void triggered();
};

} // namespace eidetic::platform
