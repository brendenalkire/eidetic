---
date-created: 2026-12-13T17:30:00
workflow-instrument: Completion report
workflow-status: Approved
workflow-agent-thread-id: claude-code/82545bc3-e9ee-43a3-adf6-5aa279701c35
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
workflow-prd: .workflow-docs/202612112308_eidetic-windows-v1/01_prd.md
workflow-tranche: .workflow-docs/202612112308_eidetic-windows-v1/02_tranches.md
workflow-tasking: .workflow-docs/202612112308_eidetic-windows-v1/03-01_tranche-01--tasking-1.md
---

# Completion report for Tranche 1: Repository skeleton, governance documents, and CI gates

## Status

Tasks 1 to 13 are complete, except closing the red-state pull request. Every local gate passes; the project owner
published `brendenalkire/eidetic`, its first CI run on `main` is green in all
eight jobs, and branch protection requires the eight checks. On the Task 13
pull request, the six expected checks fail, each naming its planted
violation, and GitHub reports the pull request as `BLOCKED`. The tranche is not complete until
the owner performs Tasks 12 and 13, the agent records their results in this
report, and the owner accepts it.

Every lock item is closed by its verification artifact. The
project owner ratified amendments A03 (the LK-07 `dumpbin` artifact) and A04
(the `Docs/` directory) after Task 11.

No agent ran a mutating git or `gh` command (LK-15). No file was committed.

## Governance and required reading

The implementing agent read these documents line by line, and they governed
every task:

- repository root: `STYLE-architecture.md`, `STYLE-verification.md`,
  `STYLE-workflow-docs.md`, `STYLE-workflow-vocabulary.md`,
  `STYLE-upstream-contracts.md`, `STYLE-agent-handoffs.md`,
  `STYLE-agent-language.md`, `STYLE-writing.md`, `STYLE-docs.md`,
  `STYLE-git.md`, `STYLE-vocabulary.md`, and `STYLE-cpp.md`
- workflow documents: the PRD, the tranche plan, and the tasking file named in
  the front matter, including amendments A01 and A02 ratified during Task 1
  and A03 and A04 ratified after Task 11

A reviewer of this report reads the same documents line by line.
`STYLE-agent-language.md` applies because this report uses responsibility and
verification language; each claim names the file, target, test, or command that
carries it. `STYLE-vocabulary.md` governs every domain term in the repository
documents; the section "Task 9 checks" records the proscribed-term search.

## Decisions for the project owner

Each item below needs the owner's decision or acknowledgment. None was settled
by the agent.

1. **LK-07 artifact cannot appear as specified. Resolved: the owner ratified
   amendment A03 with the proposed artifact.** LK-07 and Task 11
   step 4 require `dumpbin /dependents` on `eidetic.exe` to list
   `Qt6Core.dll`, `Qt6Gui.dll`, and `Qt6Widgets.dll`. The Release
   `eidetic.exe` imports only `Qt6Widgets.dll`; the Debug `eidetic.exe`
   imports `Qt6Widgetsd.dll` and `Qt6Cored.dll`. The MSVC linker records an
   import only for a DLL whose symbols the program references, and the
   placeholder that LK-10 mandates calls only the `QApplication` constructor
   and destructor, both exported by Qt Widgets. `Qt6Widgets.dll` itself
   imports `Qt6Gui.dll` and `Qt6Core.dll`, so all three load dynamically. The
   condition of LK-07 holds: no project target links a static Qt
   (`eidetic_assert_qt_shared` and its fixture test), and the notices exist.
   The agent did not add Qt calls to `src/main.cpp` to produce the listed
   imports, because that would break LK-10 and would make the artifact prove
   the program's code instead of the link mode. Proposed amendment: the LK-07
   artifact is the `dumpbin /dependents` output of `eidetic.exe` and of
   `Qt6Widgets.dll`, which together show that every Qt module is a DLL import.
2. **`docs/` or `Docs/`. Resolved: the owner ratified amendment A04, and the
   PRD, the tranche plan, and the tasking now write `Docs/`.** The PRD, the tranche plan, and the
   tasking name `docs/manual-matrix.md`. The repository already holds `Docs/`
   with the protected file `Docs/eidetic-features.md`, which K08 names in
   `.gitattributes`. Windows cannot hold both `docs/` and `Docs/`, so the
   matrix is at `Docs/manual-matrix.md`, and `git status` reports that path.
   On macOS and Linux the path `docs/manual-matrix.md` does not exist. The
   planning documents can be corrected to `Docs/manual-matrix.md` at the
   owner's discretion; no repository file refers to the lowercase path.
3. **Qt 6.12 LTS label (acknowledge).** S03 and the required-revalidation list
   call Qt 6.12 the current LTS release. The Qt release page lists Qt 6.8 as
   the LTS release and lists Qt 6.12 (6.12.1, supported until 2031-09-30)
   without an LTS label. The version choice stands (S03); only the label
   differs from the upstream primary source.
4. **`.workflow-docs/` in the first commit (decide, Task 12 step 2).** The
   workflow documents and the command log beside this report contain local
   paths that include the Windows user name. If the owner includes
   `.workflow-docs/` in the public repository, those paths become public.
   Resolved: the owner included `.workflow-docs/` in the first commit.
5. **K08 rationale (acknowledge).** K08 states that the depot governance
   documents use CRLF line endings. A byte count shows LF line endings and no
   byte order mark in all 12 root governance documents, in
   `Docs/eidetic-features.md`, and in the depot files. The `-text` rules stay
   as K08 specifies them and remain correct: git stores those files unchanged,
   so a fresh clone is byte-identical whatever `core.autocrlf` is. Only the
   stated reason differs from the files.

## Lock item results

