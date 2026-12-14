# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/platform_leak_check.py` (CI gate G5).

Each fixture tree under `tests/checks/fixtures/platform-leak/` plants one
violation variant. The expected path and rule for each tree are literal data
here, independent of the script.
"""

from __future__ import annotations

import pathlib
import subprocess
import sys
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
SCRIPT = REPOSITORY / "tools" / "checks" / "platform_leak_check.py"
FIXTURES = REPOSITORY / "tests" / "checks" / "fixtures" / "platform-leak"

# fixture tree: (violating file, rule identifier)
VIOLATIONS = {
    "ui-windows-h": ("src/ui/Bad.cpp", "angle-include"),
    "mixed-case": ("src/ui/Bad.cpp", "angle-include"),
    "sdk-header": ("src/ui/Bad.cpp", "angle-include"),
    "qt-windows": ("src/ui/Bad.cpp", "angle-include"),
    "qt-win-header": ("src/ui/Bad.cpp", "angle-include"),
    "qt-private": ("src/ui/Bad.cpp", "angle-include"),
    "quoted-win32": ("src/ui/Bad.cpp", "quoted-include"),
    "win-impl-from-ui": ("src/ui/Bad.cpp", "quoted-include"),
    "has-include": ("src/ui/Bad.cpp", "angle-include"),
    "dllimport": ("src/ui/Bad.cpp", "win32-declaration"),
    "link-pragma": ("src/ui/Bad.cpp", "link-pragma"),
    "tests-directory": ("tests/ui/tst_Bad.cpp", "angle-include"),
}


def run_check(root: pathlib.Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root)],
        capture_output=True, text=True, check=False)


class PlatformLeakCheckTest(unittest.TestCase):
    def test_every_fixture_tree_is_covered(self) -> None:
        trees = {path.name for path in FIXTURES.iterdir() if path.is_dir()}
        self.assertEqual(trees, set(VIOLATIONS) | {"passing", "empty"})

    def test_passing_tree_passes(self) -> None:
        result = run_check(FIXTURES / "passing")
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_each_violation_tree_fails(self) -> None:
        for tree, (path, rule) in VIOLATIONS.items():
            with self.subTest(tree=tree):
                result = run_check(FIXTURES / tree)
                self.assertEqual(result.returncode, 1, result.stdout)
                matching = [line for line in result.stdout.splitlines()
                            if line.startswith(f"{path}:") and f": {rule}: " in line]
                self.assertTrue(matching, result.stdout)

    def test_empty_tree_exits_two(self) -> None:
        result = run_check(FIXTURES / "empty")
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("no project C++ files", result.stdout)

    def test_missing_src_exits_two(self) -> None:
        result = run_check(FIXTURES / "empty" / "src")
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("no src/ directory", result.stdout)


if __name__ == "__main__":
    unittest.main()
