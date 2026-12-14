# SPDX-License-Identifier: MIT
"""CI gate G3 (`clang-format`).

This driver runs `clang-format --style=file --dry-run --Werror` over every
project C++ file under `src/` and `tests/`, as `cpp_source.iter_project_cpp_files`
selects them. The CI job `clang-format` runs it. Success is decided by the
clang-format exit status, never by searching its output. The self-test
`tests/checks/test_format_check.py` fails if a misformatted file passes, if
`tests/` is not selected, or if an empty selection passes.

Exit status: 0 when every file is formatted, 1 when any clang-format
invocation exits non-zero, and 2 when no file is selected, `<root>/.clang-format`
is missing (clang-format would silently fall back to another style), or the
clang-format executable is not found.
"""

from __future__ import annotations

import argparse
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from cpp_source import iter_project_cpp_files  # noqa: E402

EXIT_OK = 0
EXIT_VIOLATIONS = 1
EXIT_NO_INPUT = 2

# Files per clang-format invocation, to stay below the Windows command-line limit.
BATCH_SIZE = 40


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="clang-format gate (G3)")
    parser.add_argument("--root", required=True, type=pathlib.Path,
                        help="repository root to check")
    parser.add_argument("--clang-format", dest="clang_format",
                        default=shutil.which("clang-format"),
                        help="clang-format executable (default: found on PATH)")
    args = parser.parse_args(argv)
    root: pathlib.Path = args.root.resolve()
    if not args.clang_format or shutil.which(args.clang_format) is None:
        print("format-check: clang-format executable not found")
        return EXIT_NO_INPUT
    if not (root / ".clang-format").is_file():
        print(f"format-check: no .clang-format file under {root}")
        return EXIT_NO_INPUT
    files = list(iter_project_cpp_files(root, ("src", "tests")))
    if not files:
        print(f"format-check: no project C++ files under {root}")
        return EXIT_NO_INPUT
    failed = False
    for start in range(0, len(files), BATCH_SIZE):
        batch = [str(root / relative) for relative in files[start:start + BATCH_SIZE]]
        result = subprocess.run(
            [args.clang_format, "--style=file", "--dry-run", "--Werror", *batch],
            cwd=root, check=False)
        failed = failed or result.returncode != 0
    print(f"format-check: {len(files)} files checked")
    return EXIT_VIOLATIONS if failed else EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