| Lock item | Result | Verification artifact and evidence |
| --- | --- | --- |
| LK-01 | Closed | All 12 documents at the root; the 10 copies in a fresh clone of `brendenalkire/eidetic` equal the depot hashes (Task 12 results). |
| LK-02 | Closed | `tests/checks/test_governance_check.py` passes and fails per missing name; `G7 governance-check` failed on pull request 1 with `governance-check: missing STYLE-architecture.md`. |
| LK-03 | Closed | `tests/checks/test_platform_leak_check.py` with 12 violation trees, each failing with path and rule; `G5 platform-leak-check` failed on pull request 1 naming `src/ui/RedState.cpp:2`. |
| LK-04 | Closed | Run `49187371794`, job `G6 core-macos` on `macos-15-arm64`: `tst_BuildVersion` passed, 8 of 8 tests; on pull request 1 the same job failed on the planted `Qt6::Widgets` link. |
| LK-05 | Closed locally | Seven fixture tests pass in Debug and Release; three red-state demonstrations below. |
| LK-06 | Closed | `tests/checks/test_ownership_check.py` with nine violation trees, the same-name decoy, and a passing tree with `QLabel::setText`. |
| LK-07 | Closed | `qt_link_policy_rejects_static_qt` passes; `THIRD-PARTY-NOTICES.md` lists Qt 6.12.1 under LGPLv3; the A03 artifact: `eidetic.exe` imports `Qt6Widgets.dll`, which imports `Qt6Gui.dll` and `Qt6Core.dll` (Task 11 run 2). |
| LK-08 | Closed | Inspection checklist below; branch protection requires all eight checks with `enforce_admins` on; pull request 1 shows six failing required checks and `mergeStateStatus` `BLOCKED`. |
| LK-09 | Closed | `tests/checks/test_format_check.py` and `tests/checks/test_tidy_check.py` fail on a misformatted file, a planted `modernize-use-nullptr`, a `tests/` translation unit, and empty input. |
| LK-10 | Closed | `eidetic_placeholder_exits_zero` passes; with `return app.exec();` it times out (below); `src/main.cpp` includes only `<QApplication>`. |
| LK-11 | Closed | Task 11 step 6 returns no match; G1, G2, and G6 pass on CI, where Qt is under the runner's temporary directory. |
| LK-12 | Closed | The three hashes equal the LK-12 values in the working tree and in the fresh clone. |
| LK-13 | Closed | Task 11 run 2: README steps word for word in a new session, both presets, exit 0. |
| LK-14 | Closed | Task 9 row checklist: 29 rows, R18 order, six fields each. |
| LK-15 | Closed | Command log below; the commits `a03374c` and `ba8e103` are by Brenden Alkire, and every repository, branch, push, and pull-request action was the owner's. |

## Files written

Every file below was written by the agent in the working tree. None is
committed.

- Task 1: `.gitattributes` (exactly the K08 rules), `.gitignore`,
  `tools/requirements.txt` (A01 pin for aqtinstall; K01 pins for the rest).
- Task 2: the 10 governance documents at the root, copied byte for byte.
- Task 3: `tools/checks/governance_check.py`,
  `tests/checks/test_governance_check.py`.
- Task 4: `tools/checks/cpp_source.py`, `tools/checks/platform_leak_check.py`,
  `tests/checks/test_cpp_source.py`, `tests/checks/test_platform_leak_check.py`,
  `tests/checks/fixtures/platform-leak/` (14 trees).
- Task 5: `tools/checks/ownership_check.py`,
  `tests/checks/test_ownership_check.py`, `tests/checks/fixtures/ownership/`
  (10 trees).
- Task 6: `.clang-format` (Qt `_clang-format` at `v6.12.1` with only
  `Standard: c++20` changed), `.clang-tidy` (the `STYLE-cpp.md` block),
  `tools/checks/format_check.py`, `tools/checks/tidy_check.py`, their
  self-tests, and fixtures under `tests/checks/fixtures/format/` and
  `tests/checks/fixtures/tidy/`.
- Task 7: `CMakeLists.txt`, `CMakePresets.json`,
  `cmake/EideticCompileOptions.cmake`, `cmake/EideticTesting.cmake`,
  `src/CMakeLists.txt`, `src/core/CMakeLists.txt`, `src/core/BuildVersion.h`,
  `src/core/BuildVersion.cpp`, `src/platform/CMakeLists.txt`,
  `src/platform/win/CMakeLists.txt`, `src/main.cpp`, `tests/CMakeLists.txt`,
  `tests/core/CMakeLists.txt`, `tests/core/tst_BuildVersion.cpp`,
  `tools/Enter-MsvcEnvironment.ps1`.
- Task 8: `cmake/EideticLinkPolicy.cmake`, `tests/checks/CMakeLists.txt`,
  `tests/checks/fixtures/cmake-link/` (seven fixtures).
- Task 9: `README.md`, `LICENSE`, `THIRD-PARTY-NOTICES.md`,
  `Docs/manual-matrix.md`.
- Task 10: `.github/workflows/ci.yml`.
- The tasking file received the section "Amendments ratified during execution
  (2026-12-13)" with A01 and A02, as the owner ratified them.

Outside version control: `.venv/` with the pinned tools, and Qt 6.12.1
`msvc2022_64` at `C:\Qt\6.12.1\msvc2022_64`. The stray `aqtinstall.log` that
existed at the repository root before the tranche was deleted with the owner's
approval, after a copy was saved to the agent's scratchpad.

## Governance document hashes

Task 2 table. Each root copy equals its depot file
(`development-policies/references/`) and the tasking's expected value.

