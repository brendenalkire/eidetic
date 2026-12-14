// SPDX-License-Identifier: MIT
#include "platform/fake/FakeHotkeyService.h"

#include "core/HotkeyBinding.h"
#include "platform/HotkeyService.h"

#include <QSignalSpy>
#include <QTest>

#include <optional>

using namespace Qt::StringLiterals;
using eidetic::core::HotkeyBinding;
using eidetic::platform::FakeHotkeyService;
using eidetic::platform::HotkeyRegistrationResult;
using eidetic::platform::HotkeyRegistrationStatus;
using eidetic::platform::HotkeyService;

namespace {

HotkeyBinding bindingOf(const QString &text)
{
    const std::optional<HotkeyBinding> binding = HotkeyBinding::parse(text);
    if (!binding)
        qFatal("The test binding %ls was rejected", qUtf16Printable(text));
    return *binding;
}

} // namespace

class TestFakeHotkeyService : public QObject
{
    Q_OBJECT

private slots:
    void registersAndRecordsAttempts();
    void keepsPreviousBindingOnConflict();
    void unregisterClearsBinding();
    void emitsTriggeredThroughInterface();
};

void TestFakeHotkeyService::registersAndRecordsAttempts()
{
    FakeHotkeyService fake;
    HotkeyService &service = fake;
    const HotkeyRegistrationResult result = service.registerBinding(bindingOf(u"Shift+F11"_s));
    QCOMPARE(result.status, HotkeyRegistrationStatus::Registered);
    QCOMPARE(fake.registeredBinding(), std::optional<HotkeyBinding>(bindingOf(u"Shift+F11"_s)));
    QCOMPARE(fake.registrationAttempts(), QList<HotkeyBinding>{ bindingOf(u"Shift+F11"_s) });
}

void TestFakeHotkeyService::keepsPreviousBindingOnConflict()
{
    FakeHotkeyService fake;
    HotkeyService &service = fake;
    QCOMPARE(service.registerBinding(bindingOf(u"Shift+F11"_s)).status,
             HotkeyRegistrationStatus::Registered);

    fake.setNextResult({ .status = HotkeyRegistrationStatus::Conflict,
                         .reason = u"held by another application"_s });
    const HotkeyRegistrationResult conflict = service.registerBinding(bindingOf(u"Ctrl+Alt+S"_s));
    QCOMPARE(conflict.status, HotkeyRegistrationStatus::Conflict);
    QCOMPARE(conflict.reason, u"held by another application"_s);
    QCOMPARE(fake.registeredBinding(), std::optional<HotkeyBinding>(bindingOf(u"Shift+F11"_s)));

    fake.setNextResult({ .status = HotkeyRegistrationStatus::Invalid, .reason = u"unusable"_s });
    QCOMPARE(service.registerBinding(bindingOf(u"Print"_s)).status,
             HotkeyRegistrationStatus::Invalid);
    QCOMPARE(fake.registeredBinding(), std::optional<HotkeyBinding>(bindingOf(u"Shift+F11"_s)));

    const QList<HotkeyBinding> attempts{ bindingOf(u"Shift+F11"_s), bindingOf(u"Ctrl+Alt+S"_s),
                                         bindingOf(u"Print"_s) };
    QCOMPARE(fake.registrationAttempts(), attempts);
}

void TestFakeHotkeyService::unregisterClearsBinding()
{
    FakeHotkeyService fake;
    HotkeyService &service = fake;
    QCOMPARE(service.registerBinding(bindingOf(u"Shift+F11"_s)).status,
             HotkeyRegistrationStatus::Registered);
    service.unregister();
    QVERIFY(!fake.registeredBinding().has_value());
}

void TestFakeHotkeyService::emitsTriggeredThroughInterface()
{
    FakeHotkeyService fake;
    HotkeyService &service = fake;
    const QSignalSpy spy(&service, &HotkeyService::triggered);
    QVERIFY(spy.isValid());
    fake.emitTriggered();
    fake.emitTriggered();
    QCOMPARE(spy.count(), 2);
}

QTEST_GUILESS_MAIN(TestFakeHotkeyService)
#include "tst_FakeHotkeyService.moc"
