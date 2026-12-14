---
date-created: 2026-12-13T16:00:00
date-updated: 2026-12-13T16:00:00
---

# STYLE-cpp.md

## Purpose and scope

This document is the C++ style authority for Eidetic (PRD open question OQ1).
It governs every C++ source and header file under `src/` and `tests/`, the CMake
files that build them, and the `.clang-format` and `.clang-tidy` files that
enforce it.

Where this document is silent, the Qt Coding Style
(`https://wiki.qt.io/Qt_Coding_Style`) and the Qt Coding Conventions
(`https://wiki.qt.io/Coding_Conventions`) apply. Where this document conflicts
with those pages, this document wins. Where this document conflicts with
`STYLE-vocabulary.md` on a word used in an identifier, `STYLE-vocabulary.md`
wins.

## Mandatory reading and pass-forward

All contributors, including agents, must read this document line by line before
planning, writing, reviewing, or delegating C++ or CMake work. Downstream
tranche documents, tasking documents, reviews, audits, and delegated tasks that
touch C++ or CMake must name this document as required reading and restate the
rules that apply to their scope.

## Language and compilers

- The language standard is C++20. Every project target sets
  `CXX_STANDARD 20`, `CXX_STANDARD_REQUIRED ON`, and `CXX_EXTENSIONS OFF`.
- The Windows compiler is MSVC x64 from the Visual Studio 2022 toolset, which
  matches the Qt `win64_msvc2022_64` binaries. The `core-macos` job uses
  AppleClang.
- MSVC compile options: `/W4 /permissive- /utf-8 /Zc:__cplusplus`.
  Clang and AppleClang compile options: `-Wall -Wextra -Wpedantic`.
- Every project target sets `COMPILE_WARNING_AS_ERROR ON`. Qt headers are
  included as system headers through the Qt imported targets, so that Qt's own
  warnings do not fail the build.

## Formatting

- The file `.clang-format` is the Qt project file `_clang-format` from the
  repository `qt/qt5` at tag `v6.12.1`, copied with its copyright and SPDX
  header intact, with one change: `Standard: c++17` becomes
  `Standard: c++20`.
- The formatter is clang-format 23.1.5, installed from the PyPI package
  `clang-format==23.1.5`. The CI gate G3 runs
  `clang-format --dry-run --Werror` over every C++ file under `src/` and
  `tests/`, except files under `tests/checks/fixtures/`.
- The Qt file disables include sorting. Includes appear in four groups, in this
  order, separated by one blank line: the file's own header; project headers in
  double quotes; Qt headers in angle brackets in the class form (`<QString>`);
  C++ standard library headers.

## Naming

- Words in identifiers follow `STYLE-vocabulary.md`. A proscribed term never
  appears in an identifier, file name, settings key, sidecar key, or
  command-line flag.
- Identifier forms:

  | Entity | Form | Example |
  | --- | --- | --- |
  | Namespace | `lower_case` | `eidetic::core` |
  | Class, struct, enumeration, type alias, template parameter | `UpperCamelCase` | `CaptureStore` |
  | Enumerator | `UpperCamelCase`, in an `enum class` | `CaptureMode::Region` |
  | Function and member function | `lowerCamelCase` | `addImage` |
  | Variable, parameter, constant | `lowerCamelCase` | `historyCap` |
  | Private or protected data member | `m_` plus `lowerCamelCase` | `m_dataRoot` |
  | Public data member of a struct | `lowerCamelCase` | `lastCapturedAt` |
  | Macro | `UPPER_CASE` with the prefix `EIDETIC_` | `EIDETIC_TRACE_CAPTURE` |

- Accessors follow the Qt convention: a getter is named after the property
  (`note()`), a setter adds `set` (`setNote()`), and a boolean getter starts
  with `is` or `has` (`isPinned()`). No getter starts with `get`.
- Every enumeration is an `enum class`.
- Each primary class has one header and one source file named exactly after
  the class: `CaptureStore.h` and `CaptureStore.cpp`. A file whose primary
  entity is a free function is named after the function in `UpperCamelCase`:
  `BuildVersion.h` declares `buildVersion()`. Headers use `#pragma once`.
- A test file is named `tst_<EntityName>.cpp`, and its test class is named
  `Test<EntityName>`. Each test function name states the verified behavior in
  `lowerCamelCase`, for example `rejectsMalformedSidecar`.