| Document | SHA-256 | Depot |
| --- | --- | --- |
| `STYLE-architecture.md` | `73c8f24df04b421033ec8ea5da0c880eefe391a0ffcf966be0f3d6dd11908042` | match |
| `STYLE-verification.md` | `eb38f0c3dda5f041b929f7b4d359765e60e72d2e5b1f95f0547524b70d219354` | match |
| `STYLE-workflow-docs.md` | `627cde58cfc981c7a249298423475b014a8b24c61559ca32b52e6f83c39ee307` | match |
| `STYLE-workflow-vocabulary.md` | `e271d37cd6032a8c5b921bfa08140884d3ec221c49b7f9621cd8d24ef5169a61` | match |
| `STYLE-upstream-contracts.md` | `7b1b29915a326abf9ea61e016ec75832f155a5409d7cd1c446162f581e378393` | match |
| `STYLE-agent-handoffs.md` | `3e33b580ab608eb1e8a65016451424c615b952bcc576ae904f757b23598028b9` | match |
| `STYLE-agent-language.md` | `9906fa05da7728855f783b0d1e57936666304ed07ec7e3f7bd80e7a5618f68e7` | match |
| `STYLE-writing.md` | `63afce1cce6c4fa48e849b3e02510c6e96073c3711f3b265abaa520f7e19b90a` | match |
| `STYLE-docs.md` | `fc4efee3ce7bc7258822628969ad7446e13746092c3e4ffd15bc3c0789697424` | match |
| `STYLE-git.md` | `abded604a70f554698ecd8f31678db21ea15d60880eafd2df2e2ddc21c996f05` | match |

LK-12, in the working tree after Task 11:

| Protected input | SHA-256 | Expected |
| --- | --- | --- |
| `STYLE-vocabulary.md` | `6e90a0a480ef73408123b2208379f91ff5ef53ebc4ad0e22e35352fd26c33949` | equal |
| `Docs/eidetic-features.md` | `42b2363e12af5b75687d7cad59443693f6aa4c5725bb4e2f702f7cc78152cc03` | equal |
| `STYLE-cpp.md` | `79dcf0e2c725b91c1ce12cfd0f7126f3e2142445dad09e17d9c02670c5425fed` | equal |

`git check-attr` reports `text: unset` for `STYLE-architecture.md` and
`Docs/eidetic-features.md`, and `text: auto` with `eol: lf` for
`src/main.cpp`, so git stores the governance documents unchanged. The Task 12
table, computed over a fresh clone, is pending.

## Upstream primary-source conclusions

Each conclusion names the upstream primary source read and the task it
constrains.

- **Qt "Supported platforms" for Qt 6.12.** Windows 10 (1809 or later) and
  Windows 11 x86_64 are supported with MSVC 2026 and MSVC 2022; macOS 14.4 or
  later with Xcode 16 or later. The `macos-15` runner and both local and CI
  compilers fall inside this table. The listing of MSVC 2026 supports A02.
- **Qt release lifecycle (`qt-releases.html`).** Qt 6.8 is labeled LTS (its
  6.8.9 release is commercial only). Qt 6.12.1 is listed, supported until
  2031-09-30, without an LTS label (decision 3).
- **Microsoft "C++ binary compatibility between Visual Studio versions"
  (updated 2025-11-07).** Binaries built with toolsets from Visual Studio 2015
  through 2026 are compatible, provided the link uses a toolset at least as
  recent as the newest input; the exception is code compiled with `/GL` or
  linked with `/LTCG`. A v145 (Visual Studio 2026) link against the v143-built
  Qt binaries is therefore supported, which A02 relies on. The project sets
  neither `/GL` nor `/LTCG`.
- **Qt LGPL obligations and "Licenses used in Qt".** LGPLv3 use requires the
  license text or a link, a prominent notice, the Qt source code or a written
  offer, and the user's ability to relink with a modified Qt. Dynamic linking
  as replaceable DLLs provides relinking. "Licenses used in Qt" lists bundled
  components for Qt Core, Qt GUI, Qt SQL (SQLite), and Qt Test, and no separate
  section for Qt Widgets. None of Core, Gui, Sql, Widgets, or Test is a
  GPL-only module. `THIRD-PARTY-NOTICES.md` states the modules, LGPLv3,
  dynamic linking, and the Qt 6.12.1 source location, and defers the complete
  bundled-component list to Tranche 19, which ships the binaries.
- **aqtinstall.** Release 3.3.0 cannot install Qt 6.12.1 on Windows, because
  since Qt 6.11 `download.qt.io` serves Windows archives from per-architecture
  folders; the fixes (pull requests 1000 and 1048) are merged on `master` and
  unreleased (A01). The pinned commit `4c75985…` lists `win64_msvc2022_64` and
  `clang_64` and installs Qt 6.12.1. Its `aqt/metadata.py` maps `clang_64` for
  Qt 6.1.2 and later to the folder `macos`, which sets the macOS
  `CMAKE_PREFIX_PATH` in `ci.yml` line 134. The conclusions come from running
  `aqt list-qt` and `aqt install-qt` and from the aqtinstall code and pull
  requests; the readthedocs page was not cited separately.
- **Qt CMake manual.** `qt_standard_project_setup(REQUIRES 6.12)` makes an
  older Qt a configure error, turns on `AUTOMOC` and `AUTOUIC`, includes
  `GNUInstallDirs`, and on Windows sets `CMAKE_RUNTIME_OUTPUT_DIRECTORY` to the
  top build directory, which places `eidetic.exe` at
  `build\<preset>\eidetic.exe` as the README states.
