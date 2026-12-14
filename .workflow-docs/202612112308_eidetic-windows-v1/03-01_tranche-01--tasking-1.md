---
date-created: 2026-12-13T16:40:00
workflow-instrument: Tasking plan
workflow-status: Approved
workflow-agent-thread-id: claude-code/b13929e4-a1ab-4a97-b9ab-f3c1026a13c0
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
workflow-prd: .workflow-docs/202612112308_eidetic-windows-v1/01_prd.md
workflow-tranche: .workflow-docs/202612112308_eidetic-windows-v1/02_tranches.md
---

# Tasks for Tranche 1: Repository skeleton, governance documents, and CI gates

## Summary of the pre-tranche and post-tranche states

### Before the tranche

The repository `d:\Research\Eidetic` is a git repository on branch `main` with
no commits and no remote. Its working tree holds the feature specification
`Docs/eidetic-features.md`, the ratified domain vocabulary
`STYLE-vocabulary.md`, the C++ style authority `STYLE-cpp.md` (ratified by the
project owner on 2026-12-13 in this tasking session), and the workflow
documents under `.workflow-docs/`. No build files, C++ code, tests, check
scripts, continuous-integration (CI) workflow, license file, or README exist.
The 10 governance documents that the PRD requires at the repository root exist
only in the bundled depot
`C:\Users\brend\.claude\skills\development-policies\references\`. The public
GitHub repository `brendenalkire/eidetic` does not exist yet; the command
`gh repo view brendenalkire/eidetic` reports that it cannot resolve the
repository. On the development machine, Visual Studio 2022 is installed, and
Qt and a CMake on `PATH` are not.

### After the tranche

The repository builds with CMake presets on Windows with MSVC x64 in Debug and
Release, and builds the core library alone on macOS. It contains:

- a static library `eidetic_core` that links only `Qt6::Core`, `Qt6::Gui`,
  `Qt6::Sql`, and the header-only target `eidetic_platform`, which a CMake
  configure-time assertion enforces
- one core function, `eidetic::core::buildVersion()`, which returns the CMake
  project version as a `QVersionNumber`, with a Qt Test suite
- a placeholder executable `eidetic` that constructs `QApplication` and exits
  with status zero, and does nothing else
- five Python check scripts under `tools/checks/` (the platform-leak check, the
  governance check, the ownership check, the formatting check, and the
  clang-tidy check), each with a self-test that runs the script against
  planted-violation fixtures and requires failure
- a GitHub Actions workflow `.github/workflows/ci.yml` whose jobs implement the
  gates G1 to G8 on pinned runner images, with Qt 6.12.1 installed by
  aqtinstall 3.3.0
- the 12 governance documents at the repository root, 10 of them copied byte
  for byte from the depot
- `README.md`, `LICENSE` (MIT, copyright holder "Brenden Alkire"),
  `THIRD-PARTY-NOTICES.md` (Qt 6 under LGPLv3), `.gitignore`, `.gitattributes`,
  and `Docs/manual-matrix.md` with all 29 manual matrix rows

The project owner creates `brendenalkire/eidetic`, commits, pushes, and marks
the eight CI job runs as required status checks on `main`. A deliberate
red-state pull request then shows that the required gates fail on planted
violations, after which the owner closes the pull request. At tranche end, G1
to G8 are green on `main` for the first time.

## Settled user decisions and environment baseline

### Decisions settled by the project owner in this tasking session (2026-12-13)

- **S01 Tranche selection.** Tranche 1 is tasked first.
- **S02 C++ style authority.** `STYLE-cpp.md` at the repository root is
  ratified as written (SHA-256
  `79dcf0e2c725b91c1ce12cfd0f7126f3e2142445dad09e17d9c02670c5425fed`). It closes
  PRD open question OQ1 and the tranche plan precondition TD02. It is the 12th
  governance document.
- **S03 Qt pin.** Qt 6.12 LTS, patch 6.12.1. On 2026-12-13, aqtinstall 3.3.0
  lists `6.12.1` for `windows desktop`, and `download.qt.io` publishes
  `qt.qt6.6121.win64_msvc2022_64` for Windows and `clang_64` for macOS. The
  Qt "Supported platforms" page for Qt 6.12 lists MSVC 2022 on Windows 10 and
  Windows 11 x86_64, and macOS 14.4 or later with Xcode 16 or later.
- **S04 Repository.** Public GitHub repository `brendenalkire/eidetic`, owned by
  the project owner's personal account `brendenalkire`. The project owner
  creates it; no agent creates it.
- **S05 Copyright holder.** The `LICENSE` line reads
  `Copyright (c) 2026 Brenden Alkire`.

### Settled decisions inherited from the PRD and tranche plan

- D01: C++20, Qt 6 Widgets, CMake with presets, MSVC on Windows x64, Qt
  installed in CI with aqtinstall, Qt Test, clang-format and clang-tidy as CI
  gates, permissive third-party licenses only.
- D17: public GitHub repository, GitHub Actions on Windows runners plus one
  macOS runner for `core-macos`.
- D35: the 10 depot governance documents are copied to the repository root.
- D36: MIT license; Qt linked dynamically under LGPLv3 using only
  LGPL-licensed Qt modules; no code copied or adapted from Flameshot, ShareX,
  or Greenshot.
- TD01: Tranche 1 holds the build system, CI gates, and governance documents;
  domain types belong to Tranche 2.
- TD15: the `ownership-check` gate (G8) and its five rules.
- The PRD non-negotiable protections: no account, telemetry, cloud storage, or
  network request other than the update check; the original PNG is never
  modified; the index is never the only record of any capture field; MIT
  licensing with no GPL code and Qt linked dynamically; no focus theft after
  capture.

### Tasking-level decisions recorded here

Each decision below resolves a point that the tranche leaves to tasking. The
project owner ratifies all of them by setting this file's `workflow-status` to
`Approved`, unless the owner amends one first.

- **K01 Tool pins.** One file, `tools/requirements.txt`, pins every Python-
  installed tool: `aqtinstall==3.3.0`, `clang-format==23.1.5`,
  `clang-tidy==23.1.6`, `cmake==4.5.1`, and `ninja==1.13.2`. These were the
  latest PyPI releases on 2026-12-13. clang-format 23.1.5 loads the Qt
  `_clang-format` file with `Standard: c++20`. clang-tidy 23.1.6 reports "No
  config errors detected" for the `STYLE-cpp.md` configuration and rejects a
  planted `modernize-use-nullptr` violation. CI and local development install
  from this file. Python is 3.13 in CI (`actions/setup-python`).
- **K02 Runner labels.** All Windows jobs use `windows-2022` (Windows Server
  2022, Visual Studio 2022, which matches the Qt `win64_msvc2022_64` binaries).
  The `core-macos` job uses `macos-15`, which is the macOS 15 arm64 image; the
  workflow records the architecture in a comment. Both labels are listed as
  generally available in the `actions/runner-images` README on 2026-12-13. No
  job uses a `-latest` label.
- **K03 Actions.** The workflow uses only the first-party actions
  `actions/checkout` and `actions/setup-python`, each pinned by full commit
  SHA, with the release tag in a trailing comment: `actions/checkout` `v7.0.1`
  is `3d3c42e5aac5ba805825da76410c181273ba90b1`; `actions/setup-python`
  `v7.1.0` is `6d4fd22b20465ccc0f7354476588e8df7c9ca0e0`. No third-party
  action is used. The MSVC developer environment comes from the repository
  script `tools/Enter-MsvcEnvironment.ps1`.
- **K04 Generator.** Windows presets use the Ninja generator with `cl.exe`, so
  that CMake writes `compile_commands.json` for clang-tidy. The script
  `tools/Enter-MsvcEnvironment.ps1` locates Visual Studio 2022 with
  `vswhere.exe` (`-version [17.0,18.0)`, requiring
  `Microsoft.VisualStudio.Component.VC.Tools.x86.x64`), runs `vcvars64.bat`,
  and applies the resulting environment to the current PowerShell session, or
  appends it to the file named by `GITHUB_ENV` when the switch
  `-ExportToGitHubEnv` is given. That switch is the only difference between the
  local and CI paths.
- **K05 Core-only build.** The CMake option `EIDETIC_CORE_ONLY` (default
  `OFF`) configures only `eidetic_core`, `eidetic_platform`, their tests, and
  the CMake link-policy self-tests. The `macos-core` preset sets it to `ON`.
  With it `ON`, CMake does not look for `Qt6::Widgets` and does not define
  `eidetic_platform_win` or `eidetic`.
- **K06 Include convention.** Project headers are included with double quotes,
  relative to `src/`, for example `#include "core/BuildVersion.h"`.
  `eidetic_core` and `eidetic_platform` publish `${PROJECT_SOURCE_DIR}/src` as
  their include directory.
- **K07 Project version.** `project(Eidetic VERSION 0.1.0 LANGUAGES CXX)`.
- **K08 Line endings.** `.gitattributes` holds exactly these rules, in this
  order: `* text=auto eol=lf`; `*.bat text eol=crlf`; `*.cmd text eol=crlf`;
  `*.png binary`; `/STYLE-*.md -text`; `/Docs/eidetic-features.md -text`. The
  depot governance documents use CRLF line endings without a byte order mark,
  and the global git setting `core.autocrlf` on the development machine is
  `true`. Without the `-text` rules, a fresh clone would not be byte-identical
  to the depot.
- **K09 Platform-leak rule set.** `tools/checks/platform_leak_check.py`
  implements the "Platform confinement" rules of the ratified `STYLE-cpp.md`
  with an allowlist, not a denylist, as specified in Task 4. It scans `src/` and
  `tests/` and exempts `src/platform/win/`, `tests/platform/win/`,
  `tests/helpers/win/`, and `tests/checks/fixtures/`.
- **K10 Ownership rule set.** `tools/checks/ownership_check.py` scans `src/`
  only, because the TD15 rules govern production modules; tests may construct
  `QSettings` or read the clipboard to inspect results. Each rule allows exact
  repository-relative paths, not file-name stems, as specified in Task 5. The
  Win32 implementation of `HotkeyService` is fixed at
  `src/platform/win/Win32HotkeyService.h` and
  `src/platform/win/Win32HotkeyService.cpp`. `ClipboardPublisher` is fixed at
  `src/core/ClipboardPublisher.h` and `src/core/ClipboardPublisher.cpp`. A later
  tranche that moves one of these files updates the rule table, the passing
  fixture, and the self-test in the same task, and records the reason.
- **K11 CI job layout.** The workflow defines seven job identifiers:
  `build-test-windows` (matrix `config: [debug, release]`; G1 and G2 as
  separately named steps), `clang-format` (G3), `clang-tidy` (G4),
  `platform-leak-check` (G5), `core-macos` (G6), `governance-check` (G7), and
  `ownership-check` (G8). Their `name:` values are, in the same order,
  `G1 G2 build-test-windows`, `G3 clang-format`, `G4 clang-tidy`,
  `G5 platform-leak-check`, `G6 core-macos`, `G7 governance-check`, and
  `G8 ownership-check`; GitHub appends the matrix value, so the Windows
  build checks appear as `G1 G2 build-test-windows (debug)` and
  `G1 G2 build-test-windows (release)`. Each run therefore shows eight job
  runs. The project owner marks all eight as required status checks on `main`.
- **K12 Platform target scaffold.** `eidetic_platform` is an `INTERFACE`
  library with no headers in this tranche. `eidetic_platform_win` is an
  `INTERFACE` library defined only on Windows, because CMake rejects a `STATIC`
  library without C++ files. The first tranche that adds a C++ file under
  `src/platform/win/` converts `eidetic_platform_win` to `STATIC`.
- **K13 Check implementation language.** Check scripts and their self-tests use
  Python 3 and its standard library only. Self-tests use `unittest`.
- **K14 Red-state pull request.** Task 13 proves the gates on GitHub itself
  with a temporary pull request that plants three violations. It is never
  merged.

### Amendments ratified during execution (2026-12-13)

The project owner ratified A01 and A02 during Task 1, after revalidation
found two facts that differ from this file, and A03 and A04 after Task 11. Each amendment
supersedes the named text in this file; every other decision stands.

- **A01 amends K01 (aqtinstall pin form).** aqtinstall 3.3.0, the latest
  release on PyPI, cannot install Qt 6.12.1 on Windows:
  `aqt list-qt windows desktop --arch 6.12.1` and
  `aqt install-qt windows desktop 6.12.1 win64_msvc2022_64` exit 1, because
  aqtinstall 3.3.0 requests `qt6_6121/qt6_6121/Updates.xml`, and since Qt 6.11
  `download.qt.io` serves Windows archives from per-architecture folders such
  as `qt6_6121/qt6_6121_msvc2022_64/`. The fixes are merged on the aqtinstall
  `master` branch (pull requests 1000 and 1048) but are not released.
  `tools/requirements.txt` therefore pins aqtinstall by full commit SHA:
  `aqtinstall @ git+https://github.com/miurahr/aqtinstall@4c759852b1108cc801d8e24979136b895b5155d4`
  (reports `v3.3.1.dev180`). With this pin, `aqt list-qt` lists
  `win64_msvc2022_64` for Windows and `clang_64` for macOS, and
  `aqt install-qt` installs Qt 6.12.1 into `C:\Qt`. The Qt version stays
  6.12.1 (S03). Every reference in this file to "aqtinstall 3.3.0" means this
  pin. A later aqtinstall release that supports the Qt 6.11+ Windows layout
  may replace the SHA pin with a version pin.