- The clang-tidy check `readability-identifier-naming`, configured under
  "Static analysis", enforces the forms in the table.

## Ownership and lifetime

- A `QObject` that has a parent is allocated with `new` and a parent argument.
  The parent deletes it.
- An owned object that is not a `QObject`, and a `QObject` without a parent, is
  held by `std::unique_ptr`.
- Project code contains no `delete` expression. A `QObject` that must be
  destroyed during event processing is destroyed with `deleteLater()`.
- `std::shared_ptr` is used only when two or more named objects share a
  lifetime. A comment at the declaration names those objects.
- Non-owning access uses a reference when the referenced object is required,
  a raw pointer when it is optional and is not a `QObject`, and `QPointer` when
  it is a `QObject` that may be destroyed while the pointer is held.
- Modules receive their dependencies through constructor parameters, as
  references or non-owning pointers. The composition root in `src/app/` owns
  the concrete objects. No module constructs its own platform service.

## Error handling

- Project code does not throw exceptions.
- A function whose failure is expected returns a value that represents the
  failure: `std::optional<T>` when the caller needs no reason, and a named
  result type with an `enum class` reason when the caller needs one (for
  example `ParseResult` and `HotkeyRegistrationResult` in the PRD). Functions
  that return a result type are declared `[[nodiscard]]`.
- No exception may leave a slot, a signal emission, an event handler (`event`
  or any `*Event` override), `QRunnable::run`, a thread entry function, or a
  callback passed to Qt or to the operating system. Code in those functions
  that calls a standard library function that can throw an exception other
  than `std::bad_alloc` catches that exception at the call and converts it into
  a result value or a log entry.
- `Q_ASSERT` checks programmer errors only. It never validates file contents,
  user input, clipboard contents, or operating-system results.

## Qt usage

- Signal and slot connections use the function-pointer form,
  `connect(sender, &Sender::signal, receiver, &Receiver::slot)`. The macros
  `SIGNAL()` and `SLOT()` are not used. A connection to a lambda passes a
  context object as its third argument.
- Every `QObject` subclass declares `Q_OBJECT`. The build uses `AUTOMOC`
  through `qt_standard_project_setup`.
- Every user-visible string passes through `tr()` (PRD decision D27).
  Translatable strings are not assembled by concatenation; they use `%1`
  placeholders and `QString::arg`.
- String literals use `u"..."_s` with `using namespace Qt::StringLiterals;`.
- Every project target defines `QT_NO_FOREACH`, `QT_NO_CAST_FROM_ASCII`,
  `QT_NO_CAST_TO_ASCII`, `QT_NO_URL_CAST_FROM_STRING`, and
  `QT_NO_NARROWING_CONVERSIONS_IN_CONNECT`.
- A `QObject` is used only from the thread it has affinity with. Work crosses
  threads only through queued signal and slot connections.

## Platform confinement

