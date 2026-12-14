# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/format_check.py` (CI gate G3).

Each fixture tree under `tests/checks/fixtures/format/` is copied into a
temporary root together with the repository `.clang-format`, so that the
driver formats it with the project style.
"""

from __future__ import annotations

import pathlib
import shutil
import subprocess
import sys
import tempfile
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
SCRIPT = REPOSITORY / "tools" / "checks" / "format_check.py"
FIXTURES = REPOSITORY / "tests" / "checks" / "fixtures" / "format"
CLANG_FORMAT = shutil.which("clang-format")


@unittest.skipIf(CLANG_FORMAT is None, "clang-format is not installed on PATH")
class FormatCheckTest(unittest.TestCase):
    def run_tree(self, tree: str, with_config: bool = True) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory) / "root"
            shutil.copytree(FIXTURES / tree, root)
            if with_config:
                shutil.copyfile(REPOSITORY / ".clang-format", root / ".clang-format")
            return subprocess.run(
                [sys.executable, str(SCRIPT), "--root", str(root),
                 "--clang-format", str(CLANG_FORMAT)],
                capture_output=True, text=True, check=False)

    def test_misformatted_tree_fails(self) -> None:
        result = self.run_tree("misformatted")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("Bad.cpp", result.stderr)

    def test_formatted_tree_passes_and_selects_tests_directory(self) -> None:
        result = self.run_tree("formatted")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("format-check: 2 files checked", result.stdout)

    def test_empty_tree_exits_two(self) -> None:
        result = self.run_tree("empty")
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("no project C++ files", result.stdout)

    def test_missing_configuration_exits_two(self) -> None:
        result = self.run_tree("misformatted", with_config=False)
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("no .clang-format file", result.stdout)


if __name__ == "__main__":
    unittest.main()