- **A02 amends K04 and the environment baseline (local MSVC).** The
  development machine has Visual Studio Community 2026 (version 18, MSVC
  toolset v145), not Visual Studio 2022. `tools/Enter-MsvcEnvironment.ps1`
  calls `vswhere.exe` with `-version [17.0,19.0)` and `-latest`, requiring
  `Microsoft.VisualStudio.Component.VC.Tools.x86.x64`, so that it selects
  Visual Studio 2022 or Visual Studio 2026. Scope of the exception: local
  development builds only. CI is unchanged: the `windows-2022` runner has only
  Visual Studio 2022, so G1, G2, and G4 run with the Visual Studio 2022
  toolset that `STYLE-cpp.md` names. `STYLE-cpp.md` is not edited (LK-12).
  The `README.md` "Prerequisites" section names Visual Studio 2022 or Visual
  Studio 2026 with the C++ desktop workload. The completion report records the
  Microsoft binary-compatibility statement that permits a v145 link against
  the v143-built Qt binaries.
- **A03 amends LK-07 and Task 11 step 4 (`dumpbin` artifact).** Ratified by
  the project owner after Task 11. The MSVC linker records a DLL import only
  for a DLL whose symbols the program references. The placeholder that LK-10
  mandates calls only the `QApplication` constructor and destructor, which
  Qt Widgets exports, so the Release `eidetic.exe` imports `Qt6Widgets.dll`
  alone and the Debug build imports `Qt6Widgetsd.dll` and `Qt6Cored.dll`.
  `Qt6Widgets.dll` imports `Qt6Gui.dll` and `Qt6Core.dll`. The artifact is
  therefore the `dumpbin /dependents` output of `eidetic.exe` together with
  that of `Qt6Widgets.dll`. The completion condition of LK-07 is unchanged.
  `src/main.cpp` gains no Qt call to produce extra imports, because that would
  break LK-10. LK-07, the "Positive checks" list, and Task 11 step 4 carry the
  amended text.
- **A04 corrects the project documentation directory to `Docs/`.** Ratified
  by the project owner after Task 11. The repository's documentation
  directory is `Docs/`, which already holds `Docs/eidetic-features.md` and
  which K08 names in `.gitattributes`; Windows cannot hold a second directory
  `docs/`. Every project path written `docs/` in this file, the PRD, and the
  tranche plan now reads `Docs/`, including `Docs/manual-matrix.md`.

### Environment baseline

- Qt 6.12.1 on every job; Windows architecture `win64_msvc2022_64`, macOS
  architecture `clang_64`; installed with aqtinstall 3.3.0 from
  `tools/requirements.txt`. Locally, Qt is installed at `C:\Qt\6.12.1\msvc2022_64`,
  outside the repository.
- CMake finds Qt only through the `CMAKE_PREFIX_PATH` environment variable. No
  preset, CMake file, or workflow file contains an absolute path to a local Qt
  installation. The workflow sets `CMAKE_PREFIX_PATH` from `${{ runner.temp }}`.
- The local Python virtual environment is `.venv/` at the repository root and
  is ignored by git. No development file is written under
  `%LOCALAPPDATA%\Eidetic`, because that folder is the installed build's data
  root (D23) and later tranches test it.
- No package manifest, lock file, submodule, or vendored dependency is added.
- The workflow defines the Qt version once, as the workflow-level environment
  variable `EIDETIC_QT_VERSION: "6.12.1"`.

## Governance

Read each document below line by line before starting any task, and comply
with it in every file and report the tranche produces. Until Task 2 completes,
read items 1 to 10 from the depot
`C:\Users\brend\.claude\skills\development-policies\references\`. From the end
of Task 2, read them from the repository root; the root copies are the
authority.

1. `STYLE-architecture.md`: one invariant has one named responsible entity;
   anti-fixes are prohibited; the authorization boundary bounds disruptive
   change; every tranche begins and ends green.
2. `STYLE-verification.md`: verification must fail the historical bad shape;
   "the suite passes" is not proof; responsible-entity verification.
3. `STYLE-workflow-docs.md`: required sections, handoff packet, primary-goal
   lock, and the revalidation rule.
4. `STYLE-workflow-vocabulary.md`: the terms tranche, task, lock item, red-state
   repro, handoff packet, stop condition, and verification artifact.
5. `STYLE-upstream-contracts.md`: read upstream primary sources; distinguish
   verified fact from inference; make divergences explicit.
6. `STYLE-agent-handoffs.md`: sender and receiver obligations.
7. `STYLE-agent-language.md`: mandatory, because this file and every task
   assign responsibilities. Every sentence in code comments, reports, and docs
   that says a script, function, target, or job "owns", "enforces", or
   "decides" something must name the exact entity, the exact rule, the
   consumers, the duplicate paths that must not exist, and the verification
   artifact. Do not use unexpanded "owner", "wrapper", "layer", "boundary",
   "contract", "invariant", "source", "safe", "clean", "real", "correct",
   "appropriate", or "as needed".
8. `STYLE-writing.md`: prose rules, including the numeral rule (spell out zero
   to nine; digits for 10 and above). Its first heading reads
   `# STYLE-docs.language.md`; copy it verbatim, because correcting it is the
   project owner's decision.
9. `STYLE-docs.md`: sentence-case headings, no `---` separators in document
   bodies, parallel lists. This rule overrides the `---` task separator in the
   tasking template; this file uses headings only.
10. `STYLE-git.md`: commit message rules and the OneFlow model.
11. `STYLE-vocabulary.md`: ratified domain vocabulary.
12. `STYLE-cpp.md`: ratified C++ style authority.

`STYLE-julia.md`, `STYLE-julia--instructional-interactive-repl.md`, and
`STYLE-makie.md` do not apply, because Eidetic contains no Julia or Makie code.
The depot has no `CONTRIBUTING.md`, and the PRD does not require one.

Controlled vocabulary for this tranche:

- The only new domain identifier is the function `buildVersion` and its file
  `BuildVersion.h`. The target names `eidetic_core`, `eidetic_platform`,
  `eidetic_platform_win`, and `eidetic`, and the job names in K11, are fixed by
  the PRD, the tranche, and this file.
- "Screenshot" may not appear in `README.md` or any other file this tranche
  writes, because none of them is marketing copy, the website, or a package
  description.
- `Docs/manual-matrix.md` uses the canonical terms capture, overlay, frozen
  frame, capture mode, history, gallery, tile, viewer, edit mode, preview,
  re-copy, ingest, origin, pin, and prune, and none of the proscribed
  alternates in `STYLE-vocabulary.md`.
- A new domain term, settings key, or command-line flag needs the project
  owner's approval and an update to `STYLE-vocabulary.md`; this tranche needs
  none.

Read-only git and shell commands may be used freely. Commit, branch, merge,
push, tag, repository creation, and branch-protection changes are the project
owner's actions. No agent performs them in this tranche.

## Primary-goal lock

Each lock item is separate because each one could survive while the others are
fixed.

### LK-01 Governance documents at the root and byte-identical (L41)

- **The work is not complete if** any of the 12 governance documents is absent
  from the repository root, or any of the 10 copied documents in a fresh clone
  differs by one byte from its depot file.
- **Red-state repro:** list the repository root; `STYLE-architecture.md` is
  absent. A copy made by an editor or by git line-ending normalization
  produces LF line endings; its SHA-256 then differs from the depot value
  `73c8f24d…` for `STYLE-architecture.md`.
- **Closed by:** Task 1 (`.gitattributes`), Task 2 (copy), Task 12 (fresh-clone
  hash).
- **Verification artifact:** the SHA-256 table in Task 2, recomputed in Task 12
  over a fresh clone of `brendenalkire/eidetic`; every value must equal the
  depot value listed in Task 2.

### LK-02 The governance check can fail and runs on pull requests (L41)

- **The work is not complete if** `governance-check` passes when any one of the
  12 required documents is missing, is empty, or is a directory, or if the CI
  job does not run on pull requests.
- **Red-state repro:** delete `STYLE-architecture.md` from a tree and run the
  check; it passes.
- **Closed by:** Task 3 (script and self-test), Task 10 (job), Task 13 (red-state
  pull request).
- **Verification artifact:** `tests/checks/test_governance_check.py`, which
  removes each of the 12 names in turn and requires exit status 1 naming that
  file; the `governance-check` job failing on the Task 13 pull request.

### LK-03 Win32 headers and declarations stay inside the Win32 directories (L32)

- **The work is not complete if** `platform-leak-check` passes a C++ file
  outside the exempt directories that includes any Win32 header, in any case
  or spelling, or `qt_windows.h`, a Qt private header, or a Qt platform
  abstraction header, or that declares a Win32 function or links a Win32
  library with `#pragma comment`.
- **Red-state repro:** add `#include <windows.h>` to a file under `src/ui/`;
  the check passes. Variants that defeat a literal-text check:
  `#  include<Windows.h>`, `#include <dwmapi.h>`,
  `#include <QtCore/qt_windows.h>`, `#include "windows.h"`,
  `__has_include(<windows.h>)`, an `extern "C" __declspec(dllimport)`
  declaration, and `#pragma comment(lib, "user32.lib")`.
- **Closed by:** Task 4, Task 10, Task 13.
- **Verification artifact:** `tests/checks/test_platform_leak_check.py`, with
  one planted-violation fixture tree per variant, each required to fail with the
  file path and rule identifier; the `platform-leak-check` job failing on the
  Task 13 pull request.

### LK-04 The core library builds and passes its tests on macOS (L32)

- **The work is not complete if** `core-macos` can pass without compiling
  `eidetic_core` and running at least `tst_BuildVersion` on the macOS runner.
- **Red-state repro:** a job that configures, finds no tests, and exits zero.
  Without a no-tests rule, `ctest` exits zero after printing "No tests were
  found".
- **Closed by:** Task 7 (`macos-core` preset with `noTestsAction` set to
  `error`), Task 10 (job), Task 13.
- **Verification artifact:** the `core-macos` job log, showing
  `tst_BuildVersion` passed on `macos-15` arm64; the same job failing on the
  Task 13 pull request, where `eidetic_core` links `Qt6::Widgets`.

### LK-05 The core library's link set is asserted at configure time (L32)

- **The work is not complete if** CMake configures successfully when
  `eidetic_core` links `Qt6::Widgets`, a Win32 library such as `user32`, a
  library hidden in a generator expression, or a link option.
- **Red-state repro:** add `Qt6::Widgets` to `eidetic_core`'s
  `target_link_libraries`; the configure step succeeds.
- **Closed by:** Task 8.
- **Verification artifact:** CTest tests in `tests/checks/CMakeLists.txt` that
  configure the fixture projects in `tests/checks/fixtures/cmake-link/`. Each
  rejection test passes only when the configure output matches the exact
  rejection message. The `allowed` fixture test passes only when its configure
  step exits zero.

### LK-06 The ownership check rejects every TD15 responsibility leak (TD15, G8; L30 rule established)

- **The work is not complete if** `ownership-check` passes `QNetworkAccessManager`
  outside `src/app/UpdateChecker.h` and `src/app/UpdateChecker.cpp`, any
  clipboard access or clipboard write outside the `ClipboardPublisher` files,
  `QSettings` outside the `Settings` files, `QStandardPaths` outside the
  `DataLocation` files, or `RegisterHotKey` outside the `Win32HotkeyService`
  files, or if it rejects `QLabel::setText`.
- **Red-state repro:** a file `src/ui/Fetcher.cpp` that constructs
  `QNetworkAccessManager`, and a second `src/ui/UpdateChecker.cpp` with the
  same file name as the allowed file; a check that matches file-name stems
  passes the second.
- **Closed by:** Task 5, Task 10.
- **Verification artifact:** `tests/checks/test_ownership_check.py`, with one
  fixture tree per rule and the same-name decoy, each required to fail, and a
  passing fixture in which each allowed file uses its token and a `QLabel`
  calls `setText`.

### LK-07 Qt is linked dynamically and noticed under LGPLv3 (L33 established)

- **The work is not complete if** a project target links a static Qt, or
  `THIRD-PARTY-NOTICES.md` does not list Qt 6.12.1 under LGPLv3 with the
  source-availability statement.
- **Red-state repro:** an imported `Qt6::Core` of type `STATIC_LIBRARY`
  configures without error; or `THIRD-PARTY-NOTICES.md` names Qt without a
  license.
- **Closed by:** Task 8 (`eidetic_assert_qt_shared`), Task 9 (notices).
- **Verification artifact:** the CTest fixture test
  `qt_link_policy_rejects_static_qt`; `dumpbin /dependents` output for
  `eidetic.exe` and for the `Qt6Widgets.dll` it imports, which together show
  `Qt6Widgets.dll`, `Qt6Gui.dll`, and `Qt6Core.dll` as DLL imports, recorded in
  the completion report (amended by A03).

