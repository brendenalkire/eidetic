// SPDX-License-Identifier: MIT
#include "core/HotkeyBinding.h"

#include <QKeySequence>

#include <algorithm>
#include <array>

namespace eidetic::core {

namespace {

constexpr Qt::KeyboardModifiers allowedModifiers =
        Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;

constexpr std::array modifierKeys{ Qt::Key_Shift,   Qt::Key_Control, Qt::Key_Meta,
                                   Qt::Key_Alt,     Qt::Key_AltGr,   Qt::Key_Super_L,
                                   Qt::Key_Super_R, Qt::Key_Hyper_L, Qt::Key_Hyper_R };

bool isModifierKey(Qt::Key key)
{
    return std::ranges::find(modifierKeys, key) != modifierKeys.end();
}

// Returns true when the portable text of combination reads back as
// combination. Settings stores a binding as toString and reads it with parse,
// so a combination without such text could not be stored. Key values that no
// key event produces, such as a lowercase letter or a value between the named
// keys, fail this test (qkeysequence.cpp, encodeString, at Qt v6.12.1).
bool hasStableText(QKeyCombination combination)
{
    const QKeySequence reread =
            QKeySequence::fromString(QKeySequence(combination).toString(QKeySequence::PortableText),
                                     QKeySequence::PortableText);
    return reread.count() == 1 && reread[0] == combination;
}

} // namespace

HotkeyBinding::HotkeyBinding(QKeyCombination combination) : m_combination(combination) { }

std::optional<HotkeyBinding> HotkeyBinding::parse(const QString &text)
{
    // QKeySequence reads text of spaces only as Qt::Key_Space, because it
    // trims the key name to its last character (qkeysequence.cpp,
    // decodeString, at Qt v6.12.1). Such text names no key.
    if (text.trimmed().isEmpty())
        return std::nullopt;
    const QKeySequence sequence = QKeySequence::fromString(text, QKeySequence::PortableText);
    if (sequence.count() != 1)
        return std::nullopt;
    return fromCombination(sequence[0]);
}

std::optional<HotkeyBinding> HotkeyBinding::fromCombination(QKeyCombination combination)
{
    if ((combination.keyboardModifiers() & ~allowedModifiers) != Qt::NoModifier)
        return std::nullopt;
    // A key value of zero names no key; QKeyCombination::fromCombined(0)
    // produces it.
    const Qt::Key key = combination.key();
    if (static_cast<int>(key) == 0 || key == Qt::Key_unknown || isModifierKey(key)
        || !hasStableText(combination))
        return std::nullopt;
    return HotkeyBinding(combination);
}

QKeyCombination HotkeyBinding::combination() const
{
    return m_combination;
}

Qt::KeyboardModifiers HotkeyBinding::modifiers() const
{
    return m_combination.keyboardModifiers();
}

Qt::Key HotkeyBinding::key() const
{
    return m_combination.key();
}

QString HotkeyBinding::toString() const
{
    return QKeySequence(m_combination).toString(QKeySequence::PortableText);
}

} // namespace eidetic::core
