# SPDX-License-Identifier: MIT
"""Project C++ file selection and comment and string-literal stripping.

This module is the single authoritative definition of:

- which files are project C++ files (`is_project_cpp_file`,
  `iter_project_cpp_files`): the extension list `PROJECT_CPP_EXTENSIONS` and
  the fixture exclusion `FIXTURE_PREFIX`
- how comments and string literals are removed before pattern matching
  (`strip_comments_and_strings`)

Consumers: `platform_leak_check.py` (G5), `ownership_check.py` (G8),
`format_check.py` (G3), and `tidy_check.py` (G4). No consumer keeps its own
extension list, fixture exclusion, or comment stripping. The self-test
`tests/checks/test_cpp_source.py` and each consumer's self-test fail if this
module selects or strips differently.
"""

from __future__ import annotations

import os
import pathlib
import re
from collections.abc import Iterable, Iterator

PROJECT_CPP_EXTENSIONS: frozenset[str] = frozenset({
    ".h", ".hh", ".hpp", ".hxx",
    ".c", ".cc", ".cpp", ".cxx",
    ".ipp", ".inl", ".ixx",
})

# Planted-violation fixtures are not project files; every consumer skips them.
FIXTURE_PREFIX = "tests/checks/fixtures/"

_RAW_STRING_PREFIXES = frozenset({"R", "u8R", "uR", "UR", "LR"})
_ENCODING_PREFIXES = frozenset({"u8", "u", "U", "L"})
_INCLUDE_LINE = re.compile(r"[ \t]*#[ \t]*(?:include_next|include|import)[ \t]*")


def _as_posix(relative_path: str | os.PathLike[str]) -> str:
    return pathlib.PurePath(relative_path).as_posix()


def is_project_cpp_file(relative_path: str | os.PathLike[str]) -> bool:
    """Return true for a project C++ file, given its repository-relative path.

    A project C++ file has an extension in `PROJECT_CPP_EXTENSIONS`
    (case-insensitive) and does not lie under `FIXTURE_PREFIX`.
    """
    posix = _as_posix(relative_path)
    if posix.startswith(FIXTURE_PREFIX):
        return False
    return pathlib.PurePosixPath(posix).suffix.lower() in PROJECT_CPP_EXTENSIONS


def iter_project_cpp_files(root: pathlib.Path,
                           top_directories: Iterable[str]) -> Iterator[str]:
    """Yield the repository-relative POSIX paths of project C++ files.

    The search covers each directory in `top_directories` below `root`.
    Paths are yielded in sorted order.
    """
    found: set[str] = set()
    for top in top_directories:
        base = root / top
        if not base.is_dir():
            continue
        for path in base.rglob("*"):
            if not path.is_file():
                continue
            relative = path.relative_to(root).as_posix()
            if is_project_cpp_file(relative):
                found.add(relative)
    yield from sorted(found)


def strip_comments_and_strings(text: str) -> str:
    """Return `text` with comments and literal contents replaced by spaces.

    Comments (`//` and `/* */`) are replaced entirely. String literals, raw
    string literals, and character literals keep their quote characters and
    lose their contents. The target of an `#include`, `#include_next`, or
    `#import` directive in double quotes is kept unchanged, so that callers can
    read it. Every newline is kept, so line numbers are unchanged. Digit
    separators in numbers (`1'000`) are not read as character literals.
    """
    out: list[str] = []
    i = 0
    n = len(text)

    def blank(segment: str) -> str:
        return "".join("\n" if ch == "\n" else " " for ch in segment)

    def current_line() -> str:
        joined = "".join(out[-200:])
        return joined.rsplit("\n", 1)[-1]

    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""

        if ch == "/" and nxt == "/":
            end = i + 2
            while end < n and text[end] != "\n":
                if text[end] == "\\" and end + 1 < n and text[end + 1] == "\n":
                    end += 2
                    continue
                end += 1
            out.append(blank(text[i:end]))
            i = end
            continue

        if ch == "/" and nxt == "*":
            end = text.find("*/", i + 2)
            end = n if end < 0 else end + 2
            out.append(blank(text[i:end]))
            i = end
            continue

        if ch.isalpha() or ch == "_":
            end = i + 1
            while end < n and (text[end].isalnum() or text[end] == "_"):
                end += 1
            word = text[i:end]
            following = text[end] if end < n else ""
            if following == '"' and word in _RAW_STRING_PREFIXES:
                out.append(word)
                i = _raw_string(text, end, out, blank)
                continue
            if following == '"' and word in _ENCODING_PREFIXES:
                out.append(word)
                i = _quoted(text, end, '"', out, blank, keep=False)
                continue
            if following == "'" and word in _ENCODING_PREFIXES:
                out.append(word)
                i = _quoted(text, end, "'", out, blank, keep=False)
                continue
            out.append(word)
            i = end
            continue

        if ch.isdigit() or (ch == "." and nxt.isdigit()):
            end = i + 1
            while end < n:
                c = text[end]
                if c.isalnum() or c in "_.":
                    end += 1
                elif c == "'" and end + 1 < n and text[end + 1].isalnum():
                    end += 1
                elif c in "+-" and text[end - 1] in "eEpP":
                    end += 1
                else:
                    break
            out.append(text[i:end])
            i = end
            continue

        if ch == '"':
            keep = _INCLUDE_LINE.fullmatch(current_line()) is not None
            i = _quoted(text, i, '"', out, blank, keep=keep)
            continue

        if ch == "'":
            i = _quoted(text, i, "'", out, blank, keep=False)
            continue

        out.append(ch)
        i += 1

    return "".join(out)


def _quoted(text: str, start: int, quote: str, out: list[str], blank,
            keep: bool) -> int:
    """Copy a quoted literal starting at `start`; return the index after it."""
    end = start + 1
    n = len(text)
    while end < n:
        c = text[end]
        if c == "\\" and end + 1 < n:
            end += 2
            continue
        if c == quote or c == "\n":
            break
        end += 1
    closed = end < n and text[end] == quote
    body = text[start + 1:end]
    out.append(quote)
    out.append(body if keep else blank(body))
    if closed:
        out.append(quote)
        return end + 1
    return end


def _raw_string(text: str, start: int, out: list[str], blank) -> int:
    """Copy a raw string literal whose opening quote is at `start`."""
    open_paren = text.find("(", start + 1)
    if open_paren < 0:
        out.append(blank(text[start:]))
        return len(text)
    delimiter = text[start + 1:open_paren]
    terminator = ")" + delimiter + '"'
    close = text.find(terminator, open_paren + 1)
    end = len(text) if close < 0 else close + len(terminator)
    out.append('"')
    out.append(blank(text[start + 1:end - 1] if close >= 0 else text[start + 1:end]))
    if close >= 0:
        out.append('"')
    return end
