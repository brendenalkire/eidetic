// SPDX-License-Identifier: MIT
#include "core/HotkeyBinding.h"

#include <QKeyCombination>
#include <QKeySequence>
#include <QList>
#include <QStringList>
#include <QTest>

#include <optional>
#include <utility>

using namespace Qt::StringLiterals;
using eidetic::core::HotkeyBinding;

// Expected values are literals from PRD decision D10 and tasking decision K04.
class TestHotkeyBinding : public QObject
{
    Q_OBJECT

private slots:
    void parsesShiftF11();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void writesCanonicalText_data();
    void writesCanonicalText();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void rejectsInvalidText_data();
    void rejectsInvalidText();
    void fromCombinationRejectsKeypadModifier();
    void fromCombinationRejectsGroupSwitchModifier();
    void fromCombinationRejectsEveryModifierKey();
    void fromCombinationRejectsMissingKey();
    void fromCombinationAcceptsKeyWithoutModifier();
    // NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix
    void roundTripsEveryAcceptedRow_data();
    void roundTripsEveryAcceptedRow();
    void everyAcceptedCombinationRoundTrips();
    void acceptsPunctuationKeys();
};

void TestHotkeyBinding::parsesShiftF11()
{
    const std::optional<HotkeyBinding> binding = HotkeyBinding::parse(u"Shift+F11"_s);
    if (!binding)
        QFAIL("Shift+F11 was rejected");
    QCOMPARE(binding->modifiers(), Qt::KeyboardModifiers(Qt::ShiftModifier));
    QCOMPARE(binding->key(), Qt::Key_F11);
    QCOMPARE(binding->combination(), QKeyCombination(Qt::ShiftModifier, Qt::Key_F11));
    QCOMPARE(binding->toString(), u"Shift+F11"_s);
}

void TestHotkeyBinding::writesCanonicalText_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("canonical");
    QTest::newRow("ctrl+alt+s") << u"ctrl+alt+s"_s << u"Ctrl+Alt+S"_s;
    QTest::newRow("shift+ctrl+meta+alt+a")
            << u"shift+ctrl+meta+alt+a"_s << u"Meta+Ctrl+Alt+Shift+A"_s;
    QTest::newRow("print") << u"print"_s << u"Print"_s;
    QTest::newRow("spaces around plus") << u"Shift + F11"_s << u"Shift+F11"_s;
}

void TestHotkeyBinding::writesCanonicalText()
{
    QFETCH(QString, text);
    QFETCH(QString, canonical);
    const std::optional<HotkeyBinding> binding = HotkeyBinding::parse(text);
    if (!binding)
        QFAIL("an accepted row was rejected");
    QCOMPARE(binding->toString(), canonical);
}

void TestHotkeyBinding::rejectsInvalidText_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("empty") << QString();
    QTest::newRow("spaces") << u"   "_s;
    QTest::newRow("Shift+") << u"Shift+"_s;
    QTest::newRow("Ctrl+Alt") << u"Ctrl+Alt"_s;
    QTest::newRow("Shift") << u"Shift"_s;
    QTest::newRow("Shift+F11, Ctrl+A") << u"Shift+F11, Ctrl+A"_s;
    QTest::newRow("Num+5") << u"Num+5"_s;
    QTest::newRow("Nonsense+Q") << u"Nonsense+Q"_s;
    QTest::newRow("F36") << u"F36"_s;
}

void TestHotkeyBinding::rejectsInvalidText()
{
    QFETCH(QString, text);
    QVERIFY(!HotkeyBinding::parse(text).has_value());
}

void TestHotkeyBinding::fromCombinationRejectsKeypadModifier()
{
    QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination(Qt::KeypadModifier, Qt::Key_5)));
    QVERIFY(!HotkeyBinding::fromCombination(
            QKeyCombination(Qt::ControlModifier | Qt::KeypadModifier, Qt::Key_5)));
}

void TestHotkeyBinding::fromCombinationRejectsGroupSwitchModifier()
{
    QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination(Qt::GroupSwitchModifier, Qt::Key_A)));
}

void TestHotkeyBinding::fromCombinationRejectsEveryModifierKey()
{
    for (const Qt::Key key :
         { Qt::Key_Shift, Qt::Key_Control, Qt::Key_Meta, Qt::Key_Alt, Qt::Key_AltGr,
           Qt::Key_Super_L, Qt::Key_Super_R, Qt::Key_Hyper_L, Qt::Key_Hyper_R }) {
        QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination(Qt::ShiftModifier, key)));
        QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination(key)));
    }
}

