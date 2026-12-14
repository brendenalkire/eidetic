# Eidetic

Eidetic is a Windows desktop application, in development, that will store every
capture in a searchable history, where the user can annotate and re-copy it.

This version contains the build system; the continuous-integration (CI) gates;
the core target `eidetic_core` with the domain types, the data location, the
settings, and the sidecar codec; the platform interfaces with test fakes; and
a placeholder executable. It has no user-facing feature yet.

## Prerequisites

- Windows 10 or Windows 11, x64.
- Visual Studio 2022 or Visual Studio 2026 with the "Desktop development with
  C++" workload. CI builds with Visual Studio 2022.
- Python 3.13.
- Git.

## Set up the toolchain

Run these commands once, in PowerShell, from the repository root. They create
the Python virtual environment `.venv` with the pinned tools from
`tools/requirements.txt`, then install Qt 6.12.1 into `C:\Qt`. The Qt
installer, aqtinstall, writes `aqtinstall.log` to the current directory, so the
commands run it from the temporary directory.

```powershell
python -m venv .venv
.venv\Scripts\python -m pip install -r tools/requirements.txt
$repo = (Get-Location).Path
Push-Location $env:TEMP
& "$repo\.venv\Scripts\aqt.exe" install-qt windows desktop 6.12.1 win64_msvc2022_64 --outputdir C:\Qt
Pop-Location
```

## Build and test

Open a new PowerShell window at the repository root and run the commands below.
The script `tools\Enter-MsvcEnvironment.ps1` applies the Microsoft Visual C++
(MSVC) x64 compiler environment to the session. CMake finds Qt only through the
environment variable `CMAKE_PREFIX_PATH`.

```powershell
. tools\Enter-MsvcEnvironment.ps1
. .venv\Scripts\Activate.ps1
$env:CMAKE_PREFIX_PATH = 'C:\Qt\6.12.1\msvc2022_64'

cmake --preset windows-msvc-x64-debug
cmake --build --preset windows-msvc-x64-debug
ctest --preset windows-msvc-x64-debug

cmake --preset windows-msvc-x64-release
cmake --build --preset windows-msvc-x64-release
ctest --preset windows-msvc-x64-release
```

If PowerShell refuses to run the two scripts, first run
`Set-ExecutionPolicy -Scope Process -ExecutionPolicy RemoteSigned` in the same
window.

CTest runs each test with `QT_QPA_PLATFORM=offscreen` and with the Qt DLL
directory prepended to `PATH` for the test process.

## Run

The executable is `build\windows-msvc-x64-debug\eidetic.exe` (or the
`windows-msvc-x64-release` equivalent). In this version it starts and exits
immediately with status zero. Until the release tranche deploys the Qt DLLs
beside the executable, the Qt `bin` directory must be on `PATH`:

```powershell
$env:PATH = "$env:CMAKE_PREFIX_PATH\bin;$env:PATH"
build\windows-msvc-x64-debug\eidetic.exe
```

## Run the checks locally

In the session prepared under "Build and test", after a Debug build, these
commands run the self-tests of the check scripts and the checks behind the CI
gates G3, G4, G5, G8, and G7:

```powershell
python -m unittest discover -s tests/checks -p "test_*.py"
python tools/checks/format_check.py --root . --clang-format .venv\Scripts\clang-format.exe
python tools/checks/tidy_check.py --root . -p build\windows-msvc-x64-debug --clang-tidy .venv\Scripts\clang-tidy.exe
python tools/checks/platform_leak_check.py --root .
python tools/checks/ownership_check.py --root .
python tools/checks/governance_check.py --root .
```

Each check exits 0 on success, 1 on a violation, and 2 when it finds nothing
to check.

## Governance

The governance documents at the repository root are the authority for all
work on Eidetic, and contributors read them line by line before planning,
implementing, or reviewing a change:

- `STYLE-architecture.md`
- `STYLE-verification.md`
- `STYLE-workflow-docs.md`
- `STYLE-workflow-vocabulary.md`
- `STYLE-upstream-contracts.md`
- `STYLE-agent-handoffs.md`
- `STYLE-agent-language.md`
- `STYLE-writing.md`
- `STYLE-docs.md`
- `STYLE-git.md`
- `STYLE-vocabulary.md`
- `STYLE-cpp.md`

The CI gate G7 (`tools/checks/governance_check.py`) fails when any of them is
missing or empty.

## License

Eidetic is licensed under the MIT License (see `LICENSE`). It uses Qt under the
GNU Lesser General Public License version 3; see `THIRD-PARTY-NOTICES.md`.