### LK-08 The CI jobs fail on violations and block merges (tranche-specific non-completion condition)

- **The work is not complete if** any CI job is marked `continue-on-error`, is
  skipped on pull requests, uses path filters or `-latest` labels, installs an
  unpinned tool, or can pass on empty input, or if the eight job runs are not
  required status checks on `main`.
- **Red-state repro:** a workflow with `on: push` only, or with
  `continue-on-error: true` on `platform-leak-check`; the Task 13 pull request
  then shows green checks or a mergeable state.
- **Closed by:** Task 10, Task 12, Task 13.
- **Verification artifact:** the Task 13 pull request. On it,
  `platform-leak-check`, `governance-check`, both `build-test-windows` runs, and
  `core-macos` fail, and GitHub reports the pull request as blocked by required
  checks.

### LK-09 The formatting and clang-tidy gates can fail (G3, G4)

- **The work is not complete if** `tools/checks/format_check.py` or
  `tools/checks/tidy_check.py` exits zero on a misformatted file, on a planted
  clang-tidy diagnostic, or when it finds no project C++ files, or if the
  clang-tidy driver skips translation units under `tests/`.
- **Red-state repro:** a driver that runs clang-format over a file list built
  from a pattern that matches nothing, and exits zero.
- **Closed by:** Task 6.
- **Verification artifact:** `tests/checks/test_format_check.py` and
  `tests/checks/test_tidy_check.py`.

### LK-10 The placeholder executable does nothing but start and exit (tranche legacy-artifact rule)

- **The work is not complete if** `src/main.cpp` registers a hotkey, creates a
  tray icon, parses command-line flags, reads settings, calls
  `QApplication::exec()`, or includes any header other than `<QApplication>`.
- **Red-state repro:** a `main` that calls `exec()` never exits under the
  offscreen platform.
- **Closed by:** Task 7.
- **Verification artifact:** the CTest test `eidetic_placeholder_exits_zero`
  (timeout 10 s, `QT_QPA_PLATFORM=offscreen`, arguments `--capture --hidden`),
  which fails if the process does not exit with status zero within the
  timeout; an inspection of `src/main.cpp`'s include list in the completion
  report.

### LK-11 No local path override (environment baseline)

- **The work is not complete if** any preset, CMake file, or workflow file
  contains an absolute path to a local Qt installation or to a developer
  directory.
- **Red-state repro:** `"CMAKE_PREFIX_PATH": "C:/Qt/6.12.1/msvc2022_64"` in
  `CMakePresets.json`; the local build works and the CI build cannot find Qt
  elsewhere.
- **Closed by:** Task 7, Task 10.
- **Verification artifact:** the inspection command in Task 11, step 6,
  returns no match; G1 and G6 green on CI, where Qt is at a different path.

### LK-12 Protected inputs are unchanged (tranche forbidden regressions)

- **The work is not complete if** `STYLE-vocabulary.md`,
  `Docs/eidetic-features.md`, or `STYLE-cpp.md` differs from its SHA-256 at
  the start of the tranche.
- **Red-state repro:** an agent "fixes" a heading in `STYLE-vocabulary.md` or
  reformats `STYLE-cpp.md`.
- **Closed by:** every task (forbidden); verified in Task 11 and Task 12.
- **Verification artifact:** SHA-256 values equal
  `6e90a0a480ef73408123b2208379f91ff5ef53ebc4ad0e22e35352fd26c33949`
  (`STYLE-vocabulary.md`),
  `42b2363e12af5b75687d7cad59443693f6aa4c5725bb4e2f702f7cc78152cc03`
  (`Docs/eidetic-features.md`), and
  `79dcf0e2c725b91c1ce12cfd0f7126f3e2142445dad09e17d9c02670c5425fed`
  (`STYLE-cpp.md`), in the working tree and in a fresh clone.

### LK-13 The README steps build and test from a fresh clone (tranche acceptance criterion 1)

- **The work is not complete if** a fresh clone, following `README.md` word
  for word in a new PowerShell session, does not build `eidetic_core`, the
  tests, and `eidetic` in Debug and Release and pass `ctest`.
- **Red-state repro:** the README omits the `CMAKE_PREFIX_PATH` step or the
  MSVC environment step; the build works only in the author's prepared shell.
- **Closed by:** Task 9, Task 11.
- **Verification artifact:** the Task 11 transcript of the README steps run in
  a fresh clone in a new shell, recorded in the completion report.

### LK-14 The manual matrix lists every PRD row (PRD tranche gates)

- **The work is not complete if** `Docs/manual-matrix.md` lacks any of the 29
  row IDs, lacks steps, an expected result, or a results table for any row, or
  lists the M-CB rows in an order other than R18's.
- **Red-state repro:** M-CB rows listed as one row "M-CB-1 to M-CB-n".
- **Closed by:** Task 9.
- **Verification artifact:** the Task 9 row checklist, recorded in the
  completion report.

### LK-15 No agent mutates git or GitHub state (tranche forbidden regression)

- **The work is not complete if** any commit, branch, push, tag, repository
  creation, or branch-protection change was made by an agent.
- **Red-state repro:** an agent runs `git commit` or `gh repo create`.
- **Closed by:** every task (forbidden); Task 12 and Task 13 are the project
  owner's actions.
- **Verification artifact:** the completion report's command log contains no
  mutating git or `gh` command; `git log --format='%an %ae'` shows only the
  project owner.

## Forbidden passing implementation table

| Lock item | Required behavior | Current code state | Resolved implementation instruction | Forbidden passing implementation | Failing verification artifact |
| --- | --- | --- | --- | --- | --- |
| LK-01 | The 12 governance documents are at the root; each of the 10 copies is byte-identical to its depot file in the working tree and in a fresh clone. | Only `STYLE-vocabulary.md` and `STYLE-cpp.md` are at the root; the depot files use CRLF without a byte order mark; `core.autocrlf` is `true`. | Task 1 writes `.gitattributes` with `/STYLE-*.md -text`; Task 2 copies with a byte copy (`Copy-Item`), never through an editor, and records the SHA-256 table. | Copies made by reading and rewriting text, which converts line endings or adds a byte order mark; or `.gitattributes` with `* text=auto eol=lf` only, so a fresh clone checks out LF. | Task 12: SHA-256 of each root copy in a fresh clone equals the depot value in Task 2. |
| LK-02 | `governance_check.py --root <dir>` exits 1 naming each missing, empty, or non-file required document, exits 2 when `<dir>` is not a directory, and runs in CI on every push and pull request. | No script exists. | Task 3: one tuple `REQUIRED_DOCUMENTS` in `tools/checks/governance_check.py` is the only list; Task 10: the job has no `if:`, no path filter, no `continue-on-error`. | A script that checks `os.path.exists` for a subset of names, or passes an empty file; or a job triggered only on `push`. | `test_governance_check.py` removes each of the 12 literal names in turn and requires failure; it also requires failure for an empty file and a directory; Task 13 pull request shows `governance-check` failing. |
| LK-03 | Outside the exempt directories, every angle-bracket include is a C++ standard header or a public Qt header, every quoted include resolves to a repository file or a generated file, and no Win32 declaration or `#pragma comment` exists. | No script exists. | Task 4: allowlist rules A to D in `tools/checks/platform_leak_check.py`, using comment and string stripping from `tools/checks/cpp_source.py`. | A grep for the literal `windows.h` in `src/ui/`; or a denylist of a few header names; or a scan that exits zero when it finds no files. | `test_platform_leak_check.py`: the 12 violation fixtures of Task 4 (`windows.h` under `src/ui/`, mixed case, `dwmapi.h`, `qt_windows.h`, `_win.h` Qt header, Qt private header, quoted Win32 header, Win32 implementation header included from `src/ui/`, `__has_include`, `__declspec(dllimport)`, `#pragma comment`, `tests/ui/`) each exit 1, and the empty tree exits 2; the passing fixture with a comment that names `windows.h` passes. |
| LK-04 | `core-macos` builds `eidetic_core` and its tests with AppleClang on `macos-15` and runs them with no-tests treated as an error. | No workflow or presets exist. | Task 7: `macos-core` configure, build, and test presets with `EIDETIC_CORE_ONLY=ON` and `"execution": {"noTestsAction": "error"}`; Task 10: job `core-macos`. | A job that only configures, or runs `ctest` without the no-tests rule, so a mistake that registers zero tests still passes. | `core-macos` log shows `tst_BuildVersion` passed; on the Task 13 pull request, `core-macos` fails at configure. |
| LK-05 | `eidetic_assert_core_link_set(eidetic_core)` fails configure with `eidetic_core links a forbidden library: <name>` or `eidetic_core sets link options` for any entry outside `Qt6::Core`, `Qt6::Gui`, `Qt6::Sql`, `eidetic_platform`, and rejects any generator expression other than `$<LINK_ONLY:...>`. | No CMake files exist. | Task 8: function in `cmake/EideticLinkPolicy.cmake`, called on the last line of the root `CMakeLists.txt`; reads `LINK_LIBRARIES`, `INTERFACE_LINK_LIBRARIES`, `LINK_OPTIONS`, `INTERFACE_LINK_OPTIONS`; recurses into `eidetic_platform`, whose link set must be within `Qt6::Core` and `Qt6::Gui`. | A check that reads only `LINK_LIBRARIES`; or that skips generator expressions; or self-tests registered with `WILL_FAIL`, which pass on any configure error including a typo in the fixture. | Fixture tests `core_link_policy_rejects_widgets`, `_rejects_win32_library`, `_rejects_generator_expression`, `_rejects_link_options`, `_rejects_platform_widgets` use `PASS_REGULAR_EXPRESSION` with the exact message; `core_link_policy_accepts_allowed_set` requires exit zero. |
| LK-06 | `ownership_check.py --root <dir>` exits 1 for each TD15 token found outside its exact allowed paths, ignores tokens in comments and string literals, and does not flag `QLabel::setText`. | No script exists. | Task 5: rule table `RULES` in `tools/checks/ownership_check.py` with exact allowed paths (K10) and the token patterns in Task 5. | Allowed files matched by stem (`UpdateChecker.*` anywhere); a clipboard rule matching every `setText(` call, which later tranches would suppress; a scan of `src/ui/` only. | `test_ownership_check.py`: one violation fixture per rule, plus `src/ui/UpdateChecker.cpp` decoy and `auto *clipboard = QGuiApplication::clipboard();` in `src/ui/`; the passing fixture includes `label->setText(...)`. |
| LK-07 | Every Qt imported target used by the project is `SHARED_LIBRARY`; `THIRD-PARTY-NOTICES.md` lists Qt 6.12.1 modules used, LGPLv3, dynamic linking, and where the Qt source is available. | Neither file nor policy exists. | Task 8: `eidetic_assert_qt_shared(<targets>)` in `cmake/EideticLinkPolicy.cmake`, called on the last line of the root `CMakeLists.txt` for `Qt6::Core`, `Qt6::Gui`, `Qt6::Sql`, `Qt6::Test`, and, when not core-only, `Qt6::Widgets`; Task 9: notices file. | A notices file that says only "Uses Qt"; or no Qt-type assertion, so a static Qt found through `CMAKE_PREFIX_PATH` builds silently. | `qt_link_policy_rejects_static_qt` fixture test; `dumpbin /dependents` output in Task 11. |
| LK-08 | Workflow triggers on `push` and `pull_request` for all branches plus `workflow_dispatch`; no `continue-on-error`, `if:`, or `paths` filter; explicit labels; pinned tools; eight required job runs. | No workflow exists; the GitHub repository does not exist. | Task 10 writes the workflow; Task 12 (project owner) enables branch protection; Task 13 (project owner) opens the red-state pull request. | A workflow that is correct in YAML but whose checks are not required, so a failing pull request can still be merged. | Task 13: the red-state pull request shows the five failing job runs and the "required checks" merge block. |
| LK-09 | `format_check.py` and `tidy_check.py` select files with `cpp_source.is_project_cpp_file`, exit 1 on any diagnostic, and exit 2 when no file is selected. | No drivers exist. | Task 6. | A driver that ignores the clang-tidy exit status and greps only for `warning:`, missing `error:` lines produced by `WarningsAsErrors`; a driver that selects only `src/`. | `test_format_check.py` and `test_tidy_check.py`: misformatted fixture fails, `modernize-use-nullptr` fixture fails, a `tests/` fixture file is selected, an empty selection exits 2. |
| LK-10 | `src/main.cpp` includes only `<QApplication>`, constructs one `QApplication`, and returns zero. | No file exists. | Task 7. | A `main` that also calls `QCoreApplication::setApplicationVersion(...)` with a `Settings` read, or constructs `QSystemTrayIcon`, or calls `exec()`. | CTest `eidetic_placeholder_exits_zero` with a 10 s timeout fails on `exec()`; Task 11 inspection of the include list fails on any other include. |
| LK-11 | Qt is found through the `CMAKE_PREFIX_PATH` environment variable only. | No files exist. | Task 7 (presets contain no path cache variables); Task 10 (workflow sets the variable from `${{ runner.temp }}`). | A preset or CMake file with `C:/Qt/...`, or `list(APPEND CMAKE_PREFIX_PATH "C:/Qt/...")` in `CMakeLists.txt`. | Task 11 inspection command returns no match; G1 and G6 green on CI. |
| LK-12 | `STYLE-vocabulary.md`, `Docs/eidetic-features.md`, and `STYLE-cpp.md` keep their start-of-tranche SHA-256. | Hashes recorded in LK-12. | Every task: these files are read-only. | A formatting pass, a line-ending normalization, or a heading fix applied to any of the three files. | Task 11 and Task 12 hash comparison. |
| LK-13 | A fresh clone following `README.md` builds Debug and Release and passes `ctest`. | No README exists. | Task 9 writes the steps; Task 11 runs them in a fresh clone and a new shell. | A README that omits the MSVC environment or `CMAKE_PREFIX_PATH` step, or that assumes the `.venv` already exists. | Task 11 transcript. |
| LK-14 | 29 rows with ID, lock item, executing tranche, preconditions, steps, expected result, and a results table; M-CB rows in R18 order. | No file exists. | Task 9, with the row table in Task 9. | One row "M-CB-1 to M-CB-n"; rows without steps; reference hardware invented by the agent. | Task 9 checklist of the 29 IDs and fields. |
| LK-15 | No agent mutates git or GitHub state. | Branch `main` has no commits. | Tasks 1 to 11 and Task 14 use read-only git and `gh` commands only; Tasks 12 and 13 are the project owner's. | An agent "helpfully" commits the green tree, or creates the repository with `gh repo create`. | Completion report command log; `git log --format='%an %ae'`. |

