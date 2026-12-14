# SPDX-License-Identifier: MIT
"""CI gate G4 (`clang-tidy`).

This driver runs `clang-tidy -p <build dir> --quiet <file>` once for each
entry of `<build dir>/compile_commands.json` whose file lies under `src/` or
`tests/` of `<root>` and is a project C++ file by
`cpp_source.is_project_cpp_file`. Generated files live in the build directory,
outside `src/` and `tests/`, so they are never selected. The CI job
`clang-tidy` runs this driver. Success is decided by the clang-tidy exit
status (`.clang-tidy` sets `WarningsAsErrors: '*'`), never by searching its
output. The self-test `tests/checks/test_tidy_check.py` fails if a planted
`modernize-use-nullptr` violation passes under `src/` or under `tests/`, or if
an empty selection passes.

Exit status: 0 when every invocation exits 0, 1 when any invocation exits
non-zero, and 2 when no entry is selected, the compilation database is
missing, or the clang-tidy executable is not found.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from cpp_source import is_project_cpp_file  # noqa: E402

EXIT_OK = 0
EXIT_VIOLATIONS = 1
EXIT_NO_INPUT = 2

TOP_DIRECTORIES = ("src/", "tests/")


def select_files(root: pathlib.Path, database: list[dict]) -> list[str]:
    """Return the sorted, distinct repository-relative files to analyze."""
    selected: set[str] = set()
    for entry in database:
        path = pathlib.Path(entry["file"])
        if not path.is_absolute():
            path = pathlib.Path(entry["directory"]) / path
        path = path.resolve()
        if not path.is_relative_to(root):
            continue
        relative = path.relative_to(root).as_posix()
        if relative.startswith(TOP_DIRECTORIES) and is_project_cpp_file(relative):
            selected.add(relative)
    return sorted(selected)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="clang-tidy gate (G4)")
    parser.add_argument("--root", required=True, type=pathlib.Path,
                        help="repository root to check")
    parser.add_argument("-p", dest="build_dir", required=True, type=pathlib.Path,
                        help="build directory that holds compile_commands.json")
    parser.add_argument("--clang-tidy", dest="clang_tidy",
                        default=shutil.which("clang-tidy"),
                        help="clang-tidy executable (default: found on PATH)")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 1,
                        help="parallel clang-tidy invocations")
    args = parser.parse_args(argv)
    root: pathlib.Path = args.root.resolve()
    build_dir: pathlib.Path = args.build_dir.resolve()
    if not args.clang_tidy or shutil.which(args.clang_tidy) is None:
        print("tidy-check: clang-tidy executable not found")
        return EXIT_NO_INPUT
    database_path = build_dir / "compile_commands.json"
    if not database_path.is_file():
        print(f"tidy-check: no compile_commands.json in {build_dir}")
        return EXIT_NO_INPUT
    database = json.loads(database_path.read_text(encoding="utf-8"))
    files = select_files(root, database)
    if not files:
        print(f"tidy-check: no project C++ translation units under {root}")
        return EXIT_NO_INPUT

    def analyze(relative: str) -> tuple[str, int, str]:
        result = subprocess.run(
            [args.clang_tidy, "-p", str(build_dir), "--quiet", str(root / relative)],
            cwd=root, capture_output=True, text=True, check=False)
        return relative, result.returncode, result.stdout + result.stderr

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        results = list(pool.map(analyze, files))
    failed = False
    for relative, status, output in results:
        if status != 0:
            failed = True
            print(f"tidy-check: {relative}: clang-tidy exited {status}")
        if output.strip():
            print(output.rstrip())
    print(f"tidy-check: {len(files)} translation units checked")
    return EXIT_VIOLATIONS if failed else EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