- Win32 headers (including Qt's `qt_windows.h`), Win32 function declarations
  (`__declspec(dllimport)`, `WINAPI`, `__stdcall`), and `#pragma comment(lib,
  ...)` appear only in `src/platform/win/` and in the Win32 test directories
  `tests/platform/win/` and `tests/helpers/win/`. Qt private headers
  (`/private/` paths) and Qt platform-abstraction headers (`qpa/` paths) are
  under the same restriction, because they expose native handles.
- Code outside those directories may test `Q_OS_WIN` only to choose between
  calls to platform interfaces declared in `src/platform/`. It never selects
  Win32 code.
- The script `tools/checks/platform_leak_check.py` (CI gate G5) is the single
  authoritative implementation of these rules.
- The library target `eidetic_core` links `Qt6::Core`, `Qt6::Gui`, `Qt6::Sql`,
  and the header-only target `eidetic_platform` only. The CMake function
  `eidetic_assert_core_link_set` in `cmake/EideticLinkPolicy.cmake` is the
  single authoritative implementation of this rule.

## Testing

- Tests use Qt Test. Each entity under test has one test executable built from
  `tst_<EntityName>.cpp`.
- Tests of `eidetic_core` use `QTEST_GUILESS_MAIN`. Widget tests use
  `QTEST_MAIN` and run with `QT_QPA_PLATFORM=offscreen` when they do not need a
  desktop window system.
- Every test executable is registered with CTest through the CMake function
  `eidetic_add_qt_test` in `cmake/EideticTesting.cmake`.
- Tests make no network request.

## CMake

- The minimum CMake version is 3.25. `CMakePresets.json` uses schema
  version 6.
- CMake files use target commands only. Directory-scope `include_directories`,
  `link_directories`, `link_libraries`, and `add_definitions` are not used.
- The root `CMakeLists.txt` calls `qt_standard_project_setup(REQUIRES 6.12)`.
- Qt is found through `CMAKE_PREFIX_PATH`. No CMake file or preset contains an
  absolute path to a local Qt installation.
- Qt is linked dynamically. No CMake file links a static Qt build or a
  GPL-only Qt module.

## Static analysis

- The analyzer is clang-tidy 23.1.6, installed from the PyPI package
  `clang-tidy==23.1.6`.
- The file `.clang-tidy` contains exactly the configuration below. CI gate G4
  runs it over every translation unit under `src/` and `tests/` in the build's
  `compile_commands.json`, except generated files and files under
  `tests/checks/fixtures/`, and requires zero diagnostics.

  ```yaml
  Checks: >
    -*,
    bugprone-*,
    -bugprone-easily-swappable-parameters,
    clang-analyzer-*,
    cppcoreguidelines-pro-type-cstyle-cast,
    cppcoreguidelines-slicing,
    cppcoreguidelines-virtual-class-destructor,
    misc-definitions-in-headers,
    misc-misplaced-const,
    misc-redundant-expression,
    misc-throw-by-value-catch-by-reference,
    misc-unused-alias-decls,
    misc-unused-parameters,
    misc-unused-using-decls,
    modernize-*,
    -modernize-use-trailing-return-type,
    -modernize-use-nodiscard,
    performance-*,
    readability-container-size-empty,
    readability-else-after-return,
    readability-identifier-naming,
    readability-redundant-control-flow,
    readability-redundant-declaration,
    readability-redundant-smartptr-get,
    readability-redundant-string-init
  WarningsAsErrors: '*'
  HeaderFilterRegex: '.*[/\\](src|tests)[/\\].*'
  ExcludeHeaderFilterRegex: '.*_autogen.*'
  SystemHeaders: false
  CheckOptions:
    readability-identifier-naming.NamespaceCase: lower_case
    readability-identifier-naming.ClassCase: CamelCase
    readability-identifier-naming.StructCase: CamelCase
    readability-identifier-naming.EnumCase: CamelCase
    readability-identifier-naming.EnumConstantCase: CamelCase
    readability-identifier-naming.TypeAliasCase: CamelCase
    readability-identifier-naming.TemplateParameterCase: CamelCase
    readability-identifier-naming.FunctionCase: camelBack
    readability-identifier-naming.MethodCase: camelBack
    readability-identifier-naming.VariableCase: camelBack
    readability-identifier-naming.ParameterCase: camelBack
    readability-identifier-naming.PrivateMemberCase: camelBack
    readability-identifier-naming.PrivateMemberPrefix: m_
    readability-identifier-naming.ProtectedMemberCase: camelBack
    readability-identifier-naming.ProtectedMemberPrefix: m_
    readability-identifier-naming.PublicMemberCase: camelBack
    readability-identifier-naming.MacroDefinitionCase: UPPER_CASE
    readability-identifier-naming.MacroDefinitionPrefix: EIDETIC_
  ```

- A suppression names the check and states the reason on the same line, for
  example `// NOLINT(bugprone-branch-clone): both branches log distinct
  failures`. A bare `NOLINT`, `NOLINTNEXTLINE` without a check name, or a
  `NOLINTBEGIN` block is not used.
- A change to the check list or the check options requires the project
  owner's approval and an update to this document in the same change.

## Source file header and licensing

- Every C++ file under `src/` and `tests/` starts with the line
  `// SPDX-License-Identifier: MIT`.
- No code is copied or adapted from Flameshot, ShareX, Greenshot, or any other
  GPL-licensed project (PRD decision D36). Third-party code carries a
  permissive license and is listed in `THIRD-PARTY-NOTICES.md`.

## Comments

- Comment prose follows `STYLE-writing.md` and `STYLE-vocabulary.md`.
- The header of every class that the PRD module map names states that class's
  single responsibility, in the words of the module map.
