// SPDX-License-Identifier: MIT
#pragma once

#include <QKeyCombination>
#include <QString>

#include <optional>

namespace eidetic::core {

// HotkeyBinding holds one key combination of the global hotkey. parse,
// fromCombination, and toString are the single authoritative implementation
// of the binding text, which is the Qt portable text form, for example
// Shift+F11. Settings stores the hotkey/binding value through them; the
// platform interface HotkeyService receives a HotkeyBinding. No other code
// parses or writes binding text. HotkeyBinding holds no default binding: the
// default Shift+F11 exists only in the Settings key table. tst_HotkeyBinding
// fails if the accepted set or the written text changes.
class HotkeyBinding
{
public:
    // Accepts text that QKeySequence::fromString with
    // QKeySequence::PortableText reads as exactly one key combination that
    // fromCombination accepts. Lowercase text and spaces around the plus signs
    // are accepted; text without any character other than spaces is rejected.
    [[nodiscard]] static std::optional<HotkeyBinding> parse(const QString &text);

    // Accepts a combination whose modifiers lie within Shift, Ctrl, Alt, and
    // Meta, whose key is not zero, not Qt::Key_unknown, and not a modifier
    // key, and whose portable text parse reads back as the same combination.
    [[nodiscard]] static std::optional<HotkeyBinding> fromCombination(QKeyCombination combination);

    [[nodiscard]] QKeyCombination combination() const;
    [[nodiscard]] Qt::KeyboardModifiers modifiers() const;
    [[nodiscard]] Qt::Key key() const;

    // Returns the canonical portable text. The modifier order is Meta, Ctrl,
    // Alt, Shift on every platform (qkeysequence.cpp, encodeString, at Qt
    // v6.12.1).
    [[nodiscard]] QString toString() const;

    friend bool operator==(const HotkeyBinding &lhs, const HotkeyBinding &rhs) = default;

private:
    explicit HotkeyBinding(QKeyCombination combination);

    QKeyCombination m_combination;
};

} // namespace eidetic::core