void TestHotkeyBinding::fromCombinationRejectsMissingKey()
{
    QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination(Qt::Key_unknown)));
    QVERIFY(!HotkeyBinding::fromCombination(QKeyCombination::fromCombined(0)));
    QVERIFY(!HotkeyBinding::fromCombination(
            QKeyCombination::fromCombined(static_cast<int>(Qt::ShiftModifier))));
}

void TestHotkeyBinding::fromCombinationAcceptsKeyWithoutModifier()
{
    const std::optional<HotkeyBinding> binding =
            HotkeyBinding::fromCombination(QKeyCombination(Qt::Key_Print));
    if (!binding)
        QFAIL("Print was rejected");
    QCOMPARE(binding->modifiers(), Qt::KeyboardModifiers(Qt::NoModifier));
    QCOMPARE(binding->toString(), u"Print"_s);
}

void TestHotkeyBinding::roundTripsEveryAcceptedRow_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("Shift+F11") << u"Shift+F11"_s;
    QTest::newRow("ctrl+alt+s") << u"ctrl+alt+s"_s;
    QTest::newRow("shift+ctrl+meta+alt+a") << u"shift+ctrl+meta+alt+a"_s;
    QTest::newRow("print") << u"print"_s;
    QTest::newRow("spaces around plus") << u"Shift + F11"_s;
}

void TestHotkeyBinding::roundTripsEveryAcceptedRow()
{
    QFETCH(QString, text);
    const std::optional<HotkeyBinding> binding = HotkeyBinding::parse(text);
    if (!binding)
        QFAIL("an accepted row was rejected");
    const std::optional<HotkeyBinding> reparsed = HotkeyBinding::parse(binding->toString());
    if (!reparsed)
        QFAIL("the canonical text was rejected");
    QCOMPARE(*reparsed, *binding);
    QCOMPARE(reparsed->toString(), binding->toString());
}

void TestHotkeyBinding::everyAcceptedCombinationRoundTrips()
{
    // Settings stores a binding as toString and reads it back with parse, so
    // every combination that fromCombination accepts must read back
    // unchanged; otherwise the stored hotkey would revert to the default.
    QList<int> keys;
    for (int key = Qt::Key_Space; key <= Qt::Key_AsciiTilde; ++key)
        keys << key;
    for (int key = Qt::Key_Escape; key <= Qt::Key_Escape + 0x120; ++key)
        keys << key;
    QList<Qt::KeyboardModifiers> modifierSets;
    for (unsigned bits = 0; bits < 16U; ++bits) {
        Qt::KeyboardModifiers modifiers;
        modifiers.setFlag(Qt::ShiftModifier, (bits & 1U) != 0);
        modifiers.setFlag(Qt::ControlModifier, (bits & 2U) != 0);
        modifiers.setFlag(Qt::AltModifier, (bits & 4U) != 0);
        modifiers.setFlag(Qt::MetaModifier, (bits & 8U) != 0);
        modifierSets << modifiers;
    }

    QStringList failures;
    for (const int key : std::as_const(keys)) {
        for (const Qt::KeyboardModifiers modifiers : std::as_const(modifierSets)) {
            const QKeyCombination combination(modifiers, static_cast<Qt::Key>(key));
            const std::optional<HotkeyBinding> binding =
                    HotkeyBinding::fromCombination(combination);
            if (!binding)
                continue;
            const std::optional<HotkeyBinding> reparsed = HotkeyBinding::parse(binding->toString());
            if (!reparsed || *reparsed != *binding) {
                // One entry per key keeps the message short.
                failures << u"0x%1 as \"%2\""_s.arg(key, 0, 16).arg(binding->toString());
                break;
            }
        }
    }
    QVERIFY2(failures.isEmpty(), qPrintable(failures.join(u"; "_s)));
}

void TestHotkeyBinding::acceptsPunctuationKeys()
{
    for (const QKeyCombination combination : { QKeyCombination(Qt::ControlModifier, Qt::Key_Comma),
                                               QKeyCombination(Qt::ControlModifier, Qt::Key_Plus),
                                               QKeyCombination(Qt::ShiftModifier, Qt::Key_Comma),
                                               QKeyCombination(Qt::ControlModifier, Qt::Key_Space),
                                               QKeyCombination(Qt::AltModifier, Qt::Key_Minus) }) {
        const std::optional<HotkeyBinding> binding = HotkeyBinding::fromCombination(combination);
        QVERIFY2(binding.has_value(),
                 qPrintable(QKeySequence(combination).toString(QKeySequence::PortableText)));
    }
}

QTEST_GUILESS_MAIN(TestHotkeyBinding)
#include "tst_HotkeyBinding.moc"