- **CMake documentation.** `COMPILE_WARNING_AS_ERROR` (CMake 3.24) emits `-WX`
  for MSVC, and the compile commands show it. `ENVIRONMENT_MODIFICATION` (CMake
  3.22) supports `path_list_prepend`. `PASS_REGULAR_EXPRESSION` replaces the
  exit-status test, but a timeout still fails the test. Test properties accept
  generator expressions, so the generator-expression fixture regex writes
  `[$]<` for a literal `$<`. Presets schema version 6 needs CMake 3.25, which
  matches `cmake_minimum_required(VERSION 3.25)`; the pinned CMake 4.5.1 reads
  it.
- **clang-format and clang-tidy (pinned versions).** clang-format 23.1.5 loads
  the Qt `_clang-format` file with `Standard: c++20`. clang-tidy 23.1.6 reports
  "No config errors detected" for `.clang-tidy` and flags the planted
  `modernize-use-nullptr` fixture. These conclusions come from running the
  pinned tools.
- **Qt `_clang-format` at `qt/qt5` tag `v6.12.1`.** The download has SHA-256
  `0989185212411e830b4ff0d75ee4bbb598f6c5c7ba9af1bbc3a3233ad4306d9d`. A binary
  comparison shows that `.clang-format` differs from it only at offsets 166 and
  167 (`17` to `20`). The file carries Olivier Goffart's BSD-3-Clause notice,
  reproduced in `THIRD-PARTY-NOTICES.md` with the text of `LICENSES/BSD-3-Clause.txt`
  from the same tag.
- **GitHub Actions runners and actions.** The `actions/runner-images` README
  lists `windows-2022` and `macos-15` (arm64) without a deprecation notice. The
  tags resolve to the K03 commits: `actions/checkout` `v7.0.1` is
  `3d3c42e5aac5ba805825da76410c181273ba90b1`, and `actions/setup-python`
  `v7.1.0` is `6d4fd22b20465ccc0f7354476588e8df7c9ca0e0`.
- **MIT license text (opensource.org).** `LICENSE` holds the text with
  `Copyright (c) 2026 Brenden Alkire`. It uses straight quotes where the web
  page renders curly ones, and its paragraphs are wrapped; the wording is
  unchanged.

## Red-state demonstrations

### Task 3, governance check

The self-test copies a complete tree and removes each of the 12 names in turn;
each subtest requires exit 1 and the line `governance-check: missing <name>`.
With `STYLE-architecture.md` removed from a check-script copy's required list,
the subtest for that name fails, so the self-test detects a weakened list.

### Task 7, placeholder executable

With `src/main.cpp` changed to `return app.exec();`, `ctest` reported
`eidetic_placeholder_exits_zero ***Timeout 10.01 sec` and exited 8. The file
was restored to `return 0;`, and the test passed again.

### Task 8, link policy

1. `Qt6::Widgets` added to the `PUBLIC` links of `eidetic_core` in
   `src/core/CMakeLists.txt`: `cmake --preset windows-msvc-x64-debug` exited 1
   with `eidetic_core links a forbidden library: Qt6::Widgets`.
2. The same library added as `PRIVATE`: the same message, because the policy
   unwraps `$<LINK_ONLY:...>`.
3. The policy's allowlist test disabled in `cmake/EideticLinkPolicy.cmake`:
   `core_link_policy_rejects_widgets`, `core_link_policy_rejects_win32_library`,
   and `core_link_policy_rejects_platform_widgets` failed with "Required regular
   expression not found"; the others passed.

Both files were restored and their hashes checked; the Debug `ctest` then
passed 9 of 9.

### Task 13, pull request

Pending; the section "Task 13 commands" lists the patch and the expected
failures.

## Task 9 checks

The row checker read `Docs/manual-matrix.md` and reported 29 rows in the R18
order, each with the fields Lock item(s), Executing tranche, Preconditions,
Steps, Expected result, and a results table whose only row is "Not yet
executed". The mapping is:

- M-HK-1 and M-HK-2: L01, L02; Tranche 8
- M-OV-1: L03; Tranche 7
- M-DPI-1 to M-DPI-3: L04; Tranche 7
- M-WIN-1: L05; Tranche 9
- M-FS-1: L06; Tranche 7
- M-CB-1 to M-CB-12: L15; Tranche 5
- M-ING-1: L18; Tranche 16
- M-DEL-1: L23; Tranche 11
- M-FOC-1: L26 and L37; Tranche 15
- M-NET-1: L30; Tranche 18
- M-PORT-1: L31; Tranche 19
- M-PKG-1: L34; Tranche 19
- M-PKG-2 to M-PKG-4: L34; Tranche 21

No manual matrix row was executed in this tranche, because none of their
contracts exists yet.

The proscribed-term search covered every proscribed alternate in
`STYLE-vocabulary.md` and the word "screenshot" over `README.md`, `LICENSE`,
`THIRD-PARTY-NOTICES.md`, and `Docs/manual-matrix.md`. Three hits were real and
were fixed: "keep" (proscribed for "pin") and "library" (proscribed for
"history") in the README description, and "the Windows capture tool" in
M-ING-1, now "Snipping Tool". The remaining hits are other senses and stay:
"Lock item" (workflow vocabulary), the mandated heading "How to record a
result", "text editor" and "web browser" (other applications), "winget
manifest" and "Scoop manifest" (package-manager terms), "dynamic-link library"
and "source code" (Microsoft and LGPL terms in the notices), and the verbatim
MIT and BSD-3-Clause texts. `governance_check.py --root .` exited 0 after the
edits, and no repository document cites a depot path as an authority.

## Task 10 inspection checklist

Line numbers refer to `.github/workflows/ci.yml` (180 lines, LF, no tabs).

Positive contract:

- `on:` holds `push` (line 4), `pull_request` (line 5), and
  `workflow_dispatch` (line 6), with no filters. Workflow `env` sets
  `EIDETIC_QT_VERSION: "6.12.1"` (line 12).
