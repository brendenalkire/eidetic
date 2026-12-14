# SPDX-License-Identifier: MIT
"""CI gate G8 (`ownership-check`).

The table `RULES` is the single authoritative implementation of the TD15
responsibility rules of the tranche plan. Each rule names a source pattern and
the exact repository-relative files that may contain it. The CI job
`ownership-check` runs this script; no other script or workflow step holds
these tokens. The self-test `tests/checks/test_ownership_check.py` runs it
against one planted-violation fixture tree per rule, plus a decoy file with
the same name as an allowed file in another directory, and fails if any tree
passes.

The script scans the project C++ files under `src/` only (tests may construct
`QSettings` or read the clipboard to inspect results), after
`cpp_source.strip_comments_and_strings`, so that comments and string literals
never match. Allowed files are exact paths, never file-name stems or globs.

A later tranche that moves an allowed file updates `RULES`, the passing
fixture, and the self-test in the same task, and records the reason.

Output: one line `<path>:<line>: <rule>: <token> is allowed only in <paths>`
per violation. Exit status: 0 when no violation exists, 1 when any violation
exists, and 2 when `src/` is missing or no file is selected.
"""

from __future__ import annotations

import argparse
import dataclasses
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from cpp_source import iter_project_cpp_files, strip_comments_and_strings  # noqa: E402

EXIT_OK = 0
EXIT_VIOLATIONS = 1
EXIT_NO_INPUT = 2


@dataclasses.dataclass(frozen=True)
class Rule:
    identifier: str
    pattern: re.Pattern[str]
    allowed_paths: tuple[str, ...]


_UPDATE_CHECKER = ("src/app/UpdateChecker.h", "src/app/UpdateChecker.cpp")
_CLIPBOARD_PUBLISHER = ("src/core/ClipboardPublisher.h",
                        "src/core/ClipboardPublisher.cpp")
_SETTINGS = ("src/core/Settings.h", "src/core/Settings.cpp")
_DATA_LOCATION = ("src/core/DataLocation.h", "src/core/DataLocation.cpp")
_WIN32_HOTKEY_SERVICE = ("src/platform/win/Win32HotkeyService.h",
                         "src/platform/win/Win32HotkeyService.cpp")

RULES: tuple[Rule, ...] = (
    Rule("network", re.compile(r"\bQNetworkAccessManager\b"), _UPDATE_CHECKER),
    Rule("clipboard-type", re.compile(r"\bQClipboard\b"), _CLIPBOARD_PUBLISHER),
    # Blocks a write through a local variable that holds the clipboard, so
    # that `clipboard-write` need not match bare `setText(` calls.
    Rule("clipboard-access", re.compile(r"\bclipboard\s*\(\s*\)"), _CLIPBOARD_PUBLISHER),
    Rule("clipboard-write",
         re.compile(r"\bclipboard\s*\(\s*\)\s*->\s*"
                    r"(?:setMimeData|setImage|setPixmap|setText|clear)\s*\("),
         _CLIPBOARD_PUBLISHER),
    Rule("settings", re.compile(r"\bQSettings\b"), _SETTINGS),
    Rule("standard-paths", re.compile(r"\bQStandardPaths\b"), _DATA_LOCATION),
    Rule("hotkey", re.compile(r"\bRegisterHotKey\b"), _WIN32_HOTKEY_SERVICE),
)


def check_file(root: pathlib.Path, relative: str) -> list[str]:
    raw = (root / relative).read_text(encoding="utf-8", errors="replace")
    text = strip_comments_and_strings(raw)
    violations: list[str] = []
    for rule in RULES:
        if relative in rule.allowed_paths:
            continue
        for match in rule.pattern.finditer(text):
            line = text.count("\n", 0, match.start()) + 1
            token = " ".join(match.group(0).split())
            violations.append(
                f"{relative}:{line}: {rule.identifier}: {token} is allowed only in "
                f"{', '.join(rule.allowed_paths)}")
    return violations


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="ownership-check (G8)")
    parser.add_argument("--root", required=True, type=pathlib.Path,
                        help="repository root to check")
    args = parser.parse_args(argv)
    root: pathlib.Path = args.root
    if not (root / "src").is_dir():
        print(f"ownership-check: no src/ directory under {root}")
        return EXIT_NO_INPUT
    files = list(iter_project_cpp_files(root, ("src",)))
    if not files:
        print(f"ownership-check: no project C++ files under {root}")
        return EXIT_NO_INPUT
    violations: list[str] = []
    for relative in files:
        violations.extend(check_file(root, relative))
    for line in violations:
        print(line)
    if violations:
        return EXIT_VIOLATIONS
    print(f"ownership-check: {len(files)} files checked, no violation")
    return EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
