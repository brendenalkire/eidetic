# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/ownership_check.py` (CI gate G8).

Each fixture tree under `tests/checks/fixtures/ownership/` plants one
responsibility leak. The expected path and rule for each tree are literal data
here, independent of the script's `RULES` table.
"""

from __future__ import annotations

import pathlib
import subprocess
import sys
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
SCRIPT = REPOSITORY / "tools" / "checks" / "ownership_check.py"
FIXTURES = REPOSITORY / "tests" / "checks" / "fixtures" / "ownership"

# fixture tree: (violating file, rule identifier)
VIOLATIONS = {
    "network-in-ui": ("src/ui/Fetcher.cpp", "network"),
    "same-name-decoy": ("src/ui/UpdateChecker.cpp", "network"),
    "clipboard-write-chain": ("src/ui/Copy.cpp", "clipboard-write"),
    "clipboard-variable": ("src/ui/Copy.cpp", "clipboard-access"),
    "clipboard-type": ("src/core/Other.cpp", "clipboard-type"),
    "settings-in-ui": ("src/ui/Dialog.cpp", "settings"),
    "standard-paths-elsewhere": ("src/core/Paths.cpp", "standard-paths"),
    "hotkey-elsewhere": ("src/platform/win/Other.cpp", "hotkey"),
}

# Every file that the passing tree must contain: each allowed path of each
# rule, plus a widget that calls `setText` on a label.
PASSING_FILES = (
    "src/app/UpdateChecker.h",
    "src/app/UpdateChecker.cpp",
    "src/core/ClipboardPublisher.h",
    "src/core/ClipboardPublisher.cpp",
    "src/core/Settings.h",
    "src/core/Settings.cpp",
    "src/core/DataLocation.h",
    "src/core/DataLocation.cpp",
    "src/platform/win/Win32HotkeyService.h",
    "src/platform/win/Win32HotkeyService.cpp",
    "src/ui/Label.cpp",
)


def run_check(root: pathlib.Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root)],
        capture_output=True, text=True, check=False)


class OwnershipCheckTest(unittest.TestCase):
    def test_every_fixture_tree_is_covered(self) -> None:
        trees = {path.name for path in FIXTURES.iterdir() if path.is_dir()}
        self.assertEqual(trees, set(VIOLATIONS) | {"passing", "empty"})

    def test_passing_tree_passes(self) -> None:
        for relative in PASSING_FILES:
            self.assertTrue((FIXTURES / "passing" / relative).is_file(), relative)
        label = (FIXTURES / "passing" / "src/ui/Label.cpp").read_text(encoding="utf-8")
        self.assertIn("label->setText(", label)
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


if __name__ == "__main__":
    unittest.main()
