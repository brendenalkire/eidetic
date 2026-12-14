# SPDX-License-Identifier: MIT
"""CI gate G7 (`governance-check`).

The tuple `REQUIRED_DOCUMENTS` is the single authoritative list of the
governance documents that must exist at the repository root. The CI job
`governance-check` runs this script; no workflow step or other script lists
these names. The self-test `tests/checks/test_governance_check.py` removes each
name in turn and fails if this script still exits 0.

The script checks presence only: each name must be a non-empty regular file.
It does not read file contents.

Exit status: 0 when every document is present, 1 when any document is missing,
empty, or not a regular file, and 2 when the root is not a directory.
"""

from __future__ import annotations

import argparse
import pathlib
import sys

REQUIRED_DOCUMENTS: tuple[str, ...] = (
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

EXIT_OK = 0
EXIT_VIOLATIONS = 1
EXIT_USAGE = 2


def check(root: pathlib.Path) -> list[str]:
    """Return one violation line for each required document that fails."""
    violations: list[str] = []
    for name in REQUIRED_DOCUMENTS:
        path = root / name
        if not path.exists():
            violations.append(f"governance-check: missing {name}")
        elif not path.is_file():
            violations.append(f"governance-check: not a file {name}")
        elif path.stat().st_size == 0:
            violations.append(f"governance-check: empty {name}")
    return violations


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", required=True, type=pathlib.Path,
                        help="repository root to check")
    args = parser.parse_args(argv)
    root: pathlib.Path = args.root
    if not root.is_dir():
        print(f"governance-check: root is not a directory: {root}")
        return EXIT_USAGE
    violations = check(root)
    for line in violations:
        print(line)
    if violations:
        return EXIT_VIOLATIONS
    print(f"governance-check: {len(REQUIRED_DOCUMENTS)} documents present")
    return EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