- The seven K11 jobs and names: `build-test-windows` / `G1 G2
  build-test-windows` (lines 15 and 16), `clang-format` / `G3 clang-format`
  (50, 51), `clang-tidy` / `G4 clang-tidy` (68, 69), `platform-leak-check` /
  `G5 platform-leak-check` (97, 98), `core-macos` / `G6 core-macos` (117,
  118), `governance-check` / `G7 governance-check` (144, 145), and
  `ownership-check` / `G8 ownership-check` (162, 163).
- Runner labels: `windows-2022` at lines 17, 52, 70, 99, 146, and 164;
  `macos-15 # macOS 15 arm64` at line 119.
- Every job starts with `actions/checkout@3d3c42e… # v7.0.1`, then
  `actions/setup-python@6d4fd22… # v7.1.0` with `python-version: "3.13"`, then
  `python -m pip install -r tools/requirements.txt`: lines 26 to 31, 57 to 62,
  75 to 80, 104 to 109, 124 to 129, 151 to 156, and 169 to 174.
- Qt installation with `--outputdir ${{ runner.temp }}/Qt`: Windows at lines
  34 and 83 (`win64_msvc2022_64`), macOS at line 132 (`clang_64`).
  `CMAKE_PREFIX_PATH` is appended to `GITHUB_ENV` at lines 36, 85, and 134.
- `./tools/Enter-MsvcEnvironment.ps1 -ExportToGitHubEnv` in both Windows build
  jobs: lines 38 and 87.
- `build-test-windows`: step "G1 configure and build" (line 41) runs
  `cmake --preset` (43) and `cmake --build --preset` (45); step "G2 test"
  (47) runs `ctest --preset` (48). The matrix is `config: [debug, release]`.
- `clang-format`: self-test (64), then `format_check.py --root .` (66).
- `clang-tidy`: Debug configure (89) and build (91), self-test (93), then
  `tidy_check.py --root . -p build/windows-msvc-x64-debug` (95).
- `platform-leak-check`: self-tests (111, 113), then the script with `--root .`
  (115). `governance-check`: self-test (158), script (160).
  `ownership-check`: self-tests (176, 178), script (180).
- `core-macos`: `cmake --preset macos-core` (138), `cmake --build --preset
  macos-core` (140), `ctest --preset macos-core` (142).

Negative contract: a search for `continue-on-error`, `if:`, `paths`,
`-latest`, and `cache` finds nothing. The only `uses:` entries are the two
pinned first-party actions. The only `pip install` reads the pinned
requirements file. The YAML holds no list of documents, headers, tokens, or
extensions; the only list is the matrix `[debug, release]`.

Additions beyond the contract, each without effect on the negative contract:

- `permissions: contents: read` at workflow level.
- `fail-fast: false` on the matrix, so that a failure in one configuration does
  not cancel the other and both report a result on the Task 13 pull request.
- `test_cpp_source.py` runs as a self-test step in `platform-leak-check` and
  `ownership-check`, because both scripts use `tools/checks/cpp_source.py`.
- The Windows jobs use `shell: pwsh` and run one native command per step,
  because the GitHub `pwsh` wrapper returns only the last command's exit
  status. The one two-command step, "G1 configure and build", checks
  `$LASTEXITCODE` after each command.
- Qt installation steps run with `working-directory: ${{ runner.temp }}`, so
  that `aqtinstall.log` is not written into the checkout.
- "Show tool versions" steps (lines 39 and 135) print the tool versions,
  and on macOS the machine architecture, to the log.

GitHub validates the workflow syntax on the first push (Task 12). The local
run of `tools/Enter-MsvcEnvironment.ps1 -ExportToGitHubEnv` against a
temporary `GITHUB_ENV` file wrote 42 `NAME=value` lines in UTF-8 without a
byte order mark and exited 0; that run used Windows PowerShell 5.1, because
PowerShell 7 is not installed on the development machine.

## Task 11 transcript

