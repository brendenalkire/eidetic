// SPDX-License-Identifier: MIT
#include "platform/fake/FakeHotkeyService.h"

namespace eidetic::platform {

FakeHotkeyService::FakeHotkeyService(QObject *parent)
    : HotkeyService(parent),
      m_nextResult{ .status = HotkeyRegistrationStatus::Registered, .reason = { } }
{
}

FakeHotkeyService::~FakeHotkeyService() = default;

HotkeyRegistrationResult
FakeHotkeyService::registerBinding(const eidetic::core::HotkeyBinding &binding)
{
    m_attempts.append(binding);
    if (m_nextResult.status == HotkeyRegistrationStatus::Registered)
        m_registered = binding;
    return m_nextResult;
}

void FakeHotkeyService::unregister()
{
    m_registered.reset();
}

void FakeHotkeyService::setNextResult(const HotkeyRegistrationResult &result)
{
    m_nextResult = result;
}

QList<eidetic::core::HotkeyBinding> FakeHotkeyService::registrationAttempts() const
{
    return m_attempts;
}

std::optional<eidetic::core::HotkeyBinding> FakeHotkeyService::registeredBinding() const
{
    return m_registered;
}

void FakeHotkeyService::emitTriggered()
{
    emit triggered();
}

} // namespace eidetic::platform
