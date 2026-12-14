# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/tidy_check.py` (CI gate G4).

The test builds a temporary root with the repository `.clang-tidy`, copies the
fixtures from `tests/checks/fixtures/tidy/` into `src/core/` and
`tests/core/`, and writes a `compile_commands.json` that lists them. Neither
fixture includes a header, so clang-tidy needs no system include path.
"""

from __future__ import annotations

import json
import pathlib
import shutil
import subprocess
import sys
import tempfile
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
SCRIPT = REPOSITORY / "tools" / "checks" / "tidy_check.py"
FIXTURES = REPOSITORY / "tests" / "checks" / "fixtures" / "tidy"
CLANG_TIDY = shutil.which("clang-tidy")


@unittest.skipIf(CLANG_TIDY is None, "clang-tidy is not installed on PATH")
class TidyCheckTest(unittest.TestCase):
    def run_database(self, entries: list[tuple[str, str]],
                     outside: bool = False) -> subprocess.CompletedProcess[str]:
        """Run the driver; each entry is (fixture name, destination path)."""
        with tempfile.TemporaryDirectory() as directory:
            base = pathlib.Path(directory)
            root = base / "root"
            build = root / "build"
            build.mkdir(parents=True)
            shutil.copyfile(REPOSITORY / ".clang-tidy", root / ".clang-tidy")
            database = []
            for fixture, destination in entries:
                target = (base / "outside" if outside else root) / destination
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(FIXTURES / fixture, target)
                database.append({
                    "directory": str(target.parent),
                    "command": f'clang++ -std=c++20 -c "{target}"',
                    "file": str(target),
                })
            (build / "compile_commands.json").write_text(json.dumps(database),
                                                        encoding="utf-8")
            return subprocess.run(
                [sys.executable, str(SCRIPT), "--root", str(root), "-p", str(build),
                 "--clang-tidy", str(CLANG_TIDY)],
                capture_output=True, text=True, check=False)

    def test_violation_under_src_fails(self) -> None:
        result = self.run_database([("violation.cpp", "src/core/Violation.cpp")])
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("modernize-use-nullptr", result.stdout)

    def test_violation_under_tests_fails(self) -> None:
        result = self.run_database([("violation.cpp", "tests/core/tst_Violation.cpp")])
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("modernize-use-nullptr", result.stdout)

    def test_conforming_file_passes(self) -> None:
        result = self.run_database([("conforming.cpp", "src/core/Conforming.cpp")])
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertIn("tidy-check: 1 translation units checked", result.stdout)

    def test_entry_outside_root_exits_two(self) -> None:
        result = self.run_database([("violation.cpp", "src/core/Violation.cpp")],
                                   outside=True)
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("no project C++ translation units", result.stdout)


if __name__ == "__main__":
    unittest.main()