The fresh tree was a `robocopy /E` copy of the working tree that excluded
`build`, `.venv`, `.git`, and `__pycache__`, placed in the agent's scratchpad.
Each README section ran in a new `powershell.exe -NoProfile -ExecutionPolicy
Bypass` process that printed `VCINSTALLDIR=[] VIRTUAL_ENV=[]
CMAKE_PREFIX_PATH=[]` at its start, so no step ran in a prepared shell.
`-ExecutionPolicy Bypass` stands in for the README's `Set-ExecutionPolicy
-Scope Process` note.

### Run 1

| Command | Exit | Relevant output |
| --- | --- | --- |
| `python -m venv .venv` | 0 | |
| `.venv\Scripts\python -m pip install -r tools/requirements.txt` | 0 | `aqtinstall-3.3.1.dev180`, `clang-format-23.1.5`, `clang-tidy-23.1.6`, `cmake-4.5.1`, `ninja-1.13.2` |
| `aqt.exe install-qt windows desktop 6.12.1 win64_msvc2022_64 --outputdir C:\Qt` (from `$env:TEMP`) | 0 | `Finished installation` |
| `. tools\Enter-MsvcEnvironment.ps1` | | `MSVC environment from C:\Program Files\Microsoft Visual Studio\18\Community (42 variables applied)` |
| Debug configure, build, `ctest` | 0, 0, 0 | `100% tests passed out of 9` |
| Release configure, build | 0, 0 | |
| Release `ctest` | 8 | `core_link_policy_rejects_generator_expression` failed |

The failing test's fixture configure stopped in CMake's compiler check:
`rc.exe` reported `error RC2136 : missing '=' in EXSTYLE=<flags>` on the
check's manifest resource. The fixture's build directory was
`<clone>\build\windows-msvc-x64-release\tests\checks\cmake-link\rejects-generator-expression`,
and the paths inside its compiler check reached about 239 characters before
the file names. The Windows Resource Compiler does not accept such long paths.
The same fixture under `windows-msvc-x64-debug`, two characters shorter,
passed. The repository at `d:\Research\Eidetic` passed because its root is
about 60 characters shorter than the scratchpad copy's.

Repair, within the contract of Task 8 (whose Files field lists
`tests/checks/CMakeLists.txt`): each fixture now configures in
`${PROJECT_BINARY_DIR}/lp/<fixture name>`, 21 characters shorter, with a
comment naming the reason. The contract's form
`-B <binary dir>/<fixture name>` is unchanged.

### Run 2

A new copy, and both sessions from step 1:

| Command | Exit | Relevant output |
| --- | --- | --- |
| `python -m venv .venv` | 0 | |
| `pip install -r tools/requirements.txt` | 0 | |
| `aqt install-qt ...` | 0 | `Finished installation` |
| Debug configure, build, `ctest` | 0, 0, 0 | `100% tests passed out of 9` |
| Release configure, build, `ctest` | 0, 0, 0 | `100% tests passed out of 9` |
| `python -m unittest discover -s tests/checks -p "test_*.py"` | 0 | `Ran 33 tests`, `OK` |
| `format_check.py --root . --clang-format .venv\Scripts\clang-format.exe` | 0 | `format-check: 4 files checked` |
| `tidy_check.py --root . -p build\windows-msvc-x64-debug --clang-tidy .venv\Scripts\clang-tidy.exe` | 0 | `tidy-check: 3 translation units checked` |
| `platform_leak_check.py --root .` | 0 | `platform-leak-check: 4 files checked, no violation` |
| `ownership_check.py --root .` | 0 | `ownership-check: 3 files checked, no violation` |
| `governance_check.py --root .` | 0 | `governance-check: 12 documents present` |
| `dumpbin /dependents build\windows-msvc-x64-release\eidetic.exe` | 0 | `Qt6Widgets.dll`, `VCRUNTIME140.dll`, five `api-ms-win-crt-*` DLLs, `SHELL32.dll`, `KERNEL32.dll` (decision 1) |
| `build\windows-msvc-x64-release\eidetic.exe`, with the README "Run" `PATH` line | 0 | |
| `build\windows-msvc-x64-debug\eidetic.exe` | 0 | |

Steps 6 to 8, in the working tree:

| Step | Result |
| --- | --- |
| 6. `git grep --no-index -n -E "(^\|[^A-Za-z])[A-Za-z]:[\\/]\|/Users/\|/opt/" -- CMakePresets.json CMakeLists.txt cmake src tests/CMakeLists.txt tests/core .github` | exit 1, no match |
| 7. SHA-256 of the three protected inputs | equal to LK-12 (table above) |
| 8. `#include` lines in `src/main.cpp` | line 2, `#include <QApplication>`, only |

Supporting `dumpbin /dependents` output for decision 1: Debug `eidetic.exe`
imports `Qt6Widgetsd.dll` and `Qt6Cored.dll`; `C:\Qt\6.12.1\msvc2022_64\bin\Qt6Widgets.dll`
imports `Qt6Gui.dll` and `Qt6Core.dll`; `Qt6Gui.dll` imports `Qt6Core.dll`.

