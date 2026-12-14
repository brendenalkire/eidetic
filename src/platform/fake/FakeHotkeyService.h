// SPDX-License-Identifier: MIT
#pragma once

#include "core/HotkeyBinding.h"
#include "platform/HotkeyService.h"

#include <QList>
#include <QObject>

#include <optional>

namespace eidetic::platform {

// A HotkeyService for tests. It returns the result given to setNextResult
// (Registered until changed) for every registration attempt, records every
// attempted binding in order, and keeps the previous binding when the result
// is not Registered, as the HotkeyService rule requires.
class FakeHotkeyService : public HotkeyService
{
    Q_OBJECT

public:
    explicit FakeHotkeyService(QObject *parent = nullptr);
    ~FakeHotkeyService() override;

    [[nodiscard]] HotkeyRegistrationResult
    registerBinding(const eidetic::core::HotkeyBinding &binding) override;
    void unregister() override;

    void setNextResult(const HotkeyRegistrationResult &result);
    [[nodiscard]] QList<eidetic::core::HotkeyBinding> registrationAttempts() const;
    [[nodiscard]] std::optional<eidetic::core::HotkeyBinding> registeredBinding() const;
    void emitTriggered();

private:
    HotkeyRegistrationResult m_nextResult;
    QList<eidetic::core::HotkeyBinding> m_attempts;
    std::optional<eidetic::core::HotkeyBinding> m_registered;
};

} // namespace eidetic::platform