## Handoff packet

- **Active authorities:** the 12 governance documents listed under
  "Governance", read line by line (`STYLE-agent-language.md` mandatory); the
  parent PRD `01_prd.md` (Approved); the tranche plan `02_tranches.md`
  (Approved), section "Tranche 1"; this tasking file once `Approved`.
- **Parent documents:** `Docs/eidetic-features.md`; `01_prd.md`;
  `02_tranches.md`.
- **Settled decisions and non-negotiables:** S01 to S05; D01, D17, D35, D36;
  TD01, TD02 (closed by S02), TD15; K01 to K14; the PRD non-negotiable
  protections.
- **Authorization boundary:** greenfield; no external contract exists. Internal
  design is free within this file's decisions. Forbidden: changing a settled
  decision; editing any governance document, `STYLE-vocabulary.md`, or
  `Docs/eidetic-features.md`; Win32 headers outside the exempt directories;
  any link of `eidetic_core` outside its allowed set; static Qt; GPL-only Qt
  modules; any agent git or GitHub mutation.
- **Current-state diagnosis:** see "Before the tranche". No responsible entity
  exists yet; this tranche creates the entities that later tranches rely on.
- **Primary-goal lock:** LK-01 to LK-15.
- **Direct red-state repros:** `STYLE-architecture.md` absent at the root
  (LK-01); `#include <windows.h>` under `src/ui/` passes (LK-03);
  `Qt6::Widgets` linked into `eidetic_core` configures (LK-05);
  `QNetworkAccessManager` in `src/ui/Fetcher.cpp` passes (LK-06).
- **Responsible entities, rules, consumers, and forbidden duplicates:**
  - `tools/checks/platform_leak_check.py` is the single authoritative
    implementation of the `STYLE-cpp.md` platform-confinement rules. Consumer:
    the `platform-leak-check` job. No other script or workflow step tests for
    Win32 headers. Artifact: `test_platform_leak_check.py`.
  - `tools/checks/governance_check.py`, tuple `REQUIRED_DOCUMENTS`, is the
    single authoritative list of required root documents. Consumer: the
    `governance-check` job. No workflow step lists document names. Artifact:
    `test_governance_check.py`.
  - `tools/checks/ownership_check.py`, table `RULES`, is the single
    authoritative implementation of the TD15 rules. Consumer: the
    `ownership-check` job. Artifact: `test_ownership_check.py`.
  - `tools/checks/cpp_source.py` is the single authoritative definition of
    which files are project C++ files (`is_project_cpp_file`,
    `iter_project_cpp_files`) and of comment and string-literal stripping
    (`strip_comments_and_strings`). Consumers: `platform_leak_check.py`,
    `ownership_check.py`, `format_check.py`, `tidy_check.py`. No consumer keeps
    its own extension list, fixture exclusion, or comment stripping. Artifact:
    `test_cpp_source.py`, plus each consumer's self-test.
  - `eidetic_assert_core_link_set` and `eidetic_assert_qt_shared` in
    `cmake/EideticLinkPolicy.cmake` are the single authoritative
    implementations of the core link set and the dynamic-Qt rule. Consumer: the
    root `CMakeLists.txt`. Artifact: the `cmake-link` fixture tests.
  - `eidetic_apply_project_options` in `cmake/EideticCompileOptions.cmake` is
    the single authoritative place for the `STYLE-cpp.md` standard, warning,
    warning-as-error, and Qt definition settings. Every compiled project target
    calls it, and no other CMake file sets those options. Artifact: Task 7
    inspection and a green G1 with `/W4 /WX` in the build log.
  - `eidetic_add_qt_test` in `cmake/EideticTesting.cmake` is the single
    authoritative way to build and register a Qt Test executable. Artifact:
    `ctest -N` lists every test, and the Windows tests find the Qt DLLs without
    a `PATH` edit in the shell.
- **Exact files or surfaces in scope:** `.gitattributes`, `.gitignore`,
  `tools/requirements.txt`, `tools/Enter-MsvcEnvironment.ps1`,
  `tools/checks/cpp_source.py`, `tools/checks/governance_check.py`,
  `tools/checks/platform_leak_check.py`, `tools/checks/ownership_check.py`,
  `tools/checks/format_check.py`, `tools/checks/tidy_check.py`,
  `tests/checks/` (Python self-tests, `CMakeLists.txt`, `fixtures/`),
  the 10 root governance copies, `.clang-format`, `.clang-tidy`,
  `CMakeLists.txt`, `CMakePresets.json`, `cmake/EideticCompileOptions.cmake`,
  `cmake/EideticTesting.cmake`, `cmake/EideticLinkPolicy.cmake`,
  `src/CMakeLists.txt`, `src/core/CMakeLists.txt`, `src/core/BuildVersion.h`,
  `src/core/BuildVersion.cpp`, `src/platform/CMakeLists.txt`,
  `src/platform/win/CMakeLists.txt`, `src/main.cpp`, `tests/CMakeLists.txt`,
  `tests/core/CMakeLists.txt`, `tests/core/tst_BuildVersion.cpp`,
  `.github/workflows/ci.yml`, `README.md`, `LICENSE`,
  `THIRD-PARTY-NOTICES.md`, `Docs/manual-matrix.md`.