After the repair, the repository's own Debug and Release builds were
reconfigured, rebuilt, and tested: 9 of 9 pass in each, with the fixtures in
`build\<preset>\lp\`.

G6 (`core-macos`) was not verified locally, because the development machine
runs Windows only. The macOS preset condition (`hostSystemName` equals
`Darwin`) and the macOS Qt folder are first exercised by the CI run in Task 12.

## Task 12 commands

The project owner runs these commands from `d:\Research\Eidetic`. The agent ran
none of them.

1. Create the empty public repository:

   ```powershell
   gh repo create brendenalkire/eidetic --public
   ```

2. Stage the tranche. To leave the workflow documents out, use the second form.

   ```powershell
   git add -A
   # or, without the workflow documents:
   git add -A -- . ':(exclude).workflow-docs'
   ```

   Before committing, the line endings in the index can be checked with the
   read-only `git ls-files --eol`: every file shows `i/lf`; the 12 governance
   documents and `Docs/eidetic-features.md` also show `attr/-text`.

3. Commit, following `STYLE-git.md` (present tense, imperative, first line at
   most 72 characters):

   ```powershell
   git commit -m "Add repository skeleton, governance documents, and CI gates"
   ```

4. Add the remote and push:

   ```powershell
   git remote add origin https://github.com/brendenalkire/eidetic.git
   git push -u origin main
   ```

5. After the first run on `main` completes green, require the eight checks.
   `strict` and `enforce_admins` are the owner's choice; with `enforce_admins`
   set, the owner's account is held to the checks as well.

   ```powershell
   $protection = @'
   {
     "required_status_checks": {
       "strict": true,
       "checks": [
         {"context": "G1 G2 build-test-windows (debug)"},
         {"context": "G1 G2 build-test-windows (release)"},
         {"context": "G3 clang-format"},
         {"context": "G4 clang-tidy"},
         {"context": "G5 platform-leak-check"},
         {"context": "G6 core-macos"},
         {"context": "G7 governance-check"},
         {"context": "G8 ownership-check"}
       ]
     },
     "enforce_admins": true,
     "required_pull_request_reviews": null,
     "restrictions": null
   }
   '@
   $protection | gh api -X PUT repos/brendenalkire/eidetic/branches/main/protection --input -
   ```

The agent then verifies with read-only commands:

```powershell
gh run list --repo brendenalkire/eidetic --branch main --limit 1
gh run view <run-id> --repo brendenalkire/eidetic
gh run view <run-id> --repo brendenalkire/eidetic --log --job <core-macos-job-id>
gh api repos/brendenalkire/eidetic/branches/main/protection
git clone https://github.com/brendenalkire/eidetic <scratchpad>\clone
git log --format='%an %ae'
```

In the clone, it recomputes the governance and LK-12 hash tables. If a job
fails, the agent diagnoses it, edits the file that caused it in the working
tree, and gives the owner the change to commit.

### Task 12 results

The owner created the repository, committed `a03374c04a666a2c32e1174571b02e2014b2365a`
("Add repository skeleton, governance documents, and CI gates", 118 files,
including `.workflow-docs/`), pushed `main`, and set branch protection.

CI run `49187371794` on `main` (push, `completed success`), with its jobs:

| Job | Job ID | Result | Evidence in the log |
| --- | --- | --- | --- |
| `G1 G2 build-test-windows (debug)` | 151314131106 | success | Visual Studio 2022 Enterprise, MSVC 19.44.35230.0, CMake 4.5.1; `100% tests passed out of 9` |
| `G1 G2 build-test-windows (release)` | 151314131027 | success | the same toolchain; `100% tests passed out of 9` |
| `G3 clang-format` | 151314131079 | success | self-test `Ran 4 tests`, `OK`; `format-check: 4 files checked` |
| `G4 clang-tidy` | 151314130826 | success | self-test `Ran 4 tests`, `OK`; `tidy-check: 3 translation units checked` |
| `G5 platform-leak-check` | 151314131153 | success | self-tests `Ran 11 tests` and `Ran 5 tests`, `OK`; `platform-leak-check: 4 files checked, no violation` |
| `G6 core-macos` | 151314131028 | success | image `macos-15-arm64`, `uname -m` prints `arm64`, AppleClang 17.0.0.17000013; `tst_BuildVersion` passed; `100% tests passed out of 8` |
| `G7 governance-check` | 151314131060 | success | self-test `Ran 5 tests`, `OK`; `governance-check: 12 documents present` |
| `G8 ownership-check` | 151314131020 | success | self-tests `Ran 11 tests` and `Ran 4 tests`, `OK`; `ownership-check: 3 files checked, no violation` |

The macOS count is eight because `EIDETIC_CORE_ONLY` omits the placeholder
executable and its test (K05).

`gh api repos/brendenalkire/eidetic/branches/main/protection` reports
`strict: true`, `enforce_admins: true`, and the required checks
`G1 G2 build-test-windows (debug)`, `G1 G2 build-test-windows (release)`,
`G3 clang-format`, `G4 clang-tidy`, `G5 platform-leak-check`,
`G6 core-macos`, `G7 governance-check`, and `G8 ownership-check`.

In a fresh `git clone https://github.com/brendenalkire/eidetic`, each of the
10 copied governance documents has the SHA-256 of the Task 2 table and matches
its depot file, the three LK-12 hashes hold, `git ls-files` lists 118 files,
no file is stored with CRLF in the index, and `git log --format='%H %an'`
shows the single commit by Brenden Alkire.

## Task 13 commands

The project owner runs these commands after Task 12. They plant exactly the
three violations of the tasking.

```powershell
git switch -c check/red-state main
New-Item -ItemType Directory -Force src\ui | Out-Null
Set-Content -Path src\ui\RedState.cpp -Encoding ascii -Value '// SPDX-License-Identifier: MIT', '#include <windows.h>'
git rm STYLE-architecture.md
(Get-Content src\core\CMakeLists.txt -Raw).Replace('PUBLIC Qt6::Core Qt6::Gui Qt6::Sql)', 'PUBLIC Qt6::Core Qt6::Gui Qt6::Sql Qt6::Widgets)') | Set-Content -NoNewline -Encoding ascii src\core\CMakeLists.txt
git add src/ui/RedState.cpp src/core/CMakeLists.txt
git status --short
git commit -m "Plant three gate violations to prove the CI gates (do not merge)"
git push -u origin check/red-state
gh pr create --base main --head check/red-state --title "Red-state gate check (do not merge)" --body "Plants three violations to prove that the CI gates fail and block the merge. Close without merging."
```

Expected checks on the pull request:

| Check | Expected | Failure output naming the violation |
| --- | --- | --- |
| `G5 platform-leak-check` | fail | `src/ui/RedState.cpp:2: angle-include: ...windows.h...` |
| `G7 governance-check` | fail | `governance-check: missing STYLE-architecture.md` |
| `G1 G2 build-test-windows (debug)` | fail | `eidetic_core links a forbidden library: Qt6::Widgets` |
| `G1 G2 build-test-windows (release)` | fail | the same message |
| `G6 core-macos` | fail | the same message, from the core-only configure |
| `G4 clang-tidy` | fail | the same message, because its Debug configure runs the policy; the tasking does not list this check |
| `G3 clang-format` | pass | `src/ui/RedState.cpp` is formatted |
| `G8 ownership-check` | pass | no ownership token is planted |

The agent then verifies with read-only commands:

```powershell
gh pr checks <number> --repo brendenalkire/eidetic
gh pr view <number> --repo brendenalkire/eidetic --json mergeStateStatus
gh run view <run-id> --repo brendenalkire/eidetic --log-failed
```

`mergeStateStatus` must be `BLOCKED`. The owner then closes the pull request
without merging and deletes the branch:

```powershell
git switch main
gh pr close <number> --repo brendenalkire/eidetic --delete-branch
```

### Task 13 results

