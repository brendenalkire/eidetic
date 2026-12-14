# SPDX-License-Identifier: MIT
"""CI gate G5 (`platform-leak-check`).

This script is the single authoritative implementation of the "Platform
confinement" rules of `STYLE-cpp.md`. The CI job `platform-leak-check` runs
it; no other script or workflow step tests for Win32 headers. The self-test
`tests/checks/test_platform_leak_check.py` runs it against one
planted-violation fixture tree per rule variant and fails if any tree passes.

The script scans the project C++ files under `src/` and `tests/` that
`cpp_source.iter_project_cpp_files` selects, except files in
`EXEMPT_DIRECTORIES`, after `cpp_source.strip_comments_and_strings`. Rules:

- `angle-include`: each target of `#include <X>`, `#include_next <X>`,
  `#import <X>`, and `__has_include(<X>)` is a C++20 standard library header
  or C compatibility header from `STANDARD_HEADERS`, or a public Qt header.
  The rule is an allowlist: a Win32 header fails because it is not listed.
- `quoted-include`: each target of `#include "X"` resolves to a file inside
  the repository, relative to the including file's directory, `src/`, or
  `tests/`, or matches a generated file name. A target inside
  `src/platform/win/` may be included only from `src/main.cpp` and from files
  under `src/app/`, the composition root that wires the Win32
  implementations.
- `win32-declaration`: the tokens `__declspec(dllimport)`, `WINAPI`, and
  `__stdcall` do not appear.
- `link-pragma`: `#pragma comment` (or `__pragma(comment`) does not appear.

Output: one line `<path>:<line>: <rule>: <detail>` per violation.
Exit status: 0 when no violation exists, 1 when any violation exists, and 2
when `src/` is missing or no file is selected.
"""

from __future__ import annotations

import argparse
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from cpp_source import iter_project_cpp_files, strip_comments_and_strings  # noqa: E402

EXIT_OK = 0
EXIT_VIOLATIONS = 1
EXIT_NO_INPUT = 2

EXEMPT_DIRECTORIES: tuple[str, ...] = (
    "src/platform/win/",
    "tests/platform/win/",
    "tests/helpers/win/",
)

# Only these files may include headers from the Win32 implementation directory.
WIN32_IMPLEMENTATION_DIRECTORY = "src/platform/win/"
WIN32_IMPLEMENTATION_INCLUDERS_FILES: tuple[str, ...] = ("src/main.cpp",)
WIN32_IMPLEMENTATION_INCLUDERS_DIRECTORIES: tuple[str, ...] = ("src/app/",)

# C++20 standard library headers ([headers], tables 24 and 25) and the C
# headers that C++20 keeps for compatibility ([depr.c.headers]).
STANDARD_HEADERS: frozenset[str] = frozenset({
    "algorithm", "any", "array", "atomic", "barrier", "bit", "bitset",
    "charconv", "chrono", "codecvt", "compare", "complex", "concepts",
    "condition_variable", "coroutine", "deque", "exception", "execution",
    "filesystem", "format", "forward_list", "fstream", "functional", "future",
    "initializer_list", "iomanip", "ios", "iosfwd", "iostream", "istream",
    "iterator", "latch", "limits", "list", "locale", "map", "memory",
    "memory_resource", "mutex", "new", "numbers", "numeric", "optional",
    "ostream", "queue", "random", "ranges", "ratio", "regex",
    "scoped_allocator", "semaphore", "set", "shared_mutex", "source_location",
    "span", "sstream", "stack", "stdexcept", "stop_token", "streambuf",
    "string", "string_view", "strstream", "syncstream", "system_error",
    "thread", "tuple", "type_traits", "typeindex", "typeinfo",
    "unordered_map", "unordered_set", "utility", "valarray", "variant",
    "vector", "version",
    "cassert", "ccomplex", "cctype", "cerrno", "cfenv", "cfloat", "cinttypes",
    "ciso646", "climits", "clocale", "cmath", "csetjmp", "csignal",
    "cstdalign", "cstdarg", "cstdbool", "cstddef", "cstdint", "cstdio",
    "cstdlib", "cstring", "ctgmath", "ctime", "cuchar", "cwchar", "cwctype",
    "assert.h", "complex.h", "ctype.h", "errno.h", "fenv.h", "float.h",
    "inttypes.h", "iso646.h", "limits.h", "locale.h", "math.h", "setjmp.h",
    "signal.h", "stdalign.h", "stdarg.h", "stdbool.h", "stddef.h", "stdint.h",
    "stdio.h", "stdlib.h", "string.h", "tgmath.h", "time.h", "uchar.h",
    "wchar.h", "wctype.h",
})

_PUBLIC_QT_HEADER = re.compile(
    r"Q[A-Za-z0-9]*"
    r"|Qt[A-Za-z0-9]+"
    r"|Qt[A-Za-z0-9]+/Q[A-Za-z0-9]*"
    r"|Qt[A-Za-z0-9]+/q[a-z0-9_]*\.h"
    r"|q[a-z0-9_]*\.h")