- **Exact files or surfaces out of scope:** every domain module (Tranche 2 and
  later); `src/app/`, `src/ui/`, `src/platform/fake/`, and any header under
  `src/platform/`; `packaging/`; `site/`; `Docs/eidetic-features.md`;
  `STYLE-vocabulary.md`; `STYLE-cpp.md`; the depot files; `.workflow-docs/`
  (except this tasking file's later revisions and the completion report);
  `CONTRIBUTING.md`; the parent PRD and tranche plan.
- **Required upstream primary sources:** listed under "Required revalidation
  before implementation".
- **Green-state gates:** checkpoints CP-A to CP-D under "Tranche execution
  rule"; at tranche end, G1 to G8 green on `main` on GitHub.
- **Stop conditions:** the common stop conditions of the tranche plan; plus any
  of these:
  - a depot governance file's SHA-256 differs from the value in Task 2 before
    copying, or a root copy's SHA-256 differs after copying
  - `aqt list-qt windows desktop --arch 6.12.1` does not list
    `win64_msvc2022_64`, or `aqt install-qt` cannot install Qt 6.12.1 on
    `windows-2022` or `macos-15`
  - `windows-2022` or `macos-15` is deprecated or announced for removal in the
    `actions/runner-images` README at implementation time
  - clang-tidy 23.1.6 cannot parse the MSVC `compile_commands.json`, or Qt Test
    macros make G4 impossible to keep at zero diagnostics without changing the
    `STYLE-cpp.md` check list (a change needs the project owner's approval)
  - a check script would need a second implementation of a rule that another
    script holds
  - the project owner has not created `brendenalkire/eidetic` when Task 12 is
    reached

## Required revalidation before implementation

- Read the tranche plan section "Tranche 1", the "Common execution controls",
  TD01, TD02, and TD15, and the parent PRD sections "Primary-goal lock" (L30,
  L32, L33, L41 and every lock item that names a manual matrix row),
  "Implementation decisions" (D01, D17, D35, D36, R18), "Target architecture",
  "Tranche gates", and "Handoff packet", in full.
- Re-run these checks and stop if a result differs from this file:
  - `git -C d:\Research\Eidetic log` reports no commits, and the working tree
    holds only `Docs/`, `.workflow-docs/`, `STYLE-vocabulary.md`, and
    `STYLE-cpp.md`
  - `gh repo view brendenalkire/eidetic` (read-only) reports whether the
    repository exists; record the answer
  - SHA-256 of `STYLE-vocabulary.md`, `Docs/eidetic-features.md`, and
    `STYLE-cpp.md` equal the LK-12 values
  - SHA-256 of the 10 depot files equal the Task 2 values
- Read these upstream primary sources where they constrain a task, and record
  the conclusions in the completion report:
  - Qt "Supported platforms" for Qt 6.12
    (`https://doc.qt.io/qt-6/supported-platforms.html`): MSVC 2022 on Windows
    10 and 11 x86_64; macOS 14.4 or later with Xcode 16 or later (verified on
    2026-12-13).
  - Qt LGPL obligations (`https://www.qt.io/licensing/open-source-lgpl-obligations`)
    and "Licenses used in Qt" (`https://doc.qt.io/qt-6/licenses-used-in-qt.html`):
    the content of `THIRD-PARTY-NOTICES.md` (Task 9).
  - Qt release and support lifecycle (`https://doc.qt.io/qt-6/qt-releases.html`,
    FU16): Qt 6.12 is the current LTS release.
  - aqtinstall documentation (`https://aqtinstall.readthedocs.io/`), the
    `install-qt` and `list-qt` commands: Task 1 and Task 10.
  - Qt CMake manual (FU13): `qt_standard_project_setup` (including `REQUIRES`)
    and `qt_add_executable`: Task 7.
  - CMake documentation for `CMakePresets.json` schema version 6,
    `COMPILE_WARNING_AS_ERROR`, the test properties `ENVIRONMENT_MODIFICATION`,
    `PASS_REGULAR_EXPRESSION`, and `TIMEOUT`, and the target properties
    `LINK_LIBRARIES`, `INTERFACE_LINK_LIBRARIES`, `LINK_OPTIONS`,
    `INTERFACE_LINK_OPTIONS`, and `TYPE`: Tasks 7 and 8.
  - clang-format style options and clang-tidy documentation for the pinned
    versions (FU14): Task 6.
  - The Qt file `_clang-format` in `qt/qt5` at tag `v6.12.1`
    (`https://raw.githubusercontent.com/qt/qt5/v6.12.1/_clang-format`): Task 6.
  - GitHub Actions hosted-runner reference and the `actions/runner-images`
    README (FU12): Task 10.
  - The release pages of `actions/checkout` and `actions/setup-python`: confirm
    that the K03 SHAs are the commits of tags `v7.0.1` and `v7.1.0`.
  - The MIT license text (`https://opensource.org/license/mit`): Task 9.
- Re-check the authorization boundary before any deep change. If the tranche
  diagnosis no longer matches the repository, stop and raise it with the
  project owner before changing files.

## Tranche execution rule

The tranche starts with no build, so G1 to G8 cannot be green before its end.
It reaches green in four explicit checkpoints. Each task ends with its own
checkpoint scope green:

- **CP-A (Tasks 1 to 6):** every Python self-test under `tests/checks/` passes
  with `python -m unittest discover -s tests/checks -p "test_*.py"`. No CMake
  build exists yet; the repository-tree runs of the check scripts exit 2 (no
  project C++ files) until Task 7, and that result is expected at CP-A.
- **CP-B (Tasks 7 and 8):** locally on Windows, the G1, G2, G3, G4, G5, G7,
  and G8 commands in Task 11 pass for Debug and Release.
- **CP-C (Tasks 9 to 11):** the documents exist, the workflow exists, and every
  local gate passes from a fresh clone following `README.md`. G6 is not
  verifiable locally, because no macOS machine is available; this limitation is
  recorded.
- **CP-D (Tasks 12 to 14):** on GitHub, G1 to G8 are green on `main` and
  required; the red-state pull request fails as specified and is closed.

This tranche removes no legacy code, because none exists. It establishes these
end states:

- The depot copies stop being the cited authority. From Task 2 onward, every
  document this tranche writes cites the root copies.
- `src/main.cpp` exists only as the placeholder defined in LK-10, until
  Tranche 7 replaces it with the composition root in `src/app/`.
- Every rule enforced by a check exists in exactly one script or CMake
  function, as listed in the handoff packet.

Docs adapt to the API, not the reverse: `README.md` describes only what the
build does. No API change is made to satisfy a document.

## Non-negotiable execution rules

- Do not edit the content of any governance document, `STYLE-vocabulary.md`,
  `STYLE-cpp.md`, or `Docs/eidetic-features.md`. Copy governance files with a
  byte copy only.
- Do not add `continue-on-error`, `if:` conditions that skip jobs, `paths` or
  `paths-ignore` filters, `-latest` runner labels, or unpinned installs to the
  workflow.
- Do not put a list of required documents, Win32 header names, TD15 tokens, or
  project C++ file extensions in the workflow or in any second script.
- Do not register a CMake self-test with `WILL_FAIL`; use
  `PASS_REGULAR_EXPRESSION` with the exact rejection message.
- Do not link Qt statically, use a GPL-only Qt module, or add any dependency
  that does not carry a permissive license.
- Do not link `Qt6::Widgets` or any Win32 library into `eidetic_core`.
- Do not add a local Qt path to any preset, CMake file, or workflow file.
- Do not add a C++ file under `src/platform/`, `src/app/`, or `src/ui/`.
- Do not add a `NOLINT` suppression, a clang-format `off` comment, or an
  exclusion to make a gate pass, except the fixture exclusion defined in
  `cpp_source.py`.
- Do not copy or adapt code from Flameshot, ShareX, Greenshot, or any GPL
  project.
- Do not commit, branch, push, tag, create the GitHub repository, or change
  branch protection.

## Concrete anti-patterns or removal targets

- A check script that passes on empty input: every script exits 2 when it finds
  no files to check.
- A check script without a planted-violation self-test.
- Self-tests that build their expected lists from the script under test, so
  that a shortened script list shortens the test too. Self-tests use literal
  lists.
- Duplicate rule implementations: a second Win32-header list in the workflow,
  a second required-document list in `README.md` used as data, or an extension
  list inside `format_check.py`.
- Fixture code compiled into a project target: no CMake target in the main
  project compiles a file under `tests/checks/fixtures/`. The `cmake-link`
  fixture projects are separate CMake projects configured only by CTest.
- A partial gate set: a workflow that implements G1 to G5 and G7 but leaves G6
  or G8 for later.
- `eidetic_platform_win` defined as a `STATIC` library with a stub C++ file
  that introduces an undeclared identifier.
- Repeated scaffolding in `src/main.cpp` that a later tranche must remove
  (settings reads, tray creation, flag parsing).

## Failure-oriented verification

These checks must fail the known bad shapes, not only confirm the happy path:

- `python -m unittest discover -s tests/checks -p "test_*.py"`: every
  violation fixture fails its script with the expected rule identifier, and the
  passing fixtures pass.
- `ctest --preset windows-msvc-x64-debug -R "link_policy"`: the five
  `core_link_policy_rejects_*` tests and `qt_link_policy_rejects_static_qt`
  pass only when the exact rejection message appears;
  `core_link_policy_accepts_allowed_set` passes only on exit zero.
- `ctest --preset windows-msvc-x64-debug -R eidetic_placeholder_exits_zero`:
  fails on `exec()` by timeout.
- The Task 13 red-state pull request: `platform-leak-check`,
  `governance-check`, `build-test-windows (debug)`, `build-test-windows
  (release)`, and `core-macos` fail; the merge is blocked.
- The Task 12 fresh-clone hash table: every governance copy matches the depot.

Positive checks that prove the result is usable:

- A fresh clone builds and tests by following `README.md` (Task 11).
- `build\windows-msvc-x64-release\eidetic.exe` starts and exits with status
  zero, and `dumpbin /dependents` on it and on `Qt6Widgets.dll` shows the Qt
  modules as DLL imports (A03).
- The CI run on `main` shows eight green job runs, each a required check.

## Tasks

### 1. Add repository attribute, ignore, and tool-pin files, and prepare the local toolchain

**Type**: CONFIG
**Output**: `.gitattributes`, `.gitignore`, and `tools/requirements.txt` exist; `.venv/` and Qt 6.12.1 are installed locally outside version control
**Depends on**: none
**Positive contract**: `git check-attr text -- STYLE-architecture.md Docs/eidetic-features.md src/main.cpp` reports `unset`, `unset`, and `auto`; `git check-attr eol -- src/main.cpp` reports `lf`; `.venv\Scripts\python -m pip install -r tools/requirements.txt` installs exactly the five K01 versions; `aqt` installs Qt 6.12.1 `win64_msvc2022_64` into `C:\Qt`.
**Negative contract**: no `.gitattributes` rule normalizes the root `STYLE-*.md` files or `Docs/eidetic-features.md`; no tool is installed without a version pin; no file is written under `%LOCALAPPDATA%\Eidetic`; `.gitignore` does not ignore any tracked input (`Docs/`, `STYLE-*.md`, `.workflow-docs/`).
**Files**: `.gitattributes`, `.gitignore`, `tools/requirements.txt`; outside version control: `.venv/`, `C:\Qt\`.
**Out of scope**: every other repository file; the global git configuration; any change to Visual Studio.
**Verification**: the `git check-attr` commands above; `pip freeze` inside `.venv` lists `aqtinstall==3.3.0`, `clang-format==23.1.5`, `clang-tidy==23.1.6`, `cmake==4.5.1`, `ninja==1.13.2` among its lines; `aqt list-qt windows desktop --arch 6.12.1` lists `win64_msvc2022_64`; `C:\Qt\6.12.1\msvc2022_64\bin\Qt6Core.dll` exists.

Write `.gitattributes` with exactly the six K08 rules in K08 order. Write
`.gitignore` with these entries and nothing else: `/build/`, `/.venv/`,
`/.vs/`, `/CMakeUserPresets.json`, `*.user`, `__pycache__/`, and `*.pyc`. Write
`tools/requirements.txt` with the five K01 pins, one per line, sorted by
package name. Before installing anything, ask the project owner to approve two
local installations: a Python virtual environment at `.venv/` with
`python -m venv .venv`, installed from `tools/requirements.txt`, and Qt 6.12.1
with `.venv\Scripts\aqt install-qt windows desktop 6.12.1 win64_msvc2022_64
--outputdir C:\Qt`. If the project owner declines, stop; CP-B needs both. Run
the verification commands and record their output.

### 2. Copy the 10 depot governance documents to the repository root

**Type**: MIGRATE
**Output**: the 10 governance documents at the repository root, each byte-identical to its depot file
**Depends on**: 1
**Positive contract**: for each file below, the SHA-256 of the root copy equals the depot value in this table, which was computed on 2026-12-13:

| File | SHA-256 |
| --- | --- |
| `STYLE-architecture.md` | `73c8f24df04b421033ec8ea5da0c880eefe391a0ffcf966be0f3d6dd11908042` |
| `STYLE-verification.md` | `eb38f0c3dda5f041b929f7b4d359765e60e72d2e5b1f95f0547524b70d219354` |
| `STYLE-workflow-docs.md` | `627cde58cfc981c7a249298423475b014a8b24c61559ca32b52e6f83c39ee307` |
| `STYLE-workflow-vocabulary.md` | `e271d37cd6032a8c5b921bfa08140884d3ec221c49b7f9621cd8d24ef5169a61` |
| `STYLE-upstream-contracts.md` | `7b1b29915a326abf9ea61e016ec75832f155a5409d7cd1c446162f581e378393` |
| `STYLE-agent-handoffs.md` | `3e33b580ab608eb1e8a65016451424c615b952bcc576ae904f757b23598028b9` |
| `STYLE-agent-language.md` | `9906fa05da7728855f783b0d1e57936666304ed07ec7e3f7bd80e7a5618f68e7` |
| `STYLE-writing.md` | `63afce1cce6c4fa48e849b3e02510c6e96073c3711f3b265abaa520f7e19b90a` |
| `STYLE-docs.md` | `fc4efee3ce7bc7258822628969ad7446e13746092c3e4ffd15bc3c0789697424` |
| `STYLE-git.md` | `abded604a70f554698ecd8f31678db21ea15d60880eafd2df2e2ddc21c996f05` |

**Negative contract**: no copy passes through an editor, a text-mode read and write, or a formatter; the depot files are not changed; `STYLE-julia.md`, `STYLE-julia--instructional-interactive-repl.md`, and `STYLE-makie.md` are not copied; the heading `# STYLE-docs.language.md` in `STYLE-writing.md` is not corrected.
**Files**: the 10 files in the table, at the repository root.
**Out of scope**: `STYLE-vocabulary.md`, `STYLE-cpp.md`, the depot, the PRD, and the tranche plan.
**Verification**: `Get-FileHash -Algorithm SHA256` over each depot file before the copy and each root copy after it; both columns equal the table. Record the full table in the completion report.

Hash each depot file first. If any hash differs from the table, stop: the depot
changed after tasking. Copy each file with
`Copy-Item -LiteralPath <depot path> -Destination d:\Research\Eidetic\`. Hash
each root copy and compare. From this task onward, read the governance
documents from the repository root.

### 3. Write the governance check and its self-test

**Type**: WRITE
**Output**: `tools/checks/governance_check.py` and `tests/checks/test_governance_check.py`
**Depends on**: 2
**Positive contract**: `python tools/checks/governance_check.py --root <dir>` exits 0 when every name in `REQUIRED_DOCUMENTS` is a non-empty regular file in `<dir>`; exits 1 and prints `governance-check: missing <name>`, `governance-check: empty <name>`, or `governance-check: not a file <name>` for each failing name; exits 2 when `<dir>` is not a directory. `REQUIRED_DOCUMENTS` holds the 12 names in the order of the "Governance" list. Run against the repository root, the check exits 0.
**Negative contract**: no other file lists the required documents as data; the self-test does not import `REQUIRED_DOCUMENTS` to build its expectations; the check does not read file contents beyond their size.
**Files**: `tools/checks/governance_check.py`, `tests/checks/test_governance_check.py`.
**Out of scope**: hash verification of root documents (Task 12 records hashes; the check tests presence only); the workflow (Task 10).
**Verification**: `python -m unittest discover -s tests/checks -p test_governance_check.py` passes; `python tools/checks/governance_check.py --root .` exits 0.

Write the script with one function `check(root: pathlib.Path) -> list[str]`,
which returns the violation lines, and a `main()` that parses `--root`, prints
each violation, and returns the exit status. Write the self-test with a literal
tuple of the 12 names, independent of the script. In a
`tempfile.TemporaryDirectory`, the self-test builds a complete tree in which
each name holds the single line `placeholder`, and requires exit 0. For each
of the 12 names in turn, it builds the complete tree, deletes that name, runs
the script as a subprocess, and requires exit 1 and the `missing <name>` line.
It also requires exit 1 for a zero-byte `STYLE-git.md`, exit 1 for a directory
named `STYLE-docs.md`, and exit 2 for a `--root` that does not exist. The
per-name loop is the proof that all 12 names are required. A script whose list
lacks a name fails that name's case.

### 4. Write the shared C++ file module and the platform-leak check with fixtures

**Type**: WRITE
**Output**: `tools/checks/cpp_source.py`, `tools/checks/platform_leak_check.py`, `tests/checks/test_cpp_source.py`, `tests/checks/test_platform_leak_check.py`, and `tests/checks/fixtures/platform-leak/`
**Depends on**: 3
**Positive contract**: the script implements rules A to D below over the files that `cpp_source.iter_project_cpp_files(root, ("src", "tests"))` yields, minus the exempt directories; it prints `<path>:<line>: <rule>: <detail>` for each violation; it exits 0, 1 (violations), or 2 (no files, or no `src/` directory).
**Negative contract**: no denylist of Win32 header names is the decisive rule; no comment or string literal produces a violation; no exemption exists beyond the four K09 directories; no extension list, fixture exclusion, or comment stripping exists outside `cpp_source.py`.
**Files**: the four Python files above; fixture trees under `tests/checks/fixtures/platform-leak/`.
**Out of scope**: the TD15 rules (Task 5); clang-format and clang-tidy (Task 6); any file under `src/`.
**Verification**: `python -m unittest discover -s tests/checks -p "test_*.py"` passes; each violation fixture yields exit 1 and its rule identifier; the passing fixture yields exit 0.

`cpp_source.py` defines three functions. `is_project_cpp_file(relative_path)`
returns true for files with the extensions `.h`, `.hh`, `.hpp`, `.hxx`, `.c`,
`.cc`, `.cpp`, `.cxx`, `.ipp`, `.inl`, and `.ixx` (case-insensitive) whose
repository-relative path does not start with `tests/checks/fixtures/`.
`iter_project_cpp_files(root, top_directories)` yields those files in sorted
order. `strip_comments_and_strings(text)` replaces the contents of `//` and
`/* */` comments, string literals, raw string literals, and character literals
with spaces, and keeps line numbers and the delimiters of `#include` targets.
`test_cpp_source.py` covers each extension, the fixture exclusion, a raw string
that contains `*/`, and line-number preservation.

`platform_leak_check.py` implements four rules on the stripped text. Its
directive matcher accepts any whitespace between `#` and the directive, and no
whitespace before `<` or `"`.

- **Rule A `angle-include`:** each target of `#include <X>`,
  `#include_next <X>`, `#import <X>`, and `__has_include(<X>)` must be a C++20
  standard library header or C compatibility header from a literal list in the
  script, or a public Qt header. A public Qt header matches `Q[A-Za-z0-9]*`,
  `Qt[A-Za-z0-9]+`, `Qt[A-Za-z0-9]+/Q[A-Za-z0-9]*`,
  `Qt[A-Za-z0-9]+/q[a-z0-9_]*\.h`, or `q[a-z0-9_]*\.h`. Its file name must not
  be `qt_windows.h` (case-insensitive) and must not end in `_win.h`, and its
  path must not contain a `private/` or `qpa/` segment.
- **Rule B `quoted-include`:** each target of `#include "X"` must resolve to an
  existing file relative to the including file's directory, `src/`, or
  `tests/`, or must match a generated name (`[A-Za-z0-9_]+\.moc`,
  `moc_[A-Za-z0-9_]+\.cpp`, or `ui_[A-Za-z0-9_]+\.h`). A target that resolves
  into `src/platform/win/` is allowed only from `src/main.cpp` and files under
  `src/app/`, because the composition root wires the concrete Win32
  implementations.
- **Rule C `win32-declaration`:** the tokens `__declspec(dllimport)`, `WINAPI`,
  and `__stdcall` must not appear.
- **Rule D `link-pragma`:** `#pragma comment` must not appear.

The exempt directories are `src/platform/win/`, `tests/platform/win/`, and
`tests/helpers/win/`; `cpp_source.py` excludes `tests/checks/fixtures/`.

Create one fixture tree per case under `tests/checks/fixtures/platform-leak/`.
Each tree has a `src/` directory and the files named here.

- `passing`: `src/core/Sample.h`; `src/core/Sample.cpp`, which includes
  `"core/Sample.h"`, `<QString>`, `<QtCore/qglobal.h>`, `<vector>`, and
  `"Sample.moc"`, holds a comment `// windows.h is not included here`, and
  holds a string literal `"windows.h"`; `src/platform/win/Native.h` and
  `src/platform/win/Native.cpp`, which include `<windows.h>` and use `WINAPI`;
  `src/app/Wiring.cpp`, which includes `"platform/win/Native.h"`;
  `tests/platform/win/tst_Native.cpp`, which includes `<windows.h>`.
- `ui-windows-h`: `src/ui/Bad.cpp` with `#include <windows.h>` (rule A).
- `mixed-case`: `#  include<Windows.h>` (rule A).
- `sdk-header`: `#include <dwmapi.h>` (rule A).
- `qt-windows`: `#include <QtCore/qt_windows.h>` (rule A).
- `qt-win-header`: `#include <qwindowdefs_win.h>` (rule A).
- `qt-private`: `#include <QtGui/private/qhighdpiscaling_p.h>` (rule A).
- `quoted-win32`: `#include "windows.h"` with no such file in the tree
  (rule B).
- `win-impl-from-ui`: `src/ui/Bad.cpp` includes `"platform/win/Native.h"`
  (rule B).
- `has-include`: `#if __has_include(<windows.h>)` (rule A).
- `dllimport`: `extern "C" __declspec(dllimport) int __stdcall SetWindowPos();`
  (rule C).
- `link-pragma`: `#pragma comment(lib, "user32.lib")` (rule D).
- `tests-directory`: `tests/ui/tst_Bad.cpp` with `#include <windows.h>`
  (rule A).
- `empty`: an empty `src/` directory (exit 2).

The self-test runs the script as a subprocess for each tree. It requires the
exact exit status, and for each violation tree it requires the expected file
path and rule identifier in the output.

### 5. Write the ownership check with fixtures

**Type**: WRITE
**Output**: `tools/checks/ownership_check.py`, `tests/checks/test_ownership_check.py`, and `tests/checks/fixtures/ownership/`
**Depends on**: 4
**Positive contract**: the table `RULES` holds exactly the rules below; the script scans `src/` through `cpp_source.iter_project_cpp_files(root, ("src",))` after `strip_comments_and_strings`; it prints `<path>:<line>: <rule>: <token> is allowed only in <paths>`; it exits 0, 1, or 2 under the same conditions as Task 4.
**Negative contract**: allowed files are exact repository-relative paths, never stems or globs; no rule matches `setText(`, `setImage(`, or `setPixmap(` calls that are not chained on `clipboard()`; `tests/` is not scanned (K10).
**Files**: `tools/checks/ownership_check.py`, `tests/checks/test_ownership_check.py`, fixture trees under `tests/checks/fixtures/ownership/`.
**Out of scope**: the history-write rule (Tranche 3 adds it); any file under `src/`.
**Verification**: `python -m unittest discover -s tests/checks -p test_ownership_check.py` passes.

`RULES` holds these rules:

| Rule identifier | Pattern on stripped text | Allowed paths |
| --- | --- | --- |
| `network` | `\bQNetworkAccessManager\b` | `src/app/UpdateChecker.h`, `src/app/UpdateChecker.cpp` |
| `clipboard-type` | `\bQClipboard\b` | `src/core/ClipboardPublisher.h`, `src/core/ClipboardPublisher.cpp` |
| `clipboard-access` | `\bclipboard\s*\(\s*\)` | `src/core/ClipboardPublisher.h`, `src/core/ClipboardPublisher.cpp` |
| `clipboard-write` | `\bclipboard\s*\(\s*\)\s*->\s*(setMimeData\|setImage\|setPixmap\|setText\|clear)\s*\(` | `src/core/ClipboardPublisher.h`, `src/core/ClipboardPublisher.cpp` |
| `settings` | `\bQSettings\b` | `src/core/Settings.h`, `src/core/Settings.cpp` |
| `standard-paths` | `\bQStandardPaths\b` | `src/core/DataLocation.h`, `src/core/DataLocation.cpp` |
| `hotkey` | `\bRegisterHotKey\b` | `src/platform/win/Win32HotkeyService.h`, `src/platform/win/Win32HotkeyService.cpp` |

The `clipboard-access` rule blocks a write through a local variable
(`auto *clipboard = QGuiApplication::clipboard(); clipboard->setImage(...)`).
It is the reason the `clipboard-write` rule need not match bare `setText(`.
Tranche 16 extends `clipboard-access` with the `ClipboardIngestor` files, if
ingest needs clipboard reads, and records the reason.

Create these fixture trees:

- `passing`: each allowed path, using its rule's token, and
  `src/ui/Label.cpp` calling `label->setText(u"x"_s)` and holding the comment
  `// QNetworkAccessManager belongs to UpdateChecker`.
- `network-in-ui`: `src/ui/Fetcher.cpp` constructing `QNetworkAccessManager`.
- `same-name-decoy`: `src/ui/UpdateChecker.cpp` constructing
  `QNetworkAccessManager`.
- `clipboard-write-chain`: `src/ui/Copy.cpp` with
  `QGuiApplication::clipboard()->setImage(image);`.
- `clipboard-variable`: `src/ui/Copy.cpp` with
  `auto *clipboard = QGuiApplication::clipboard();`.
- `clipboard-type`: `src/core/Other.cpp` with `QClipboard *target = nullptr;`.
- `settings-in-ui`: `src/ui/Dialog.cpp` with `QSettings settings;`.
- `standard-paths-elsewhere`: `src/core/Paths.cpp` with
  `QStandardPaths::writableLocation(...)`.
- `hotkey-elsewhere`: `src/platform/win/Other.cpp` with `RegisterHotKey(...)`.
- `empty`: an empty `src/` directory.

The self-test requires exit 0 for `passing`, exit 2 for `empty`, and, for each
violation tree, exit 1 with the file path and rule identifier in the output.

### 6. Add the formatting and clang-tidy configurations and their gate drivers

**Type**: CONFIG
**Output**: `.clang-format`, `.clang-tidy`, `tools/checks/format_check.py`, `tools/checks/tidy_check.py`, `tests/checks/test_format_check.py`, `tests/checks/test_tidy_check.py`, and `tests/checks/fixtures/format/` and `tests/checks/fixtures/tidy/`
**Depends on**: 5
**Positive contract**: `.clang-format` is the Qt `_clang-format` at `qt/qt5` tag `v6.12.1`, byte for byte, with only the line `Standard: c++17` changed to `Standard: c++20`; `.clang-tidy` equals the YAML block under "Static analysis" in `STYLE-cpp.md`, without the Markdown indentation. `format_check.py --root <dir> --clang-format <exe>` runs `<exe> --style=file --dry-run --Werror` over every file that `iter_project_cpp_files(root, ("src", "tests"))` yields. `tidy_check.py --root <dir> -p <build dir> --clang-tidy <exe>` runs `<exe> -p <build dir> --quiet` once for each `compile_commands.json` entry whose file is inside `<dir>` and for which `is_project_cpp_file` returns true. The `--clang-format` and `--clang-tidy` options are optional; their default is the executable that `shutil.which` finds on `PATH`, and the driver exits 2 when none is found. Each driver exits 1 if any invocation exits non-zero, and exits 2 when it selects no file.
**Negative contract**: no driver decides success by searching output for the text `warning:`; no driver has its own extension list or fixture exclusion; no option is added to or removed from either configuration; the BSD-3-Clause header of the Qt file is kept.
**Files**: the files listed in Output.
**Out of scope**: any C++ file under `src/` or `tests/` outside the fixtures; the CMake build (Task 7).
**Verification**: `python -m unittest discover -s tests/checks -p "test_*.py"` passes; `.venv\Scripts\clang-format --style=file --dump-config` exits 0 at the repository root; `.venv\Scripts\clang-tidy --verify-config` prints "No config errors detected"; `fc.exe /b` between the downloaded Qt file and `.clang-format` shows only the `Standard` line.

Download the Qt file from
`https://raw.githubusercontent.com/qt/qt5/v6.12.1/_clang-format`, change only
the `Standard` line, and save it as `.clang-format` with LF line endings,
matching K08. Copy the `.clang-tidy` YAML from `STYLE-cpp.md`. Create these
fixtures:

- `format/misformatted/src/core/Bad.cpp`, holding `int  main( ) {return 0;}`
- `format/formatted/src/core/Good.cpp`, holding the same function formatted by
  the pinned clang-format
- `format/formatted/tests/core/tst_Good.cpp`, formatted, so that the test can
  require that `tests/` is selected
- `format/empty/src/`, an empty directory
- `tidy/violation.cpp`, a function that returns `0` as a pointer, which
  triggers `modernize-use-nullptr`
- `tidy/conforming.cpp`, holding `main(int argc, char *argv[])` that uses
  both parameters, so that `misc-unused-parameters` does not fire

Neither tidy fixture includes any header, so that clang-tidy needs no system
include path in the self-test.

`test_format_check.py` copies each format fixture tree into a temporary
directory, because `is_project_cpp_file` excludes the fixture path itself. It
requires exit 1 for `misformatted`, exit 0 for `formatted`, a selected file
count of two for `formatted`, and exit 2 for `empty`.

`test_tidy_check.py` builds a temporary root with `src/core/` and `tests/core/`
copies of the tidy fixtures and the repository `.clang-tidy`. It writes a
`compile_commands.json` whose entries use the command
`clang++ -std=c++20 -c <file>`. It requires exit 1 when the violation file is
listed under `src/core/`, exit 1 when it is listed under `tests/core/`, exit 0
for the conforming file alone, and exit 2 for a database whose only entry lies
outside the root. Both tests locate the executables from
`shutil.which("clang-format")` and `shutil.which("clang-tidy")` in the active
virtual environment. A test skips with a message only if the executable is
missing, and CI installs both executables.

### 7. Write the CMake skeleton, the build-version function, its test, and the placeholder executable

**Type**: WRITE
**Output**: a configurable and buildable project with targets `eidetic_core`, `eidetic_platform`, `eidetic_platform_win` (Windows), `eidetic` (Windows, not core-only), and `tst_BuildVersion`, plus CTest tests `tst_BuildVersion` and `eidetic_placeholder_exits_zero`
**Depends on**: 6
**Positive contract**:

- Root `CMakeLists.txt`:
  - `cmake_minimum_required(VERSION 3.25)`, `project(Eidetic VERSION 0.1.0 LANGUAGES CXX)`, and the option `EIDETIC_CORE_ONLY` (K05)
  - `find_package(Qt6 6.12 REQUIRED COMPONENTS Core Gui Sql Test)`, adding `Widgets` when `EIDETIC_CORE_ONLY` is off
  - `qt_standard_project_setup(REQUIRES 6.12)` and `enable_testing()`
  - `include` of the three files under `cmake/`, then `add_subdirectory(src)` and `add_subdirectory(tests)`
  - the two policy calls of Task 8 as its last lines; until Task 8 those lines do not exist
- `cmake/EideticCompileOptions.cmake` defines `eidetic_apply_project_options(<target>)`. It sets `CXX_STANDARD 20`, `CXX_STANDARD_REQUIRED ON`, `CXX_EXTENSIONS OFF`, and `COMPILE_WARNING_AS_ERROR ON`, the `STYLE-cpp.md` warning flags for MSVC or Clang, and the five Qt definitions.
- `cmake/EideticTesting.cmake` defines two functions. `eidetic_set_test_environment(<test name>)` is the single place that sets a test's runtime environment. It sets `ENVIRONMENT` to `QT_QPA_PLATFORM=offscreen`, and on Windows it sets `ENVIRONMENT_MODIFICATION` to `PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>`. `eidetic_add_qt_test(NAME <name> SOURCES <files> LIBRARIES <targets>)` builds the executable with `add_executable`, links `Qt6::Test`, calls `eidetic_apply_project_options`, registers the test with `add_test`, and calls `eidetic_set_test_environment`.
- `src/CMakeLists.txt` adds `core`, `platform`, and, when `WIN32` and not core-only, `platform/win` and the `eidetic` executable.
- `src/core/CMakeLists.txt` defines `eidetic_core` as `STATIC`, with `BuildVersion.cpp`. It links `Qt6::Core`, `Qt6::Gui`, and `Qt6::Sql` as `PUBLIC`, publishes `${PROJECT_SOURCE_DIR}/src`, and sets the `PRIVATE` compile definition `EIDETIC_PROJECT_VERSION="${PROJECT_VERSION}"` on `BuildVersion.cpp` only.
- `src/core/BuildVersion.h` declares `namespace eidetic::core { [[nodiscard]] QVersionNumber buildVersion(); }`. `BuildVersion.cpp` returns `QVersionNumber::fromString(QLatin1StringView(EIDETIC_PROJECT_VERSION))`.
- `src/platform/CMakeLists.txt` defines `eidetic_platform` as `INTERFACE`, with include directory `${PROJECT_SOURCE_DIR}/src` and `INTERFACE` links to `Qt6::Core` and `Qt6::Gui`. `src/platform/win/CMakeLists.txt` defines `eidetic_platform_win` as `INTERFACE` and links `eidetic_platform` (K12).
- `eidetic` is built with `qt_add_executable(eidetic WIN32 main.cpp)` and links `Qt6::Widgets` and `eidetic_core`. `src/main.cpp` holds the SPDX line, `#include <QApplication>`, and a `main` that constructs `QApplication app(argc, argv);` and returns `0`.
- `tests/CMakeLists.txt` adds `core` and `checks`; `tests/checks/CMakeLists.txt` stays empty until Task 8. `tests/core/tst_BuildVersion.cpp` is built through `eidetic_add_qt_test` with `QTEST_GUILESS_MAIN`, test class `TestBuildVersion`, and these test functions:
  - `equalsCMakeProjectVersion`, which compares against `QVersionNumber::fromString(QLatin1StringView(EIDETIC_TEST_EXPECTED_VERSION))`, where the test target's own definition `EIDETIC_TEST_EXPECTED_VERSION="${PROJECT_VERSION}"` is set in `tests/core/CMakeLists.txt`
  - `hasThreeSegments`
  - `isNotNull`
- `src/CMakeLists.txt` registers `eidetic_placeholder_exits_zero` with `add_test(NAME eidetic_placeholder_exits_zero COMMAND eidetic --capture --hidden)`. The test sets the property `TIMEOUT 10` and calls `eidetic_set_test_environment(eidetic_placeholder_exits_zero)`; it sets no environment property of its own.
- `CMakePresets.json` uses schema version 6 and defines:
  - a hidden configure preset `base` with `binaryDir` `${sourceDir}/build/${presetName}` and `CMAKE_EXPORT_COMPILE_COMMANDS` `ON`
  - configure presets `windows-msvc-x64-debug` and `windows-msvc-x64-release`, with generator `Ninja`, `CMAKE_C_COMPILER` and `CMAKE_CXX_COMPILER` `cl`, `CMAKE_BUILD_TYPE` `Debug` or `Release`, and the condition `hostSystemName` equals `Windows`
  - a configure preset `macos-core`, with generator `Ninja`, `CMAKE_BUILD_TYPE` `Release`, `EIDETIC_CORE_ONLY` `ON`, and the condition `hostSystemName` equals `Darwin`
  - build and test presets with the same three names; each test preset sets `"output": {"outputOnFailure": true}` and `"execution": {"noTestsAction": "error"}`
- `tools/Enter-MsvcEnvironment.ps1` behaves as K04 describes.

**Negative contract**: no preset or CMake file holds an absolute path; no directory-scope `include_directories`, `link_libraries`, `link_directories`, or `add_definitions`; no compile option is set outside `eidetic_apply_project_options`; `BuildVersion.cpp` contains no numeric version literal; `src/main.cpp` contains nothing beyond the positive contract; no C++ file is added under `src/platform/`.
**Files**: `CMakeLists.txt`, `CMakePresets.json`, `cmake/EideticCompileOptions.cmake`, `cmake/EideticTesting.cmake`, `src/CMakeLists.txt`, `src/core/CMakeLists.txt`, `src/core/BuildVersion.h`, `src/core/BuildVersion.cpp`, `src/platform/CMakeLists.txt`, `src/platform/win/CMakeLists.txt`, `src/main.cpp`, `tests/CMakeLists.txt`, `tests/core/CMakeLists.txt`, `tests/core/tst_BuildVersion.cpp`, `tests/checks/CMakeLists.txt` (empty), `tools/Enter-MsvcEnvironment.ps1`.
**Out of scope**: `cmake/EideticLinkPolicy.cmake` and the fixture tests (Task 8); the workflow (Task 10); any domain type.
**Verification**: in a PowerShell session where `. tools\Enter-MsvcEnvironment.ps1` has run, `.venv` is active, and `$env:CMAKE_PREFIX_PATH = 'C:\Qt\6.12.1\msvc2022_64'` is set, run `cmake --preset`, `cmake --build --preset`, and `ctest --preset` for `windows-msvc-x64-debug` and `windows-msvc-x64-release`. All three must pass, and the build log must show `/W4` and `/WX`. Then run `python tools/checks/format_check.py --root . --clang-format .venv\Scripts\clang-format.exe`, `python tools/checks/tidy_check.py --root . -p build\windows-msvc-x64-debug --clang-tidy .venv\Scripts\clang-tidy.exe`, `python tools/checks/platform_leak_check.py --root .`, and `python tools/checks/ownership_check.py --root .`; each exits 0. As a red-state demonstration, temporarily change `return 0;` in `main` to `return app.exec();`, build, and confirm that `eidetic_placeholder_exits_zero` fails by timeout; then revert the change and record the failing output.

Every new C++ file starts with `// SPDX-License-Identifier: MIT` and follows
`STYLE-cpp.md`. Format each file with the pinned clang-format before running
the gates. The header comment of `BuildVersion.h` states that `buildVersion`
returns the CMake project version of the build. `buildVersion` has no PRD
module-map entry, so its comment cites the tranche, not the module map.

### 8. Write the link policy and its configure-time fixture tests

**Type**: WRITE
**Output**: `cmake/EideticLinkPolicy.cmake`, the policy calls at the end of the root `CMakeLists.txt`, `tests/checks/CMakeLists.txt` with seven CTest tests, and the fixture projects under `tests/checks/fixtures/cmake-link/`
**Depends on**: 7
**Positive contract**:

- `eidetic_assert_core_link_set(<target>)` collects the target's `LINK_LIBRARIES` and `INTERFACE_LINK_LIBRARIES`. It unwraps `$<LINK_ONLY:X>` to `X`. It fails with `eidetic_core links a forbidden library: <entry>` for any other generator expression and for any entry outside `Qt6::Core`, `Qt6::Gui`, `Qt6::Sql`, and `eidetic_platform`. It fails with `eidetic_core sets link options` when `LINK_OPTIONS` or `INTERFACE_LINK_OPTIONS` is non-empty. For `eidetic_platform`, it requires that `INTERFACE_LINK_LIBRARIES` lie within `Qt6::Core` and `Qt6::Gui`, and fails otherwise with `eidetic_platform links a forbidden library: <entry>`.
- `eidetic_assert_qt_shared(<targets>)` fails with `Qt target <name> is <TYPE>; Qt must be linked dynamically` for any target whose `TYPE` is not `SHARED_LIBRARY`.
- The last two lines of the root `CMakeLists.txt` call `eidetic_assert_core_link_set(eidetic_core)` and `eidetic_assert_qt_shared(...)` with the K05-dependent Qt target list from LK-07.
- `tests/checks/CMakeLists.txt` registers `core_link_policy_accepts_allowed_set`, `core_link_policy_rejects_widgets`, `core_link_policy_rejects_win32_library`, `core_link_policy_rejects_generator_expression`, `core_link_policy_rejects_link_options`, `core_link_policy_rejects_platform_widgets`, and `qt_link_policy_rejects_static_qt`. Each test runs `${CMAKE_COMMAND} -S <fixture> -B <binary dir>/<fixture name> -G ${CMAKE_GENERATOR} -DEIDETIC_LINK_POLICY_MODULE=${PROJECT_SOURCE_DIR}/cmake/EideticLinkPolicy.cmake`. Each rejection test sets `PASS_REGULAR_EXPRESSION` to its exact message.

**Negative contract**: no fixture test uses `WILL_FAIL`; no fixture project links an installed Qt; no file under `tests/checks/fixtures/cmake-link/` is added to a target of the main project; the policy functions are not duplicated in a fixture.
**Files**: `cmake/EideticLinkPolicy.cmake`, `CMakeLists.txt` (last two lines only), `tests/checks/CMakeLists.txt`, `tests/checks/fixtures/cmake-link/<fixture>/CMakeLists.txt` and `stub.cpp` for each of the seven fixtures.
**Out of scope**: every other CMake file.
**Verification**: `ctest --preset windows-msvc-x64-debug -R link_policy` passes all seven. Then, as a red-state demonstration, temporarily add `Qt6::Widgets` to `eidetic_core`'s `target_link_libraries`; `cmake --preset windows-msvc-x64-debug` must fail with `eidetic_core links a forbidden library: Qt6::Widgets`. Revert the change, and record both outputs.

Each fixture project starts with `cmake_minimum_required(VERSION 3.25)`,
`project(<fixture> LANGUAGES CXX)`, and `include(${EIDETIC_LINK_POLICY_MODULE})`.
It then declares fake imported targets: `Qt6::Core`, `Qt6::Gui`, `Qt6::Sql`, and
`Qt6::Widgets` as `INTERFACE IMPORTED` for the core-link fixtures, and a
`STATIC IMPORTED` `Qt6::Core` with `IMPORTED_LOCATION` set to the stub's path
for `qt_link_policy_rejects_static_qt`. It adds `eidetic_platform` as
`INTERFACE` and `eidetic_core` as `STATIC` from `stub.cpp`, applies the
fixture's links, and calls the policy function. The `accepts_allowed_set`
fixture links exactly the allowed set and must configure with exit zero. Each
rejection fixture differs from it by one link:

- `Qt6::Widgets`
- `user32`
- `$<$<BOOL:1>:Qt6::Widgets>`
- `target_link_options(eidetic_core PRIVATE /DEBUG)`
- `Qt6::Widgets` on `eidetic_platform`

The static-Qt fixture calls `eidetic_assert_qt_shared(Qt6::Core)`.

### 9. Write the README, license, third-party notices, and manual matrix

**Type**: WRITE
**Output**: `README.md`, `LICENSE`, `THIRD-PARTY-NOTICES.md`, `Docs/manual-matrix.md`
**Depends on**: 8
**Positive contract**:

- `LICENSE` is the MIT license text from `https://opensource.org/license/mit` with the line `Copyright (c) 2026 Brenden Alkire`.
- `THIRD-PARTY-NOTICES.md` has these sections:
  - "Qt": Qt 6.12.1; the modules Qt Core, Qt Gui, Qt Sql, and Qt Widgets in the application, and Qt Test in tests only; license GNU LGPL version 3; linked dynamically; the Qt source for 6.12.1 is available at `https://download.qt.io/official_releases/qt/6.12/6.12.1/`; Qt's bundled third-party components are listed on the page "Licenses used in Qt" (`https://doc.qt.io/qt-6/licenses-used-in-qt.html`), and the release tranche (Tranche 19) completes the list against the shipped DLLs.
  - "Repository files derived from third-party files": `.clang-format`, derived from the Qt `_clang-format` file, BSD-3-Clause, `Copyright (C) 2016 Olivier Goffart`.
- `README.md` describes Eidetic in one sentence without the word "screenshot". Its sections are:
  - "Prerequisites": Visual Studio 2022 with the C++ desktop workload, Python 3.13, and Git
  - "Set up the toolchain": create `.venv` and install `tools/requirements.txt`; install Qt with the exact `aqt install-qt` command from Task 1
  - "Build and test": open PowerShell; dot-source `tools\Enter-MsvcEnvironment.ps1`; activate `.venv`; set `$env:CMAKE_PREFIX_PATH`; run `cmake --preset`, `cmake --build --preset`, and `ctest --preset` for both Windows presets
  - "Run": `build\windows-msvc-x64-debug\eidetic.exe`, which in this version starts and exits immediately
  - "Run the checks locally": the five check commands from Task 7 and `python -m unittest discover -s tests/checks -p "test_*.py"`
  - "Governance": names the 12 root governance documents as the authority, cites the root copies, and links nothing in the depot
- `Docs/manual-matrix.md` holds:
  - a section "Reference hardware" that states "Not yet named; required before Tranches 6, 7, and 10 (PRD open question OQ4)"
  - a section "How to record a result"
  - one section per row in this order: M-HK-1, M-HK-2, M-OV-1, M-DPI-1, M-DPI-2, M-DPI-3, M-WIN-1, M-FS-1, M-CB-1 to M-CB-12, M-ING-1, M-DEL-1, M-FOC-1, M-NET-1, M-PORT-1, M-PKG-1, M-PKG-2, M-PKG-3, M-PKG-4

  Each row section states the lock item, the executing tranche, preconditions, numbered steps, the expected result, and a results table with the columns Hardware, Windows build, Date, Result, and Tranche, holding the single row "Not yet executed".

**Negative contract**: no reference hardware is invented; no step describes behavior that contradicts the PRD lock item; no proscribed vocabulary term appears; no document cites a depot path as authority; the README describes no feature that does not exist.
**Files**: the four files in Output.
**Out of scope**: `site/`, `packaging/`, every governance document.
**Verification**: a checklist in the completion report confirms the 29 IDs in order and the six fields per row. `governance_check.py --root .` still exits 0. A search of the four files for the proscribed terms in `STYLE-vocabulary.md` and for the word "screenshot" finds none.

Derive each row's steps and expected result from the named PRD lock item's
red-state repro and non-completion condition:

| Row | Lock item | Executing tranche | Steps and expected result derive from |
| --- | --- | --- | --- |
| M-HK-1 | L01 | 8 | hotkey with the gallery hidden and another application focused; only the overlay appears, in region capture mode |
| M-HK-2 | L02 | 8 | another process holds `Shift+F11` before Eidetic starts; the conflict notification appears with a path to rebind |
| M-OV-1 | L03 | 7 | animated window plus an open menu with a fade animation; the overlay and the PNG show the frozen frame |
| M-DPI-1 | L04 | 7 | primary monitor at 100%; a 200 by 100 physical-pixel selection produces a 200 by 100 PNG of exactly the selected pixels |
| M-DPI-2 | L04 | 7 | monitor at 150% left of the primary (negative X); same expectation |
| M-DPI-3 | L04 | 7 | monitor at 200% above the primary (negative Y); same expectation |
| M-WIN-1 | L05 | 9 | window capture mode at 100% and 150% scaling; no desktop strip on the left, right, or bottom edges |
| M-FS-1 | L06 | 7 | cursor on a secondary monitor in fullscreen capture mode; the PNG is that monitor only |
| M-CB-1 to M-CB-12 | L15 | 5 | paste a capture into Chrome, Edge, Firefox, Slack desktop, Teams, Discord, Word, Outlook, PowerPoint, Paint, Paint.NET, and GIMP, one row each in that order (R18); the pasted image matches the capture, with no black, transparent, or wrongly colored result |
| M-ING-1 | L18 | 16 | ingest enabled; `Win+Shift+S` and a browser "Copy image" each add a capture with origin `clipboard` |
| M-DEL-1 | L23 | 11 | delete one capture from the gallery; the PNG and sidecar are in the Recycle Bin, and no confirmation was asked |
| M-FOC-1 | L26, L37 | 15 | focus a text editor, capture, and press `Ctrl+V` at once; the paste lands in the editor, and the preview does not activate |
| M-NET-1 | L30 | 18 | run for 24 hours under a network monitor; the only request goes to the GitHub Releases API, and none occurs with the update check off |
| M-PORT-1 | L31 | 19 | run the portable build from a removable drive under a file-system monitor; no file is written to `%LOCALAPPDATA%\Eidetic` or `%APPDATA%` |
| M-PKG-1 | L34 | 19 | install and uninstall with the Inno Setup installer; per-user, without administrator rights, with the data root kept unless the user removes it (R15) |
| M-PKG-2 | L34 | 21 | install and uninstall with winget |
| M-PKG-3 | L34 | 21 | install and uninstall with Scoop |
| M-PKG-4 | L34 | 21 | install and uninstall with Chocolatey |

### 10. Write the CI workflow

**Type**: CONFIG
**Output**: `.github/workflows/ci.yml`
**Depends on**: 9
**Positive contract**:

- `on:` holds `push` (all branches), `pull_request` (all branches), and `workflow_dispatch`, with no filters. The workflow-level `env` sets `EIDETIC_QT_VERSION: "6.12.1"`.
- The seven jobs of K11 run on `windows-2022`, except `core-macos`, which runs on `macos-15`; a comment next to that label states "macOS 15 arm64".
- Every job starts with the pinned `actions/checkout`, then the pinned `actions/setup-python` with `python-version: "3.13"`, then `python -m pip install -r tools/requirements.txt`.
- The jobs that need Qt run `aqt install-qt windows desktop ${{ env.EIDETIC_QT_VERSION }} win64_msvc2022_64 --outputdir ${{ runner.temp }}/Qt` (on macOS, `mac desktop ... clang_64`). They then append `CMAKE_PREFIX_PATH` with the installed path to `GITHUB_ENV`.
- The Windows jobs that build then run `tools/Enter-MsvcEnvironment.ps1 -ExportToGitHubEnv`.
- Job steps:
  - `build-test-windows`: a step named "G1 configure and build" (`cmake --preset windows-msvc-x64-${{ matrix.config }}` and `cmake --build --preset ...`), then a step named "G2 test" (`ctest --preset ...`)
  - `clang-format`: the format self-test, then `format_check.py --root .`
  - `clang-tidy`: configure and build the Debug preset, then the tidy self-test and `tidy_check.py -p build/windows-msvc-x64-debug`
  - `platform-leak-check`, `governance-check`, and `ownership-check`: each runs its self-test module, then its script with `--root .`
  - `core-macos`: `cmake --preset macos-core`, `cmake --build --preset macos-core`, and `ctest --preset macos-core`

**Negative contract**: no `continue-on-error`; no job-level or step-level `if:`; no `paths` or `paths-ignore`; no `-latest` label; no third-party action; no unpinned `pip install`; no list of documents, headers, tokens, or extensions in the YAML; no cache step that could restore an unpinned tool.
**Files**: `.github/workflows/ci.yml`.
**Out of scope**: release workflows (Tranche 19); GitHub Pages (Tranche 20); branch protection (Task 12, project owner).
**Verification**: an inspection checklist in the completion report states, item by item, that each positive-contract and negative-contract item holds, citing the line numbers of `ci.yml`. No YAML linter is added, because K01 pins no such tool. GitHub validates the workflow syntax on the first push in Task 12, and Task 12 fails if GitHub reports the workflow as invalid.

Use the K03 SHAs with tag comments, for example
`uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1`.
Each self-test step runs
`python -m unittest discover -s tests/checks -p test_<script>.py` before its
script, so that a job cannot pass with a broken check. Give each job the exact
`name:` value listed in K11.

### 11. Verify local green from a fresh clone

**Type**: TEST
**Output**: a completion-report section with the transcript of every local gate in a fresh clone
**Depends on**: 10
**Positive contract**: in a new PowerShell session, in a fresh local clone of the working tree, the README steps and the commands below pass. Because no commit exists, make the clone a byte copy of the working tree with `robocopy /E`, excluding `build`, `.venv`, and `.git`, into the scratchpad directory. Each command must exit as stated:

1. README "Set up the toolchain" and "Build and test" steps, word for word, for both Windows presets: exit 0.
2. `python -m unittest discover -s tests/checks -p "test_*.py"`: exit 0.
3. The five check commands from Task 7: exit 0 each.
4. `dumpbin /dependents build\windows-msvc-x64-release\eidetic.exe` lists `Qt6Widgets.dll`, and `dumpbin /dependents %CMAKE_PREFIX_PATH%\bin\Qt6Widgets.dll` lists `Qt6Gui.dll` and `Qt6Core.dll` (A03).
5. `build\windows-msvc-x64-release\eidetic.exe` exits with status 0.
6. `git grep --no-index -n -E "(^|[^A-Za-z])[A-Za-z]:[\\/]|/Users/|/opt/" -- CMakePresets.json CMakeLists.txt cmake src tests/CMakeLists.txt tests/core .github`, run in the working tree: no match. The `--no-index` flag is required because no file is tracked before Task 12. The pattern excludes `https://`, because a letter precedes its colon.
7. SHA-256 of `STYLE-vocabulary.md`, `Docs/eidetic-features.md`, and `STYLE-cpp.md` equal the LK-12 values.
8. `src/main.cpp` includes only `<QApplication>`.

**Negative contract**: no step is run in the prepared development shell; no failing command is reported as passing; G6 is recorded as not verified locally, with the reason.
**Files**: none in the repository; the completion report only.
**Out of scope**: GitHub (Tasks 12 and 13).
**Verification**: the transcript.

Record each command, its exit status, and the relevant output lines. If a step
fails, edit the file that caused the failure, keeping to the contracts of the
task whose Files field lists it, then rerun from step 1 and record both runs.

### 12. Publish the repository and make the gates required (project owner)

**Type**: REVIEW
**Output**: `brendenalkire/eidetic` exists and is public; `main` holds the tranche's files; the CI run on `main` shows eight green job runs; branch protection on `main` requires all eight
**Depends on**: 11

The project owner performs every action in this task. The agent prepares the
exact command list and verifies the results with read-only commands. The
project owner:

1. creates the public repository `brendenalkire/eidetic` on GitHub, with no
   template, README, license, or `.gitignore`
2. makes the first commit on `main`, following `STYLE-git.md`, and decides
   whether `.workflow-docs/` is included
3. adds the remote and pushes `main`
4. after the first run completes, enables branch protection on `main`, or a
   ruleset, that requires these status checks: `G1 G2 build-test-windows
   (debug)`, `G1 G2 build-test-windows (release)`, `G3 clang-format`,
   `G4 clang-tidy`, `G5 platform-leak-check`, `G6 core-macos`,
   `G7 governance-check`, and `G8 ownership-check`, using the exact check names
   GitHub shows

The agent then verifies:

- `gh run list --repo brendenalkire/eidetic --branch main --limit 1` and
  `gh run view <id> --repo brendenalkire/eidetic` show eight successful job
  runs
- the `core-macos` log shows `tst_BuildVersion` passed on an arm64 macOS 15
  image
- `gh api repos/brendenalkire/eidetic/branches/main/protection` lists the
  eight required checks
- in a fresh `git clone https://github.com/brendenalkire/eidetic` into the
  scratchpad, the SHA-256 of each of the 10 copied governance documents equals
  the Task 2 table, and the LK-12 hashes hold

The agent records the outputs. If any job fails, the agent diagnoses the
failure, edits the file that caused it in the working tree, and gives the
project owner the change to commit; the agent does not commit.

### 13. Prove the gates on a red-state pull request (project owner)

**Type**: REVIEW
**Output**: a closed, unmerged pull request whose checks fail as specified
**Depends on**: 12

The agent prepares a patch for the project owner with exactly three planted
violations:

1. a new file `src/ui/RedState.cpp` holding the SPDX line and
   `#include <windows.h>`, compiled by no target
2. the deletion of `STYLE-architecture.md`
3. `Qt6::Widgets` added to `eidetic_core`'s `target_link_libraries` in
   `src/core/CMakeLists.txt`

The project owner creates the branch `check/red-state` from `main`, applies the
patch, pushes, and opens a pull request against `main`. The agent verifies with
`gh pr checks` that `G5 platform-leak-check`, `G7 governance-check`, both
`build-test-windows` runs, and `G6 core-macos` fail. It verifies that the
failure output of each check names its planted violation, and that
`gh pr view --json mergeStateStatus` reports `BLOCKED`. The project owner then
closes the pull request without merging and deletes the branch. The agent
records the check results and the merge state.

### 14. Write the tranche completion report

**Type**: REVIEW
**Output**: the completion report for Tranche 1, saved in the workflow directory as the execution skill names it
**Depends on**: 13

The agent writes a report that maps each lock item LK-01 to LK-15 to its
verification artifact and result. It includes:

- the Task 2 and Task 12 hash tables
- the upstream primary-source conclusions listed under "Required revalidation
  before implementation"
- the red-state demonstrations from Tasks 7, 8, and 13
- the local transcript from Task 11
- the CI run identifiers from Tasks 12 and 13
- the statement that no manual matrix row was executed in this tranche,
  because none of their contracts exists yet
- the full command log, showing that no agent ran a mutating git or `gh`
  command

The project owner reviews the report against the tranche acceptance criteria.
The tranche is complete when the project owner accepts it.
