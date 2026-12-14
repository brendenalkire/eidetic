# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/governance_check.py` (CI gate G7).

The tuple `EXPECTED_DOCUMENTS` is a literal copy, independent of the script,
so that a name dropped from the script's `REQUIRED_DOCUMENTS` fails that
name's case below.
"""

from __future__ import annotations

import pathlib
import subprocess
import sys
import tempfile
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
SCRIPT = REPOSITORY / "tools" / "checks" / "governance_check.py"

EXPECTED_DOCUMENTS = (
    "STYLE-architecture.md",
    "STYLE-verification.md",
    "STYLE-workflow-docs.md",
    "STYLE-workflow-vocabulary.md",
    "STYLE-upstream-contracts.md",
    "STYLE-agent-handoffs.md",
    "STYLE-agent-language.md",
    "STYLE-writing.md",
    "STYLE-docs.md",
    "STYLE-git.md",
    "STYLE-vocabulary.md",
    "STYLE-cpp.md",
)


def run_check(root: pathlib.Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root)],
        capture_output=True, text=True, check=False)


def build_complete_tree(root: pathlib.Path) -> None:
    for name in EXPECTED_DOCUMENTS:
        (root / name).write_text("placeholder\n", encoding="utf-8")


class GovernanceCheckTest(unittest.TestCase):
    def test_complete_tree_passes(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory)
            build_complete_tree(root)
            result = run_check(root)
            self.assertEqual(result.returncode, 0, result.stdout)

    def test_each_missing_document_fails(self) -> None:
        for name in EXPECTED_DOCUMENTS:
            with self.subTest(name=name), \
                    tempfile.TemporaryDirectory() as directory:
                root = pathlib.Path(directory)
                build_complete_tree(root)
                (root / name).unlink()
                result = run_check(root)
                self.assertEqual(result.returncode, 1, result.stdout)
                self.assertIn(f"governance-check: missing {name}",
                              result.stdout.splitlines())

    def test_empty_document_fails(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory)
            build_complete_tree(root)
            (root / "STYLE-git.md").write_bytes(b"")
            result = run_check(root)
            self.assertEqual(result.returncode, 1, result.stdout)
            self.assertIn("governance-check: empty STYLE-git.md",
                          result.stdout.splitlines())

    def test_directory_in_place_of_document_fails(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory)
            build_complete_tree(root)
            (root / "STYLE-docs.md").unlink()
            (root / "STYLE-docs.md").mkdir()
            result = run_check(root)
            self.assertEqual(result.returncode, 1, result.stdout)
            self.assertIn("governance-check: not a file STYLE-docs.md",
                          result.stdout.splitlines())

    def test_nonexistent_root_exits_two(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            result = run_check(pathlib.Path(directory) / "absent")
            self.assertEqual(result.returncode, 2, result.stdout)


if __name__ == "__main__":
    unittest.main()
