# SPDX-License-Identifier: MIT
"""Self-test for `tools/checks/cpp_source.py`.

The extension list below is a literal copy, independent of the module, so that
an extension dropped from `PROJECT_CPP_EXTENSIONS` fails its case.
"""

from __future__ import annotations

import pathlib
import sys
import tempfile
import unittest

REPOSITORY = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPOSITORY / "tools" / "checks"))

from cpp_source import (  # noqa: E402
    is_project_cpp_file,
    iter_project_cpp_files,
    strip_comments_and_strings,
)

EXPECTED_EXTENSIONS = (".h", ".hh", ".hpp", ".hxx", ".c", ".cc", ".cpp",
                       ".cxx", ".ipp", ".inl", ".ixx")


class IsProjectCppFileTest(unittest.TestCase):
    def test_each_extension_is_selected(self) -> None:
        for extension in EXPECTED_EXTENSIONS:
            with self.subTest(extension=extension):
                self.assertTrue(is_project_cpp_file(f"src/core/File{extension}"))
                self.assertTrue(is_project_cpp_file(f"src/core/File{extension.upper()}"))

    def test_other_extensions_are_not_selected(self) -> None:
        for name in ("src/core/notes.md", "src/core/CMakeLists.txt",
                     "src/core/script.py", "src/core/resource.qrc"):
            with self.subTest(name=name):
                self.assertFalse(is_project_cpp_file(name))

    def test_fixture_tree_is_excluded(self) -> None:
        self.assertFalse(is_project_cpp_file(
            "tests/checks/fixtures/platform-leak/ui-windows-h/src/ui/Bad.cpp"))
        self.assertTrue(is_project_cpp_file("tests/checks/tst_Other.cpp"))

    def test_iter_yields_sorted_selected_files(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory)
            for relative in ("src/b/Z.cpp", "src/a/A.h", "src/a/readme.md",
                             "tests/core/tst_A.cpp",
                             "tests/checks/fixtures/x/src/Bad.cpp",
                             "other/Ignored.cpp"):
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("// x\n", encoding="utf-8")
            self.assertEqual(list(iter_project_cpp_files(root, ("src", "tests"))),
                             ["src/a/A.h", "src/b/Z.cpp", "tests/core/tst_A.cpp"])


class StripCommentsAndStringsTest(unittest.TestCase):
    def test_line_comment_is_removed(self) -> None:
        stripped = strip_comments_and_strings("int a; // windows.h\nint b;\n")
        self.assertNotIn("windows", stripped)
        self.assertEqual(stripped.splitlines()[1], "int b;")

    def test_block_comment_keeps_line_numbers(self) -> None:
        text = "a /* QSettings\nQSettings\n*/ b\nc\n"
        stripped = strip_comments_and_strings(text)
        self.assertNotIn("QSettings", stripped)
        self.assertEqual(stripped.count("\n"), text.count("\n"))
        self.assertEqual(stripped.splitlines()[3], "c")

    def test_string_and_character_contents_are_removed(self) -> None:
        stripped = strip_comments_and_strings(
            "auto s = \"QSettings \\\" x\"; char c = 'Q'; auto w = L\"WINAPI\";\n")
        self.assertNotIn("QSettings", stripped)
        self.assertNotIn("WINAPI", stripped)
        self.assertIn('auto s = "', stripped)

    def test_raw_string_containing_comment_terminator(self) -> None:
        text = 'auto r = R"x(a */ QSettings )" y)x"; int after;\n// tail\n'
        stripped = strip_comments_and_strings(text)
        self.assertNotIn("QSettings", stripped)
        self.assertIn("int after;", stripped)
        self.assertEqual(stripped.count("\n"), text.count("\n"))

    def test_multiline_raw_string_keeps_line_numbers(self) -> None:
        text = 'auto r = R"(\nQNetworkAccessManager\n)";\nint z;\n'
        stripped = strip_comments_and_strings(text)
        self.assertNotIn("QNetworkAccessManager", stripped)
        self.assertEqual(stripped.splitlines()[3], "int z;")

    def test_include_target_is_kept(self) -> None:
        stripped = strip_comments_and_strings(
            '#include "core/Sample.h"\n#  include<QString>\nconst char *x = "y.h";\n')
        self.assertIn('#include "core/Sample.h"', stripped)
        self.assertIn("<QString>", stripped)
        self.assertNotIn("y.h", stripped)

    def test_digit_separator_is_not_a_character_literal(self) -> None:
        stripped = strip_comments_and_strings("int a = 1'000'000; QSettings s;\n")
        self.assertIn("QSettings s;", stripped)


if __name__ == "__main__":
    unittest.main()