The owner created `check/red-state`, committed
`ba8e10369913208e1313218ad0c3907e415d7d34` ("Plant three gate violations to
prove the CI gates (do not merge)"), pushed, and opened pull request 1. `git
show --stat` lists exactly three changes: `STYLE-architecture.md` deleted,
`src/core/CMakeLists.txt` with `Qt6::Widgets` added to `eidetic_core`'s
`PUBLIC` links, and `src/ui/RedState.cpp` with the SPDX line and
`#include <windows.h>`.

The workflow ran twice for the branch, once for `push` (run `49187868301`)
and once for `pull_request` (run `49187874688`), so `gh pr checks 1` lists
each check twice. Both runs gave the same results. Failure lines from the
`pull_request` run:

| Check | Job ID | Result | Failure output |
| --- | --- | --- | --- |
| `G5 platform-leak-check` | 151315778328 | fail | `src/ui/RedState.cpp:2: angle-include: <windows.h> is not a C++ standard library header or a public Qt header` |
| `G7 governance-check` | 151315778368 | fail | `governance-check: missing STYLE-architecture.md` |
| `G1 G2 build-test-windows (debug)` | 151315778251 | fail | `eidetic_core links a forbidden library: Qt6::Widgets` |
| `G1 G2 build-test-windows (release)` | 151315778382 | fail | `eidetic_core links a forbidden library: Qt6::Widgets` |
| `G6 core-macos` | 151315778049 | fail | `eidetic_core links a forbidden library: Qt6::Widgets` |
| `G4 clang-tidy` | 151315778331 | fail | `eidetic_core links a forbidden library: Qt6::Widgets` |
| `G3 clang-format` | 151315778284 | pass | |
| `G8 ownership-check` | 151315778360 | pass | |

`gh pr view 1 --json mergeStateStatus` reports `BLOCKED`. (`mergeable:
MERGEABLE` in the same output means only that the branch has no merge
conflict.)

Closing the pull request without merging and deleting the branch: pending.

## CI run identifiers

- Task 12: run `49187371794` on `main`.
- Task 13: runs `49187868301` (`push`) and `49187874688` (`pull_request`) on
  `check/red-state`, pull request 1.

## Additions and deviations beyond the tasking text

Each item stays within its task's contract; none changes a settled decision.

- `tests/checks/CMakeLists.txt` passes `--fresh` and
  `-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}` to each fixture configure, so
  that a stale fixture cache cannot hide a result and the fixture uses the
  project's compiler. Fixture build directories are under
  `${PROJECT_BINARY_DIR}/lp/` (Task 11 repair).
- `cmake/EideticLinkPolicy.cmake` also fails when `eidetic_platform` sets
  `INTERFACE_LINK_OPTIONS`, which the contract did not require.
- `tools/Enter-MsvcEnvironment.ps1` runs its body in a child scope, so that
  dot-sourcing does not change the caller's `$ErrorActionPreference`, and puts
  the Visual Studio Installer folder on `PATH` for `vcvars64.bat`, which
  otherwise prints "'vswhere.exe' is not recognized" under Visual Studio 2026.
- `.gitignore` entries: `/build/`, `/.venv/`, `/.vs/`, `/CMakeUserPresets.json`,
  `*.user`, `__pycache__/`, `*.pyc`.
- `ci.yml` additions are listed in the Task 10 checklist.

## Residual risks

- The platform-leak check does not detect computed includes (`#include MACRO`),
  `_Pragma("comment(...)")`, or a quoted `__has_include("...")` target. The
  rule that forbids including a Win32 implementation header from outside
  `src/main.cpp` and `src/app/` covers `src/platform/win/` only, not
  `tests/platform/win/` or `tests/helpers/win/`.
- The clang-tidy self-test uses `clang++` command lines, not MSVC
  compile-command entries; the repository run of `tidy_check.py` over the MSVC
  compile database covers that case locally.
- The fixture configures can still exceed the Windows path limit if the
  repository root is about 80 characters deeper than `d:\Research\Eidetic`.
- The CI path through PowerShell 7, the macOS preset condition, and the macOS
  Qt folder are unverified until the first CI run.
- The aqtinstall pin is an unreleased `master` commit (A01); a later release
  can replace it.

## Command log

The full log of shell commands run by the agent in this session is in
`03-01_tranche-01--completion-report-1--command-log.txt` beside this report.
It includes the local paths noted in decision 4. Every git and `gh` invocation
in it is listed below; each is read-only.

| Command | Purpose |
| --- | --- |
| `git log --oneline` | revalidation: no commits |
| `git config --get core.autocrlf` | revalidation: `true` |
| `git status --porcelain`, `--ignored`, `-uall` | working-tree inspection |
| `git check-attr text` and `git check-attr eol` | Task 1 attribute check |
| `git grep --no-index ...` | Task 11 step 6 |
| `git diff --no-index --stat NUL NUL` | probe of `git diff` availability; compares nothing |
| `gh repo view brendenalkire/eidetic` | revalidation: the repository does not exist |
| `gh auth status` | revalidation: signed in as `brendenalkire` |
| `gh api repos/actions/checkout/git/ref/tags/v7.0.1` and `.../setup-python/git/ref/tags/v7.1.0` | K03 SHA check (GET) |
| `gh api repos/actions/runner-images/readme` | K02 runner labels (GET) |
| `gh api repos/miurahr/aqtinstall/releases`, `/commits/master`, `/pulls/<n>`, `/compare/...` | A01 research (GET) |
| `gh search issues` and `gh search prs` on `miurahr/aqtinstall` | A01 research |

No `git add`, `commit`, `branch`, `switch`, `checkout`, `push`, `tag`,
`remote`, or `config` write, and no `gh repo create`, `gh pr`, or `gh api`
call with a method other than GET, was run. The log's command 93 contains the
strings `git switch`, `git branch`, and `gh pr` only as text: it is a Python
script that edited the Task 13 section of this report, and it ran no git or
`gh` program.