_DIRECTIVE = re.compile(
    r'^[ \t]*#[ \t]*(?P<directive>include_next|include|import)[ \t]*'
    r'(?:<(?P<angle>[^>\n]*)>|"(?P<quoted>[^"\n]*)")',
    re.MULTILINE)
_HAS_INCLUDE = re.compile(r"\b__has_include(?:_next)?\s*\(\s*<(?P<angle>[^>\n]*)>")
_WIN32_DECLARATION = re.compile(
    r"\b__declspec\s*\(\s*dllimport\s*\)|\bWINAPI\b|\b__stdcall\b")
_LINK_PRAGMA = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+comment\b|\b__pragma\s*\(\s*comment\b",
    re.MULTILINE)
_GENERATED_NAME = re.compile(
    r"[A-Za-z0-9_]+\.moc|moc_[A-Za-z0-9_]+\.cpp|ui_[A-Za-z0-9_]+\.h")


def is_public_qt_header(target: str) -> bool:
    if _PUBLIC_QT_HEADER.fullmatch(target) is None:
        return False
    segments = target.split("/")
    file_name = segments[-1].lower()
    if file_name == "qt_windows.h" or file_name.endswith("_win.h"):
        return False
    return not any(segment in ("private", "qpa") for segment in segments[:-1])


def _line_of(text: str, offset: int) -> int:
    return text.count("\n", 0, offset) + 1


def _may_include_win32_implementation(relative: str) -> bool:
    return (relative in WIN32_IMPLEMENTATION_INCLUDERS_FILES
            or relative.startswith(WIN32_IMPLEMENTATION_INCLUDERS_DIRECTORIES))


def _resolve_quoted(root: pathlib.Path, relative: str,
                    target: str) -> pathlib.Path | None:
    """Return the repository file that a quoted include names, or None."""
    resolved_root = root.resolve()
    including_directory = (root / relative).parent
    for base in (including_directory, root / "src", root / "tests"):
        candidate = (base / target).resolve()
        if candidate.is_file() and candidate.is_relative_to(resolved_root):
            return candidate
    return None


def check_file(root: pathlib.Path, relative: str) -> list[str]:
    raw = (root / relative).read_text(encoding="utf-8", errors="replace")
    text = strip_comments_and_strings(raw)
    violations: list[str] = []

    def report(offset: int, rule: str, detail: str) -> None:
        violations.append(f"{relative}:{_line_of(text, offset)}: {rule}: {detail}")

    angle_targets = [(m.start(), m.group("angle"))
                     for m in _DIRECTIVE.finditer(text) if m.group("angle") is not None]
    angle_targets += [(m.start(), m.group("angle")) for m in _HAS_INCLUDE.finditer(text)]
    for offset, target in sorted(angle_targets):
        if target not in STANDARD_HEADERS and not is_public_qt_header(target):
            report(offset, "angle-include",
                   f"<{target}> is not a C++ standard library header or a public Qt header")

    for match in _DIRECTIVE.finditer(text):
        target = match.group("quoted")
        if target is None:
            continue
        resolved = _resolve_quoted(root, relative, target)
        if resolved is None:
            if _GENERATED_NAME.fullmatch(target) is None:
                report(match.start(), "quoted-include",
                       f'"{target}" does not resolve to a repository file')
            continue
        resolved_relative = resolved.relative_to(root.resolve()).as_posix()
        if (resolved_relative.startswith(WIN32_IMPLEMENTATION_DIRECTORY)
                and not _may_include_win32_implementation(relative)):
            report(match.start(), "quoted-include",
                   f'"{target}" resolves into {WIN32_IMPLEMENTATION_DIRECTORY}, '
                   "which only src/main.cpp and src/app/ may include")

    for match in _WIN32_DECLARATION.finditer(text):
        report(match.start(), "win32-declaration",
               f"{' '.join(match.group(0).split())} is a Win32 declaration")

    for match in _LINK_PRAGMA.finditer(text):
        report(match.start(), "link-pragma", "#pragma comment links a library from source")

    return violations


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="platform-leak-check (G5)")
    parser.add_argument("--root", required=True, type=pathlib.Path,
                        help="repository root to check")
    args = parser.parse_args(argv)
    root: pathlib.Path = args.root
    if not (root / "src").is_dir():
        print(f"platform-leak-check: no src/ directory under {root}")
        return EXIT_NO_INPUT
    files = [relative for relative in iter_project_cpp_files(root, ("src", "tests"))
             if not relative.startswith(EXEMPT_DIRECTORIES)]
    if not files:
        print(f"platform-leak-check: no project C++ files under {root}")
        return EXIT_NO_INPUT
    violations: list[str] = []
    for relative in files:
        violations.extend(check_file(root, relative))
    for line in violations:
        print(line)
    if violations:
        return EXIT_VIOLATIONS
    print(f"platform-leak-check: {len(files)} files checked, no violation")
    return EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
