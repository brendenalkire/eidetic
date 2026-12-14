---
date-created: 2026-12-13T21:05:00
workflow-instrument: Completion report
workflow-status: Approved
workflow-agent-thread-id: claude-code/31162527-49b9-4dc8-acb2-df0d63856f54
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
workflow-prd: .workflow-docs/202612112308_eidetic-windows-v1/01_prd.md
workflow-tranche: .workflow-docs/202612112308_eidetic-windows-v1/02_tranches.md
workflow-tasking: .workflow-docs/202612112308_eidetic-windows-v1/03-02_tranche-02--tasking-1.md
---

# Completion report for Tranche 2: Core domain types and persistence contracts

## Status

Tasks 1 to 11 are complete, and every local gate passes (G1 to G5, G7, and
G8). The project owner performed Task 12 on 2026-12-14 (commit `e45d01f`,
pull request #3). The `pull_request` run 49252520585 passes all eight
required checks, and its G6 log closes LK-17. In the `push` run
49252512682, the Release job failed while installing Qt, before any build
step; until the owner reruns that job and it passes, pull request #3 is
`BLOCKED` by branch protection. "CI run identifiers" records both runs. The
tranche is complete when that rerun passes and the owner accepts this
report.

The project owner had not created the branch
`feature/tranche-02-core-domain-types` when execution began. The agent
worked on `main`, without committing. `git switch -c
feature/tranche-02-core-domain-types` moves every uncommitted change to the
new branch unchanged (Task 12 commands).

Five points from Tasks 1 to 11 need the project owner's decision or
acknowledgement; they are listed under "Decisions for the project owner".
The open decisions O1 and O2 from the post-review revision also need the
owner's decision; they are listed under "Post-review revision (2026-12-14)",
and both belong in the Tranche 3 tasking at the latest. The most important
point from Tasks 1 to 11 is a gap
in tasking decision K04: the K04 rules, applied literally, accept text of
spaces only as the key `Qt::Key_Space`, while lock item LK-16 requires that
text to be rejected.

No agent ran a mutating git or `gh` command (LK-21). No agent committed a
file; the project owner made the Task 12 commit and opened the pull request.

After a code review of the working tree on 2026-12-13, the project owner
authorized the repair of the defects that the review found. The repair is
described under "Post-review revision (2026-12-14)". It led to Tranche 2
amendments A01 to A05 to the tasking decisions K01, K03, K04, K05a, and K08.
The project owner ratified A01 to A05 on 2026-12-14 by approving this report,
and the agent copied their text into the tasking file under "Amendments
ratified during execution (2026-12-14)". The sections below record the state
after the repair; each changed statement names the finding or amendment that
changed it.

## Post-review revision (2026-12-14)

### Scope of the repair

The repair changed these files only: `src/core/Settings.cpp`,
`src/core/Settings.h`, `src/core/SidecarCodec.cpp`, `src/core/SidecarCodec.h`,
`src/core/HotkeyBinding.cpp`, `src/core/HotkeyBinding.h`,
`src/core/DataLocation.cpp`, `src/core/DataLocation.h`,
`src/core/UtcTimestamp.cpp`, `src/core/UtcTimestamp.h`,
`tests/core/tst_Settings.cpp`, `tests/core/tst_SidecarCodec.cpp`,
`tests/core/tst_HotkeyBinding.cpp`, `tests/core/tst_DataLocation.cpp`, and
`tests/core/tst_UtcTimestamp.cpp`. No governance document, CMake file, sidecar
fixture, platform file, or file under `tools/`, `cmake/`, or `.github/`
changed. The governance hashes under "Governance document hashes" still hold.
No agent ran a mutating git or `gh` command; the post-review command log is
named under "Command log".

### Findings and repairs

Each row names the review finding, the defect in the Task 1 to 11 code, the
repair, and the probe under "Red-state demonstrations" that fails the Task 1
to 11 code.

| Finding | Defect | Repair | Probe |
| --- | --- | --- | --- |
| R1 (review H1) | After a failed write to an existing, non-empty `settings.ini`, Qt keeps the unwritten values in the `QConfFile` entry that every `QSettings` object on that path shares. The next `QSettings` object on the path, including the one that a getter constructs, reads those values and syncs them to the file. `setIngestEnabled(true)` returned `false`, and `isIngestEnabled()` then returned `true`. | `Settings` opens `QSettings` only on private copies of `settings.ini` in a new `QTemporaryDir`, never on `settings.ini` itself (A01). | P13 |
| R2 (review H2) | The K03 success test `status() != QSettings::AccessError` can report success for a failed write, because `QSettingsPrivate::setStatus` keeps the first error, so a `FormatError` from a malformed file hides a later `AccessError`. P13 showed that the defect was latent in the Task 5 code, not live: `versionTextForWrite` read the file just before the write, so the writing `QSettings` object reused the cached entry and never recorded `FormatError`. A change in the read order or an eviction from Qt's cache would expose it. The review had described it as live; that description was wrong. | The setter result no longer depends on any `QSettings` status (A01). | P13 (through R1, not through the status) |
| R3 (review H3) | `SidecarCodec::serialize` wrote JSON that `SidecarCodec::parse` rejects, for a record with a null capture ID, an invalid timestamp, a `contentHash` that is not 32 bytes, a width of 0, a capture mode with origin `clipboard`, a stroke width of 0 (the member default), a block size of 0 (the member default), an empty or duplicate shape ID, a rect width or height of 0, or a coordinate that is not finite. `Q_ASSERT` caught five of these cases in Debug builds only. It also wrote a `QColor` that is not valid (the member default) as some valid color. | `serialize` returns `SerializeResult`, parses its own output, and refuses the record when `parse` rejects that output or when a shape color is not valid (A02). | P16 |
| R4 (review L1) | A default-constructed `ParseResult` reported `isOk() == true` and held no sidecar. | `ParseResult::isOk` returns `sidecar.has_value()` (A02). | none; the change is the definition |
| R5 (review L2) | `parseUtcTimestamp` accepted `2026-12-12T24:00:00.000Z` as midnight of the next day, a second spelling of one instant. | `parseUtcTimestamp` also requires `formatUtcTimestamp(time) == text` (A04). | P14 |
| R6 (review L3) | On Windows, `DataLocation::resolve` accepted the drive-relative path `C:bin` and the rooted path `/bin`. `QDir::isRelativePath` is false for both, and the system resolves both against a working directory, which LK-02 forbids. | `resolve` cleans the path and then requires `isFullyQualified` (A05). | P15 |
| R7 (review M2) | `HotkeyBinding::fromCombination` accepted combinations whose portable text `parse` reads back as another combination: the lowercase key values 0x61 to 0x7A, and values between the named keys, which Qt writes as `??`. `Settings` would have stored such a binding and read back the default `Shift+F11`. No combination that a key event produces failed: every key value from `Qt::Key_Space` to `Qt::Key_AsciiTilde` other than 0x61 to 0x7A, including `Ctrl+,` and `Ctrl++`, round-trips with each modifier subset. | `fromCombination` also requires `hasStableText` (A03). | P17 |
| R8 (review L5) | `Settings.cpp` spelled the boolean text `true` and `false` in the key table, `parseBoolean`, and `booleanText`. | The constants `trueText` and `falseText` hold the text once. | none; no behavior changed |

### Ratified Tranche 2 amendments

Each amendment replaces or extends one tasking decision. The project owner
ratified them on 2026-12-14, as for Tranche 1, by approving this report. At
the owner's request, the agent then copied the ratified text into the tasking
file under "Amendments ratified during execution (2026-12-14)", before the
section "Environment baseline", and added a pointer to the amendment at each
tasking passage it supersedes. The agent changed nothing else in the tasking
file.

- **A01 (K03, `Settings` reading and writing).** Replace the K03 bullets
  "Reading" (first sentence), "Writing", and "Why a local `QSettings` per
  operation" with:
  - `Settings` constructs `QSettings` only on a private copy of the settings
    file, written into a new `QTemporaryDir` under `QDir::tempPath()`. It never
    constructs `QSettings` on `DataRoot::settingsFilePath()`. Reason: Qt keeps
    one `QConfFile` per absolute path for the life of the process
    (`qsettings.cpp`, `QConfFile::fromName`, lines 148 to 167, at `v6.12.1`).
    A failed sync returns before it clears `addedKeys` (lines 1343 to 1346 and
    1465 to 1467). When the file was not empty, `~QConfFileSettingsPrivate`
    moves the entry into the unused cache with those keys (lines 1142 to
    1151). Every new `QSettings` object syncs at construction (`initAccess`,
    line 919), and `get` reads `addedKeys` first (lines 1217 to 1220).
  - A getter reads the settings file with `QFile`. An absent or empty file
    yields the table default without a copy. A file that cannot be read, or a
    copy that cannot be written, yields a warning through `lcSettings` and the
    table default. Otherwise the getter reads the key from a private copy
    through the one helper that calls `QSettings::value`.
  - A setter creates the folder of the settings file when it does not exist,
    as `QConfFile::isWritable` did (lines 134 to 139); see open decision O1.
    It takes `QLockFile` on `settings.ini.lock`, the lock file name that
    `QSettings` uses. It writes the current file text into a staged copy, sets
    the key and `settings/version` there through `QSettings`, and syncs. It
    confirms the result on a second copy: both values must read back as the
    written text. It then replaces the settings file with `QSaveFile` and
    returns the result of `QSaveFile::commit`. It returns `false`, after a
    warning through `lcSettings` that names the key, the file, and the failed
    step, when any step fails. No `QSettings` status decides the result.
  - The version rule and the rule that keys `Settings` does not declare are
    kept do not change.
  - Verification artifacts: `tst_Settings` functions
    `failedWriteLeavesNoPendingValue`,
    `writeToMalformedReadOnlyFileReturnsFalse`,
    `writeRepairsMalformedWritableFile`, and `storesHotkeyBindingWithComma`;
    `writeFailureReturnsFalse` and `writeSucceedsAfterEarlierFailure` now also
    expect the warning. Task 11 inspection 4 is unchanged (one `.value(` call).
    Task 11 inspection 5 now also lists `QFile` and `QSaveFile` lines in
    `src/core/Settings.cpp`; LK-13 concerns sidecar JSON, and the amendment
    adds `src/core/Settings.cpp` to the expected result of that inspection.
- **A02 (K08, `SidecarCodec::serialize` and `ParseResult`).** Replace the
  declaration of `serialize` with
  `[[nodiscard]] static SerializeResult serialize(const CaptureRecord &record, const PreservedFields &preserved)`
  and add `struct SerializeResult { SidecarParseError error = SidecarParseError::None; QString errorField; std::optional<QByteArray> json; [[nodiscard]] bool isOk() const; }`,
  where `json` has a value if and only if `error` is `None`. `serialize`
  builds the JSON as K08 serialize steps 1 to 5 state, then calls `parse` on
  it. When `parse` fails, `serialize` returns `parse`'s `error` and
  `errorField` and no JSON. Before it builds the JSON, `serialize` refuses a
  shape whose color is not valid with `InvalidField` and the path
  `shapes[i].color`. Delete the K08 sentence "A null `id`, an invalid
  timestamp, a `contentHash` that is not 32 bytes, or a width or height below
  1 is a programmer error, checked with `Q_ASSERT`": `STYLE-cpp.md` "Error
  handling" limits `Q_ASSERT` to programmer errors, and Release builds remove
  it, so the codec must refuse such a record in every build type.
  `ParseResult::isOk` returns `sidecar.has_value()`. Consumer obligation for
  Tranche 3: `CaptureStore` treats a `SerializeResult` without JSON as a write
  failure, writes no file, and emits `writeFailed` with `errorField`.
  Verification artifacts: `tst_SidecarCodec::refusesRecordThatParseRejects`
  (14 cases, each with its expected `error` and `errorField`) and
  `writtenSidecarParsesForEveryAcceptedRecord` (a color in the HSV model and a
  `createdAt` with an offset are written and parse).
- **A03 (K04, `HotkeyBinding::fromCombination`).** Add a fourth acceptance
  rule: `QKeySequence::fromString` with `QKeySequence::PortableText` reads the
  combination's portable text as exactly the same combination (the function
  `hasStableText` in `HotkeyBinding.cpp`). `parse` keeps calling
  `fromCombination`, so the rule covers both entry points. Verification
  artifacts: `tst_HotkeyBinding::everyAcceptedCombinationRoundTrips` (every
  key value from `Qt::Key_Space` to `Qt::Key_AsciiTilde` and from
  `Qt::Key_Escape` to `Qt::Key_Escape + 0x120`, each with the 16 subsets of
  Shift, Ctrl, Alt, and Meta) and `acceptsPunctuationKeys` (`Ctrl+,`,
  `Ctrl++`, `Shift+,`, `Ctrl+Space`, `Alt+-` are accepted).
- **A04 (K05a, `parseUtcTimestamp`).** Add the condition
  `formatUtcTimestamp(time) == text`. Verification artifact:
  `tst_UtcTimestamp::rejectsOtherIsoForms` row `hour 24`. The residual risk
  "`24:00:00.000Z` accepted" is closed.
- **A05 (K01 step 1, `DataLocation::resolve`).** Replace step 1 and step 2
  with: `resolve` sets `dir` to
  `QDir::cleanPath(QDir::fromNativeSeparators(executableDir))`; if `dir` is
  empty, `QDir::isRelativePath(dir)` is true, or
  `QFileInfo(dir).absoluteFilePath()` differs from `dir` when case is ignored,
  `resolve` logs the existing critical message and returns `std::nullopt`.
  Reason: on Windows, `QFileSystemEntry::isRelative` is false for `C:bin` and
  `/bin` (`qfilesystementry.cpp`, lines 218 to 224, at `v6.12.1`), and
  `QFileSystemEngine::absoluteName` resolves both through the system and
  writes the drive letter in uppercase (`qfilesystemengine_win.cpp`, lines
  980 to 1008). Verification artifact:
  `tst_DataLocation::rejectsDriveRelativeExecutableDir` (rows `C:bin` and
  `C:bin/` on every kernel; the rooted path, with `/` and with `\`
  separators, on `winnt`). The test uses no `QSKIP`.

### Open decisions that the repair did not settle

- **O1: the data-root folder is created by the first `Settings` setter.**
  `QConfFile::isWritable` created it before the repair; A01 makes the
  creation explicit in `writeStoredText` and in the comment on `Settings` in
  `Settings.h`. TD04 assigns creation of the folder layout and the
  `layout-version` file to `CaptureStore` (Tranche 3), and TD04 makes
  `CaptureStore` refuse to write a data root whose `layout-version` is newer
  than the build. `Settings` does not read `layout-version` and still writes
  into such a data root. Options: record the creation in K03 and leave the
  `layout-version` check to `CaptureStore` only; or make a setter return
  `false` when the data root does not exist and require the composition root
  (Tranche 7) to open `CaptureStore` before any settings write. The decision
  belongs in the Tranche 3 tasking at the latest.
- **O2: the K09 header rule has no check.** K09 lets a header in
  `src/platform/` include only the value-type headers of `src/core/`
  (`HotkeyBinding.h` in this tranche). No check in `tools/checks/` enforces
  that rule, and `tools/` is out of scope for Tranche 2. When Tranche 3 links
  `eidetic_core` to `eidetic_platform`, headers include in both directions.
  Proposed: the Tranche 3 tasking adds a rule to
  `tools/checks/platform_leak_check.py` or `tools/checks/ownership_check.py`
  that lists the `src/core/` headers allowed in `src/platform/`.

## Governance and required reading

Read line by line at the repository root before Task 1: `STYLE-architecture.md`,
`STYLE-verification.md`, `STYLE-workflow-docs.md`,
`STYLE-workflow-vocabulary.md`, `STYLE-upstream-contracts.md`,
`STYLE-agent-handoffs.md`, `STYLE-agent-language.md`, `STYLE-writing.md`,
`STYLE-docs.md`, `STYLE-git.md`, `STYLE-vocabulary.md`, and `STYLE-cpp.md`.
Read in full: the tasking file; the tranche plan sections "Common execution
controls", "Proposed tranche-level decisions for ratification", "Upstream
primary sources omitted by the PRD", "Preconditions that block tasking", the
lock-item and supported-surface maps, and "Tranche 2"; the PRD sections that
the tasking names (L09, L11, L17, L31, L32; D01 to D36; R01 to R18; "Target
architecture"; "Module design" for `SidecarCodec`, `DataLocation` and
`Settings`, and the platform interfaces; "Tranche gates"; "Handoff packet";
"Testing and verification decisions"). The Tranche 1 completion report, in
its pull request 2 version, served as the structure of this report.

## Decisions for the project owner

1. **K04 gap: text of spaces only (LK-16 row "spaces").** `QKeySequence`
   decodes `"   "` and `" "` as one combination with key `Qt::Key_Space` and
   no modifier (`qkeysequence.cpp`, `decodeString`, at `v6.12.1`: the key name
   is trimmed to its last character, which is a space). The three K04 rules
   accept that combination, so the LK-16 row "spaces" cannot pass under K04 as
   written. A probe program built against Qt 6.12.1 on Windows confirmed the
   decoding (command log). `HotkeyBinding::parse` therefore first rejects text
   whose `trimmed()` form is empty. The text `Space` still parses as
   `Qt::Key_Space`, and every other LK-16 row is unaffected. Probe P12 shows
   that the row fails without the check. The agent judged the check derivable
   from LK-16 and did not stop; the owner may amend K04 to record it, or
   choose another rule.
2. **`HotkeyBinding::fromCombination` also rejects a key value of zero.**
   `QKeyCombination::fromCombined(0)` (or a modifier-only combined value)
   yields key value `0`, which names no key and writes empty text that
   `parse` rejects. K04 names `Qt::Key_unknown` only. Test
   `fromCombinationRejectsMissingKey` covers it.
3. **Every enumeration has the base type `std::uint8_t`.** clang-tidy check
   `performance-enum-size` (in `performance-*`, enabled by `.clang-tidy` and
   `STYLE-cpp.md` "Static analysis") rejects an `int`-based enumeration with
   two to six values. K02, K06, K08, and K09 write the enumerations without a
   base type. Affected: `DataLocationKind`, `Origin`, `CaptureMode`,
   `SidecarParseError`, `HotkeyRegistrationStatus`, and the private
   `SettingsKey` in `Settings.cpp`. `Origin.h` and `CaptureMode.h` therefore
   include `<cstdint>` besides the enumeration.
4. **Qt Test data functions carry a named suppression.** Qt Test finds a data
   function by the suffix `_data`, which `readability-identifier-naming`
   rejects. Each of the 11 data-function declarations is preceded by
   `// NOLINTNEXTLINE(readability-identifier-naming): Qt Test requires the _data suffix`,
   the form that `STYLE-cpp.md` permits (named check, reason on the same line).
   Later tranches will need the same line for every data-driven test; the
   owner may prefer a `.clang-tidy` option instead, which would need a
   `STYLE-cpp.md` change.
5. **Settings keys and identifiers for review.** The tranche plan asks that
   new identifiers be listed for review; see "Identifiers added". The six
   settings keys that the PRD does not name were approved in S02 and are now
   listed in `STYLE-vocabulary.md`.

## Lock item results

| Lock item | Result | Artifact |
| --- | --- | --- |
| LK-01 | Closed locally | `tst_DataLocation::resolvesPortableDataFolderBesideMarker`, `resolvesInstalledDataFolderWithoutMarker` (Windows oracle `%LOCALAPPDATA%\Eidetic`, not skipped); probes P6 and P7 |
| LK-02 | Closed locally | `rejectsRelativeExecutableDir` (working directory with marker; `.` and `bin`), `rejectsDriveRelativeExecutableDir` (A05; probe P15), `rejectsEmptyExecutableDir`, `ignoresMarkerDirectory`, `resolveCreatesNoFolder` |
| LK-03 | Closed locally | Five `static_assert` lines in `tst_DataLocation.cpp`, including the two that LK-03 names; `dataRootNamesLayoutPaths`; inspection 3 lists only `src/core/DataRoot.cpp` |
| LK-04 | Closed locally | `ingestIsOffOnMissingDataRoot`, `ingestIsOffOnEmptyDataRoot`, `unreadableIngestValueReadsAsOff` (rows `garbage`, `yes`, `1`, `on`, empty text); probe P1 fails four rows |
| LK-05 | Closed locally | `declaresExactlyTheApprovedKeys`, `everyKeyReadsItsDecidedDefault` (with `QTest::failOnWarning`); inspection 4 finds one `.value(` call, in `readCopyValue` (A01); G8 rule `settings` |
| LK-06 | Closed locally after the post-review repair (A01) | `unreadableValueWarnsAndUsesDefault` (five rows), `valueThatIsNotTextWarnsAndUsesDefault`, `getterDoesNotWriteFile`, `writeKeepsUndeclaredKeys`, `writeKeepsNewerSettingsVersion`, `writeRecordsCurrentVersion`, `writeFailureReturnsFalse`, `writeSucceedsAfterEarlierFailure`, `rejectsInvalidSetterArguments`, `failedWriteLeavesNoPendingValue`, `writeToMalformedReadOnlyFileReturnsFalse`, `writeRepairsMalformedWritableFile`; probe P13. The Task 5 code did not meet LK-06 (finding R1): a getter could write unwritten values to the file |
| LK-07 | Closed locally | `roundTripsEachShapeType` (four rows, `double` equality, byte idempotence), `keepsBlockSizeBelowFloor` |
| LK-08 | Closed locally | `readsColorAsRedGreenBlueAlpha`; probe P5 |
| LK-09 | Closed locally | `preservesUnknownTopLevelFields` (compact bytes per key, literal `[9007199254740993]` and `[9223372036854775807]`); probes P2 and P3 |
| LK-10 | Closed locally | `keepsUnsupportedShapeInPlace`, `keepsUnknownMembersOfKnownShape`, `tst_Annotation::reportsUnsupportedShapes` |
| LK-11 | Closed locally | `readsNewerSchemaAndKeepsIt`, `writesCurrentSchemaForNewCapture`; probes P4 and P8 |
| LK-12 | Closed locally | `rejectsNonJsonInput`, `rejectsNonObjectInput`, `reportsEachMissingKey` (14 rows), `reportsEachInvalidValue` (34 rows); inspection 6. Write side (A02): `refusesRecordThatParseRejects` (14 cases), `writtenSidecarParsesForEveryAcceptedRecord`; probe P16 |
| LK-13 | Closed locally | `keepsTagsAsWritten`; inspection 5 (`QJsonDocument` only in `SidecarCodec.cpp`; `QFile` and `QSaveFile` in `Settings.cpp` under A01) |
| LK-14 | Closed locally | `everyFixtureSurvivesRewrite` (directory enumeration, 8 fixtures); probe P9 |
| LK-15 | Closed locally, with a correction | `tst_CaptureId` functions named in LK-15 plus `generatesSuffixInRangeForSeveralSeeds`, `ordersSameSecondBySuffix`, `defaultIdIsNull`, `hashesEqualIdsEqually`. The second red-state repro does not fail; see "Upstream primary-source conclusions" |
| LK-16 | Closed | `parsesShiftF11`, `writesCanonicalText`, `rejectsInvalidText` (nine rows), `fromCombinationRejectsKeypadModifier`, `roundTripsEveryAcceptedRow`, `everyAcceptedCombinationRoundTrips` and `acceptsPunctuationKeys` (A03); `tst_Settings::storesHotkeyBindingWithComma`; probes P10, P12, and P17. G6: `tst_HotkeyBinding` and `tst_Settings` pass on `macos-15` (run 49252520585) |
| LK-17 | Closed | Local: G5 passes; `core_link_policy_rejects_platform_private_widgets` and `core_link_policy_rejects_platform_widgets` pass; inspection 7 finds no Win32 token; an `EIDETIC_CORE_ONLY=ON` build on Windows registers and passes the five platform tests. CI: G6 `core-macos` (run 49252520585, job 151525895705, and run 49252512682, job 151525872040) passes 21 of 21 on `macos-15`, including the seven new core tests and the five platform tests; the lines are under "CI run identifiers" |
| LK-18 | Closed locally | `keepsPreviousBindingOnConflict`, `emitsOnlyWhileWatching`, `failingModeReturnsFalseAndRecords`; each `tst_Fake*` test calls every interface function through an interface reference; probe P11 |
| LK-19 | Closed | Hashes under "Governance document hashes"; `git diff a03374c` on the two edited files shows only the Task 1 hunks |
| LK-20 | Closed in CI; merge gate waits on one rerun | Local TC passes in the working tree and in two fresh copies, and after the post-review repair in fresh copy 3; `ctest -N` lists 22 tests: the nine Tranche 1 tests, 12 new Qt Test executables, and one new link-policy test. CI: the `pull_request` run 49252520585 on `e45d01f` passes all eight required checks. In the `push` run 49252512682, the Release job failed in the "Install Qt" step, before configure, and the other seven passed; pull request #3 stays `BLOCKED` until that job is rerun and passes (see "CI run identifiers") |
| LK-21 | Closed for Tasks 1 to 11 and the post-review repair | The two command logs beside this report |

## Files written

Governance (Task 1): `STYLE-vocabulary.md` (new final section "Settings
keys", `date-updated`); `STYLE-cpp.md` (S04 wording, `date-updated`).

Core (Tasks 2 to 8): `src/core/Annotation.cpp`, `Annotation.h`,
`CaptureId.cpp`, `CaptureId.h`, `CaptureMode.h`, `CaptureRecord.h`,
`DataLocation.cpp`, `DataLocation.h`, `DataRoot.cpp`, `DataRoot.h`,
`HotkeyBinding.cpp`, `HotkeyBinding.h`, `Origin.h`, `Settings.cpp`,
`Settings.h`, `Shape.h`, `SidecarCodec.cpp`, `SidecarCodec.h`,
`UtcTimestamp.cpp`, `UtcTimestamp.h`; `src/core/CMakeLists.txt`.

Platform (Tasks 9 and 10): `src/platform/` `ClipboardWatcher`,
`HotkeyService`, `ScreenGrabber`, `ShellServices`, and `WindowEnumerator`
(header and source each); `src/platform/CMakeLists.txt`; `src/platform/fake/`
`FakeClipboardWatcher`, `FakeHotkeyService`, `FakeScreenGrabber`,
`FakeShellServices`, and `FakeWindowEnumerator` (header and source each) and
`CMakeLists.txt`; `src/CMakeLists.txt`.

Tests: `tests/core/tst_Annotation.cpp`, `tst_CaptureId.cpp`,
`tst_DataLocation.cpp`, `tst_HotkeyBinding.cpp`, `tst_Settings.cpp`,
`tst_SidecarCodec.cpp`, `tst_UtcTimestamp.cpp`, `tests/core/CMakeLists.txt`;
`tests/platform/` five `tst_Fake*.cpp` files and `CMakeLists.txt`;
`tests/CMakeLists.txt`; `tests/checks/CMakeLists.txt` (one test);
`tests/checks/fixtures/cmake-link/rejects-platform-private-widgets/`
(`CMakeLists.txt`, `stub.cpp`).

Fixtures: `tests/fixtures/sidecars/` `schema1-arrow.json`,
`schema1-rectangle.json`, `schema1-highlight.json`, `schema1-pixelate.json`,
`schema1-clipboard.json`, `schema1-recovered.json`,
`schema1-unknown-fields.json`, `schema2-newer.json`, and `malformed/`
`empty.json`, `truncated.json`, `not-an-object.json`.

The post-review repair changed 15 of the files above; "Post-review revision
(2026-12-14)" lists them. It added no file to the repository.

Other: the root `CMakeLists.txt` (comment on `EIDETIC_CORE_ONLY` only);
`README.md` (description paragraph only); this report and its two command
logs; and, after the owner ratified A01 to A05, the tasking file (the new
section "Amendments ratified during execution (2026-12-14)" and one pointer
to it in each superseded passage).

Unchanged, as required: `tools/`, `cmake/`, `.github/`, `.clang-format`,
`.clang-tidy`, `src/platform/win/`, `src/main.cpp`, `Docs/`, and the other 10
governance documents.

## Governance document hashes

SHA-256 at tranche end, all equal to the start values in the tasking file:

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
| `Docs/eidetic-features.md` | `42b2363e12af5b75687d7cad59443693f6aa4c5725bb4e2f702f7cc78152cc03` |

The two edited files, before Task 1 (equal to the tasking file) and after:

| File | Before | After |
| --- | --- | --- |
| `STYLE-vocabulary.md` | `6e90a0a480ef73408123b2208379f91ff5ef53ebc4ad0e22e35352fd26c33949` | `874a9e69338a8139d115c50b4e69b6773cb66b8aad5af336b44f247785c227ee` |
| `STYLE-cpp.md` | `79dcf0e2c725b91c1ce12cfd0f7126f3e2142445dad09e17d9c02670c5425fed` | `f429233062ed800a7a6a0ad0ba002a4033219a4ba55c10599e1f0774bc46b1ea` |

`git diff a03374c -- STYLE-vocabulary.md STYLE-cpp.md` shows four hunks: the
two `date-updated` lines (`2026-12-13T20:12:46`), the line "and the target
`eidetic_platform` only", and the appended section "Settings keys" (31 lines).
The proscribed-term search over the new section matched only "capture" (the
canonical noun and verb, proscribed only as an alternate for ingest) and
"key" (in "settings key" and "key combination", proscribed only as an
alternate for capture ID).

## Upstream primary-source conclusions

The agent read the files below from `qt/qtbase` at tag `v6.12.1` (tag object
`7ab0efbe11ba1c3cb6fb28d22742042d71b7c728`, confirmed) with read-only
`gh api`. "Verified" means read in the source; "probed" means also observed in
a program built against the local Qt 6.12.1.

- `qstandardpaths_win.cpp` (read in full): **confirmed.** `writableSpecialFolderId`
  maps `GenericDataLocation` to `FOLDERID_LocalAppData` for medium and high
  integrity, and to `FOLDERID_LocalAppDataLow` for low integrity; the result
  has `/` separators; generic locations append no organization or application
  name; test mode appends `/qttest`. `SHGetKnownFolderPath` is called with
  `KF_FLAG_DONT_VERIFY`, so `writableLocation` creates no folder (verified).
  The stop condition did not trigger.
- `qsettings.cpp`, `qsettings_p.h`: **confirmed, with one nuance and one
  added finding.** `QSettingsPrivate::setStatus` would accept `NoError`, but no
  call passes `NoError`, so a status stays at its first error (verified).
  `QConfFile::isWritable` fails for a directory at the file path, which gives
  `AccessError` (verified; `writeFailureReturnsFalse`). `variantToString`
  writes `bool`, `int`, and `QString` with `QVariant::toString` and a
  `QDateTime` as `@DateTime(...)` (verified). Values containing `,` are
  written in quotes, and an unquoted comma list reads back as a
  `QStringList` (verified; `valueThatIsNotTextWarnsAndUsesDefault`). On
  Windows the INI writer uses CRLF line endings. Added finding: QSettings
  objects that name the same file share one cached `QConfFile`. After a failed
  write to a file that existed with content, the pending keys stay in that
  cache entry, and a later successful write through any QSettings object on
  the same file writes them too. A new or empty file's entry is deleted
  instead (`~QConfFileSettingsPrivate`). Post-review correction: the
  consequence is wider than this paragraph first stated. Every new
  `QSettings` object syncs at construction (`initAccess`, line 919), and `get`
  reads `addedKeys` first (lines 1217 to 1220), so a getter returned the
  unwritten value at once and its construction retried the write (finding
  R1, amendment A01). `QConfFile::isWritable` creates the folder of a missing
  file (lines 134 to 139), so a setter created the data root (open decision
  O1).
- Post-review reading at `v6.12.1`: `qsavefile.cpp` (`QSaveFile::open`
  refuses an existing file without the `WriteUser` permission, which the
  read-only attribute removes on Windows; verified and exercised by
  `failedWriteLeavesNoPendingValue`); `qfilesystementry.cpp`
  (`QFileSystemEntry::isRelative` and `isAbsolute` on Windows, lines 218 to
  236; verified); `qfilesystemengine_win.cpp`
  (`QFileSystemEngine::absoluteName`, lines 980 to 1008, resolves a path that
  is neither relative nor absolute through the system and writes an uppercase
  drive letter; verified and exercised by
  `rejectsDriveRelativeExecutableDir`). Observed only, not read in source:
  `QKeySequence` writes the portable text of a key value between the named
  keys as `??`, and Qt JSON writes a coordinate that is not finite as a value
  that `parse` rejects at `shapes[0].from` and `shapes[0].to`.
- `qmetatype.cpp`, `convertToBool`: **confirmed** (probe P1 shows the
  consequence).
- `qjsonparser.cpp`, `qjsonwriter.cpp`, `qjsonobject.cpp`, `qjsonvalue.cpp`,
  `qjsondocument.cpp`: **confirmed** (K13), with one precision. `parseNumber`
  makes any number with an integral value that fits in `qint64` an integer,
  including `1.0` and `1e2`; `QJsonValue(double)` does the same
  (`doubleValueHelper`). The codec therefore writes a whole coordinate such as
  `8.0` as `8`, and validates integral fields by value, so `1920.0` is a valid
  width. The UTF-8 byte order mark removal and the nesting limit of 1,024 are
  confirmed. `QJsonDocument::fromJson` reports a top-level scalar such as `5`
  as `IllegalValue`, which `SidecarCodec::parse` returns as `NotJson`.
- `qkeysequence.cpp`: **confirmed, with the K04 gap above.** `PortableText`
  parsing lowercases, splits chords at commas, returns `Qt::Key_unknown` for an
  unknown name, and writes modifiers in the order `Meta`, `Ctrl`, `Alt`,
  `Shift` (verified; probed for every LK-16 row). By reading the Apple-only
  substring branch for each LK-16 row, the agent infers that no row's result
  differs on macOS. G6 in Task 12 is the direct check.
- `qcolor.cpp`: **confirmed:** eight-digit text is `#AARRGGBB` (probe P5).
- `qdatetime.cpp`: **confirmed, with two corrections to the tasking text.**
  (a) LK-15's second red-state repro: on Qt 6.12.1, the unquoted format
  `yyyyMMddTHHmmssZ` writes the same text as the quoted format, because `T` and
  `Z` are not format letters (probed: both give `20261212T000324Z`). That repro
  therefore does not fail; the tasking text had marked it "not checked against
  Qt". The quoted form is used. (b) `fromString` with `Qt::ISODateWithMs`
  accepts `24:00:00.000Z` as the next day's midnight. That text matches the
  K05a pattern, so `parseUtcTimestamp` accepts it and the value is rewritten
  as `00:00:00.000Z` of the next day (probed). After the review, amendment
  A04 rejects it (finding R5).

## Red-state demonstrations

Probes P1 to P11 are those of the tasking file; P12 covers decision 1. Each
probe applied one temporary edit, rebuilt the Debug test, ran the named
functions, restored the file, compared its SHA-256 with the value before the
probe, rebuilt, and ran the functions again. Every restored file's SHA-256
equals its value before the probe, and every function passed again.

| Probe | Edit | Failing output line |
| --- | --- | --- |
| P1 | `parseBoolean` returns `QVariant(text).toBool()` | `unreadableIngestValueReadsAsOff(garbage) '!settings.isIngestEnabled()' returned FALSE.` (also rows `yes`, `1`, `on`) |
| P2 | `serialize` starts from an empty object | `preservesUnknownTopLevelFields() 'after.contains(key)' returned FALSE. (futureBool)` |
| P3 | each unknown number copied as `QJsonValue(toDouble())` | `preservesUnknownTopLevelFields() Compared values are not the same` |
| P4 | `serialize` writes `currentSchema` | `readsNewerSchemaAndKeepsIt() 'written.contains("\"schema\": 2")' returned FALSE.` |
| P5 | `readColor` uses `QColor::fromString` | `readsColorAsRedGreenBlueAlpha() Compared values are not the same` |
| P6 | marker tested with `exists()` | `ignoresMarkerDirectory() Compared values are not the same` |
| P7 | `AppDataLocation` | `resolvesInstalledDataFolderWithoutMarker() Compared values are not the same` |
| P8 | `parse` rejects schemas above 1 | `readsNewerSchemaAndKeepsIt() the newer-schema fixture was rejected at schema`; `everyFixtureSurvivesRewrite() schema2-newer.json was rejected at schema` |
| P9 | temporary `schema1-probe.json` with `probeField`; `serialize` drops `probeField` | `everyFixtureSurvivesRewrite() 'after.contains(key)' returned FALSE. (probeField)` |
| P10 | `isModifierKey` returns `false` | `rejectsInvalidText(Ctrl+Alt) '!HotkeyBinding::parse(text).has_value()' returned FALSE.` (also row `Shift`) |
| P11 | the fake replaces the binding on every result | `keepsPreviousBindingOnConflict() Compared values are not the same` |
| P12 | the whitespace-only check removed from `parse` | `rejectsInvalidText(spaces) '!HotkeyBinding::parse(text).has_value()' returned FALSE.` |
| P13 | the Task 5 `Settings.cpp` and `Settings.h` restored | `failedWriteLeavesNoPendingValue() '!settings.isIngestEnabled()' returned FALSE.`; `writeToMalformedReadOnlyFileReturnsFalse() '!settings.isIngestEnabled()' returned FALSE.`; `writeFailureReturnsFalse()` and `writeSucceedsAfterEarlierFailure()`: `Not all expected messages were received` (the Task 5 code logs no write failure) |
| P14 | the Task 2 `UtcTimestamp.cpp` restored | `rejectsOtherIsoForms(hour 24) '!parseUtcTimestamp(text).has_value()' returned FALSE.` |
| P15 | the Task 4 `DataLocation.cpp` restored | `rejectsDriveRelativeExecutableDir() '!DataLocation::resolve(dir).has_value()' returned FALSE. (C:bin)` |
| P16 | `serialize` ignores the result of its `parse` check (`if (false && !check.isOk())`) | `refusesRecordThatParseRejects() '!result.isOk()' returned FALSE. (null id)` |
| P17 | `fromCombination` without `hasStableText` (the code before A03; not a temporary edit) | `everyAcceptedCombinationRoundTrips() 'failures.isEmpty()' returned FALSE. (0x61 as "A"; ...; 0x100000c as "??"; ...)` |

P13 to P16 ran after the review in the Debug build directory. Before each,
the agent saved the repaired files and their SHA-256 values; after each, it
restored the repaired files and `sha256sum -c` reported `OK` for every file.
P13 to P15 restored the Task 1 to 11 files from a copy taken before the
repair.
The probe fixture `schema1-probe.json` was deleted after P9. P10 differs in
form from the tasking text ("remove the modifier-key rejection"): removing the
call leaves `isModifierKey` unreferenced, which MSVC reports as warning C4505
and the build treats as an error, so the probe neutralized the function body
instead. The SHA-256 values are in the command log.

## Task 11 inspections

1. TC and `ctest -N`: see "Task 11 transcript".
2. Probes: see "Red-state demonstrations".
3. `git grep --untracked -n -E "settings\.ini|index\.sqlite|layout-version|cache/thumbnails" -- src`:
   four lines, all in `src/core/DataRoot.cpp` (lines 29, 39, 44, 59). The
   first run also listed comments in `DataRoot.h` and `Settings.h`; the agent
   reworded those comments (`Settings.h` now names
   `DataRoot::settingsFilePath()`). `--untracked` is needed because the new
   files are not committed.
4. `git grep --untracked -n -F ".value(" -- src/core/Settings.cpp`: one line,
   110, in `readStoredText`. After the repair (A01): one line, 163, in
   `readCopyValue`.
5. `git grep --untracked -n -E "QJsonDocument|QFile|QSaveFile" -- src`: three
   `QJsonDocument` lines in `src/core/SidecarCodec.cpp`, and two lines in
   `src/core/DataLocation.cpp` that the pattern matches through `QFileInfo`
   (the include and the K01 marker test). `QFileInfo` reads file metadata
   only. The word-bounded search `\bQFile\b|QSaveFile` finds no line. After
   the repair, `git grep --untracked -n -E "\bQFile\b|QSaveFile|QJsonDocument" -- src`
   lists the three `QJsonDocument` lines in `src/core/SidecarCodec.cpp` and,
   under A01, `src/core/Settings.cpp` lines 9 and 16 (includes), 137 and 150
   (`QFile` in `readFileBytes` and `writeFileBytes`), and 331 (`QSaveFile` in
   `writeStoredText`), plus one comment line in `src/core/Settings.h`. No
   other file in `src/` uses `QJsonDocument`, `QFile`, or `QSaveFile`.
6. `migrateForward` in `SidecarCodec.cpp`: one `case` label, `case 1:`, and a
   `default:` label that holds only `Q_ASSERT(schema > SidecarCodec::currentSchema)`.
   Removing `default:` makes clang-tidy report
   `bugprone-switch-missing-default-case` (observed), so the label stays, with
   a comment naming the check.
7. `git grep --untracked -n -E "HWND|UINT|DWORD|windows\.h|Q_OS_WIN" -- src/core src/platform tests/core tests/platform`:
   no match.
8. Hashes and diff: see "Governance document hashes".

## Task 11 transcript

Each fresh tree was a `robocopy /E` copy of the working tree, excluding
`build`, `.venv`, `.git`, and `__pycache__`, in the agent's scratchpad. Each
README section ran in a new `powershell.exe -NoProfile -ExecutionPolicy
Bypass` process, which printed `VCINSTALLDIR=[] VIRTUAL_ENV=[]
CMAKE_PREFIX_PATH=[]` at its start.

Run 1 (copy taken before the inspection-driven comment edits and the
`default:` decision):

| Command | Exit | Relevant output |
| --- | --- | --- |
| `python -m venv .venv` | 0 | |
| `pip install -r tools/requirements.txt` | 0 | `aqtinstall-3.3.1.dev180`, `clang-format-23.1.5`, `clang-tidy-23.1.6`, `cmake-4.5.1`, `ninja-1.13.2` |
| `aqt install-qt windows desktop 6.12.1 win64_msvc2022_64 --outputdir C:\Qt` | 0 | `Finished installation` |
| Debug configure, build, `ctest` | 0, 0, 0 | `100% tests passed out of 22` |
| Release configure, build, `ctest` | 0, 0, 0 | `100% tests passed out of 22` |
| `unittest` self-tests | 0 | `Ran 33 tests`, `OK` |
| `format_check.py` | 0 | `format-check: 56 files checked` |
| `tidy_check.py` | 0 | `tidy-check: 33 translation units checked` |
| `platform_leak_check.py` | 0 | `platform-leak-check: 56 files checked, no violation` |
| `ownership_check.py` | 0 | `ownership-check: 43 files checked, no violation` |
| `governance_check.py` | 0 | `governance-check: 12 documents present` |

Run 2 (copy of the final source tree, taken after the last source edit at
2026-12-13T21:01 local time): every command exited 0, with the same output
as run 1. Setup installed the same five pinned tools and Qt 6.12.1. Debug and
Release `ctest` each passed 22 of 22. The six check commands reported the
same file and translation-unit counts as run 1.

Run 3 (post-review; copy of the repaired source tree on 2026-12-14, taken
the same way, run by `powershell.exe -NoProfile -ExecutionPolicy Bypass -File`
on a script in the agent's scratchpad, which printed `VCINSTALLDIR=[]
VIRTUAL_ENV=[] CMAKE_PREFIX_PATH=[]` at its start): `python -m venv .venv`
and `pip install -r tools/requirements.txt` exited 0. Run 3 did not run
`aqt install-qt`; it used the Qt 6.12.1 that runs 1 and 2 installed at
`C:\Qt\6.12.1\msvc2022_64`. Debug and Release configure, build, and `ctest`
exited 0, each with `100% tests passed out of 22`. The `unittest` self-tests
(`Ran 33 tests`, `OK`), `format_check.py` (56 files), `tidy_check.py` (33
translation units), `platform_leak_check.py` (56 files, no violation),
`ownership_check.py` (43 files, no violation), and `governance_check.py` (12
documents) exited 0.

`ctest -N` (Debug) lists 22 tests: `eidetic_placeholder_exits_zero`,
`tst_BuildVersion`, `tst_CaptureId`, `tst_UtcTimestamp`, `tst_HotkeyBinding`,
`tst_DataLocation`, `tst_Settings`, `tst_Annotation`, `tst_SidecarCodec`,
`tst_FakeClipboardWatcher`, `tst_FakeHotkeyService`, `tst_FakeScreenGrabber`,
`tst_FakeShellServices`, `tst_FakeWindowEnumerator`, and the eight link-policy
tests, including `core_link_policy_rejects_platform_private_widgets`. Every
Tranche 1 test remains.

Qt Test totals per executable (Debug; counts include `initTestCase` and
`cleanupTestCase`; no test skipped): `tst_CaptureId` 24, `tst_UtcTimestamp`
14, `tst_HotkeyBinding` 26, `tst_DataLocation` 11, `tst_Settings` 26,
`tst_Annotation` 6, `tst_SidecarCodec` 68, `tst_FakeClipboardWatcher` 5,
`tst_FakeHotkeyService` 6, `tst_FakeScreenGrabber` 5, `tst_FakeShellServices`
5, `tst_FakeWindowEnumerator` 4. After the repair (Debug, no test skipped):
`tst_UtcTimestamp` 15, `tst_HotkeyBinding` 28, `tst_DataLocation` 12,
`tst_Settings` 30, and `tst_SidecarCodec` 70; the other totals are
unchanged. Qt Test writes nothing to a console on this
machine, so these totals come from `-o <file>,txt`.

Supporting check for LK-17 and LK-20: the working tree configured with
`EIDETIC_CORE_ONLY=ON` (Ninja, MSVC, Release) builds and passes 21 tests: the
eight core Qt Test executables, the five platform tests, and the eight
link-policy tests. This shows that the platform tests are registered outside
the Windows block. It is not G6: it uses MSVC, not AppleClang, on Windows.

G6 (`core-macos`) was not run locally, because the development machine runs
Windows only.

## Task 12 commands

The project owner runs these from `d:\Research\Eidetic`. The first command
creates the branch that the tasking file assumed, and moves the uncommitted
changes onto it unchanged.

```powershell
git switch -c feature/tranche-02-core-domain-types
git add -A
git status --short
git commit -m "Add core domain types, settings, data location, and sidecar codec" -m "Tranche 2 of amber-lattice-recall: CaptureId, UTC timestamps, HotkeyBinding, shape types, Annotation, CaptureRecord, DataLocation and DataRoot, Settings, SidecarCodec with schema 1 fixtures, and the platform interfaces with test fakes. eidetic_platform becomes a STATIC library (S04)."
git push -u origin feature/tranche-02-core-domain-types
gh pr create --repo brendenalkire/eidetic --base main --head feature/tranche-02-core-domain-types --title "Add core domain types, settings, data location, and sidecar codec" --body "Tranche 2 (Core domain types and persistence contracts). The completion report lists the lock-item artifacts and the decisions for review."
```

`.git/info/exclude` excludes `/.workflow-docs/`, so `git add -A` does not add
the Tranche 2 tasking file, this report, or its two command logs. To include
them, add them by name with `git add -f`, as was done for the Tranche 1
documents.

After the run, the agent runs read-only `gh pr checks <number> --repo
brendenalkire/eidetic`, `gh run view <run-id> --repo brendenalkire/eidetic`,
and `gh run view <run-id> --repo brendenalkire/eidetic --log --job
<core-macos-job-id>`, and records here the run identifier and the G6 lines
for the seven new core tests and the five platform tests. If a job fails, the
agent changes only files in this tranche's scope and reruns TC.

## CI run identifiers

The project owner performed Task 12 on 2026-12-14: commit
`e45d01f7c73c0488c2f0d1cebb5242cab080d58b` on
`feature/tranche-02-core-domain-types` (81 files, including the four
Tranche 2 workflow documents), and
[pull request #3](https://github.com/brendenalkire/eidetic/pull/3) against
`main`. The push
and the pull request each started a run of workflow `CI` on that commit.
The agent read both with `gh pr checks`, `gh run view`, and `gh api` GET
calls only.

| Run | Event | Result |
| --- | --- | --- |
| [49252520585](https://github.com/brendenalkire/eidetic/actions/runs/49252520585) | `pull_request` | All eight required checks pass |
| [49252512682](https://github.com/brendenalkire/eidetic/actions/runs/49252512682) | `push` | Seven pass; `G1 G2 build-test-windows (release)` fails in setup |

Jobs of run 49252520585, all `success`: `G1 G2 build-test-windows (debug)`
151525895976, `G1 G2 build-test-windows (release)` 151525895792,
`G3 clang-format` 151525895610, `G4 clang-tidy` 151525895269,
`G5 platform-leak-check` 151525895609, `G6 core-macos` 151525895705,
`G7 governance-check` 151525895814, `G8 ownership-check` 151525895905.

Failure in run 49252512682, job 151525872022: the step "Install Qt" ran
`aqt install-qt windows desktop 6.12.1 win64_msvc2022_64` (aqtinstall
`v3.3.1.dev180`, the Tranche 1 amendment A01 pin), and `py7zr` raised
`OSError: [Errno 22] Invalid argument` while it wrote an extracted file; aqt
exited 1 after 1 min 29 s. No CMake, build, or test step ran. The same job
on the same commit passed in run 49252520585, and the Debug job, which runs
the same install step, passed in both runs. The agent reads the failure as a
transient runner or extraction fault, not a defect of this tranche, and
changed no file for it; `.github/` and `tools/` are out of scope. Branch
protection on `main` requires the eight check names, with no required
review, so pull request #3 reports `mergeStateStatus: BLOCKED` while this
failed check stands. The project owner reruns the failed job (GitHub
"Re-run failed jobs", or `gh run rerun 49252512682 --failed --repo
brendenalkire/eidetic`), which no agent may do (LK-21). If the rerun fails
the same way, the install step becomes a finding for the tranche that owns
`.github/` and `tools/requirements.txt`.

G6 lines (run 49252520585, job 151525895705, `ctest --preset macos-core`
on `macos-15`):

```text
 2/21 Test  #2: tst_CaptureId .......................................   Passed    0.02 sec
 3/21 Test  #3: tst_UtcTimestamp ....................................   Passed    0.02 sec
 4/21 Test  #4: tst_HotkeyBinding ...................................   Passed    0.13 sec
 5/21 Test  #5: tst_DataLocation ....................................   Passed    0.02 sec
 6/21 Test  #6: tst_Settings ........................................   Passed    0.09 sec
 7/21 Test  #7: tst_Annotation ......................................   Passed    0.02 sec
 8/21 Test  #8: tst_SidecarCodec ....................................   Passed    0.03 sec
 9/21 Test  #9: tst_FakeClipboardWatcher ............................   Passed    0.02 sec
10/21 Test #10: tst_FakeHotkeyService ...............................   Passed    0.02 sec
11/21 Test #11: tst_FakeScreenGrabber ...............................   Passed    0.02 sec
12/21 Test #12: tst_FakeShellServices ...............................   Passed    0.04 sec
13/21 Test #13: tst_FakeWindowEnumerator ............................   Passed    0.02 sec
20/21 Test #20: core_link_policy_rejects_platform_private_widgets ...   Passed    0.35 sec
100% tests passed out of 21
```

The other nine of the 21 tests (`tst_BuildVersion` and seven Tranche 1
link-policy tests, with `core_link_policy_rejects_platform_widgets` among
them) also passed. The 21 tests are the count that the local
`EIDETIC_CORE_ONLY=ON` build registered (Task 11 transcript). The `G6
core-macos` job of run 49252512682 (151525872040) also passed.

## Additions and deviations beyond the tasking text

- Decisions 1 to 4 above (whitespace-only binding text, key value zero,
  one-byte enumeration base types, `_data` suppressions).
- `parseUtcTimestamp` checks the form with
  `QRegularExpression::anchoredPattern` and `[0-9]` instead of the literal
  `^\d...$`. A trailing `$` also matches before a final line feed in PCRE2; the
  test row "final line feed" covers it.
- In the Task 7 code, `SidecarCodec::serialize` also asserted that a capture
  with origin `clipboard` has no capture mode, because `parse` rejects such a
  sidecar. Amendment A02 replaces every assertion in `serialize` with the
  `parse` check of its output.
- `Settings` reads the stored value as text only when QSettings decodes it as
  a `QString`. Any other decoded type, for example the `QStringList` of an
  unquoted comma list, is unreadable under the K03 policy. The warning then
  says "holds a value that is not text".
- `Settings` reads the stored `settings/version` for a write through the same
  read helper, so `.value(` occurs once in `Settings.cpp`.
- The test `everyKeyReadsItsDecidedDefault` and two others call
  `QTest::failOnWarning`, so a warning on a readable value fails the test.
- Tests beyond the named artifacts: `tst_CaptureId`
  `generatesSuffixInRangeForSeveralSeeds`, `ordersSameSecondBySuffix`,
  `defaultIdIsNull`, `hashesEqualIdsEqually`; `tst_UtcTimestamp`
  `formatsWholeSecondWithZeroMilliseconds`; `tst_HotkeyBinding`
  `fromCombinationRejectsGroupSwitchModifier`,
  `fromCombinationRejectsEveryModifierKey`, `fromCombinationRejectsMissingKey`,
  `fromCombinationAcceptsKeyWithoutModifier`; `tst_DataLocation`
  `comparesDataRootsByValue`; `tst_Settings` `readsBooleanTextCaseInsensitively`,
  `valueThatIsNotTextWarnsAndUsesDefault`, `rejectsInvalidSetterArguments`;
  `tst_Annotation` `keepsDrawingOrder`; `tst_SidecarCodec`
  `writesContentHashInLowercase`; and extra rows in `rejectsNonCanonicalIds`,
  `rejectsOtherIsoForms`, and `reportsEachInvalidValue`.
- The new link-policy fixture is rejected through `LINK_LIBRARIES`, as
  intended. CMake also records the `PRIVATE` link of a `STATIC` target as
  `$<LINK_ONLY:Qt6::Widgets>` in `INTERFACE_LINK_LIBRARIES`, which
  `eidetic_assert_core_link_set` unwraps and also rejects. The fixture
  therefore guards the private-link shape, but it would also pass against a
  check that read only `INTERFACE_LINK_LIBRARIES`. `cmake/` is out of scope,
  so the agent changed nothing.
- `FakeHotkeyService` keeps the result given to `setNextResult` for every
  later attempt until it is changed. `FakeShellServices::isStartAtLoginEnabled`
  reports the last successful `setStartAtLogin` value, and `false` in failing
  mode.
- The `schema1-clipboard.json` content hash uses uppercase digits, so the
  fixture set covers reading either case and writing lowercase.
- Post-review: amendments A01 to A05 and the repairs for findings R4 and R8,
  as described under "Post-review revision (2026-12-14)". The tests added
  after the review are `tst_Settings` `failedWriteLeavesNoPendingValue`,
  `writeToMalformedReadOnlyFileReturnsFalse`,
  `writeRepairsMalformedWritableFile`, and `storesHotkeyBindingWithComma`;
  `tst_SidecarCodec` `refusesRecordThatParseRejects` and
  `writtenSidecarParsesForEveryAcceptedRecord`; `tst_HotkeyBinding`
  `everyAcceptedCombinationRoundTrips` and `acceptsPunctuationKeys`;
  `tst_DataLocation` `rejectsDriveRelativeExecutableDir`; and the
  `tst_UtcTimestamp` row `hour 24`. The tests of `tst_SidecarCodec` call
  `serialize` through the helper `serializedJson`, which records a test
  failure when `serialize` refuses a record.

## Identifiers added

- Types: `CaptureId`, `Origin`, `CaptureMode`, `ArrowShape`,
  `RectangleShape`, `HighlightShape`, `PixelateShape`, `UnsupportedShape`,
  `Shape`, `Annotation`, `CaptureRecord`, `HotkeyBinding`, `DataLocation`,
  `DataLocationKind`, `DataRoot`, `Settings`, `SidecarCodec`,
  `SidecarParseError`, `PreservedFields`, `ParsedSidecar`, `ParseResult`,
  `SerializeResult` (A02);
  platform `HotkeyService`, `HotkeyRegistrationStatus`,
  `HotkeyRegistrationResult`, `ScreenGrabber`, `ScreenInfo`, `FrozenFrame`,
  `WindowEnumerator`, `WindowDescription`, `ClipboardWatcher`,
  `ClipboardChange`, `ShellServices`; fakes `FakeHotkeyService`,
  `FakeScreenGrabber`, `FakeWindowEnumerator`, `FakeClipboardWatcher`,
  `FakeShellServices`, `FakeShellServices::StartAtLoginCall`.
- Free functions: `formatUtcTimestamp`, `parseUtcTimestamp`,
  `qHash(const CaptureId &, size_t)`.
- Private to `Settings.cpp`: `SettingsKey`, `KeyDeclaration`, `keyTable`,
  `readStoredText`, `readValue`, `writeStoredText`, `versionTextForWrite`;
  after the repair also `trueText`, `falseText`, `readCopyName`,
  `stagedCopyName`, `checkCopyName`, `keyName`, `copyPath`, `readFileBytes`,
  `writeFileBytes`, `readCopyValue`, `storedTextOf`, and `updatedFileText`.
  Private to `SidecarCodec.cpp`: `migrateForward`, `ShapeMembers`, and the
  readers `readArrow`, `readRectangle`, `readHighlight`, `readPixelate`;
  after the repair also `invalidColorPath`, and the constant
  `contentHashBytes` is removed. Private to `DataLocation.cpp` after the
  repair: `isFullyQualified`. Private to `HotkeyBinding.cpp` after the repair:
  `hasStableText`.
- Logging categories: `lcSettings` (`eidetic.core.settings`) and
  `lcDataLocation` (`eidetic.core.datalocation`).
- Targets: `eidetic_platform` (now `STATIC`) and `eidetic_platform_fake`.
- Settings keys: the 10 keys of K03, as listed in `STYLE-vocabulary.md`.
- Fixture names: those under "Files written". CTest names: the 12 Qt Test
  executables and `core_link_policy_rejects_platform_private_widgets`.

## Residual risks

Two risks of the first version of this report are closed by the repair:
"Pending keys after a failed settings write" (finding R1, A01) and
"`24:00:00.000Z` accepted" (finding R5, A04).

- **Data root created by a setter.** Open decision O1.
- **Settings file operations.** Each getter that finds a non-empty settings
  file copies it into a new folder under `QDir::tempPath()`, and each setter
  writes two copies there. The settings file is a few hundred bytes, and
  settings are read at startup and in dialogs, so the cost is small. When the
  temporary folder cannot be written, a getter warns and returns the table
  default, and a setter returns `false`. A setter waits in
  `QLockFile::lock()` while another live process holds `settings.ini.lock`;
  `QSettings` waited on the same lock before the repair.
- **`SidecarCodec::serialize` parses its own output.** Each sidecar write
  costs one more parse. Sidecars are written on capture and on each edit of
  tags, pin, note, or annotation, so the cost is small.
- **QSettings key case.** INI keys are case-insensitive, so a hand-edited
  `Ingest/Enabled=true` is read as `ingest/enabled`. This matches Qt's
  documented behavior and turns ingest on only for the text `true`.
- **macOS.** G6 passed on `macos-15` (run 49252520585), so `tst_HotkeyBinding`
  exercises the Apple key-sequence branch there. On macOS,
  `rejectsDriveRelativeExecutableDir` runs the rows `C:bin` and `C:bin/`,
  which are relative there, and not the Windows rooted-path rows. G6 runs
  `ctest` without per-function totals, so the log does not show the row
  counts on macOS; it shows only that each executable passed.
- **Inspection 5.** A later tranche that reuses inspection 5 as written will
  list `DataLocation.cpp` (`QFileInfo`) and, under A01, `Settings.cpp`.

## Manual matrix

No manual matrix row was executed, because Tranche 2 touches none. M-PORT-1
belongs to Tranche 19.

## Command log

`03-02_tranche-02--completion-report-1--command-log.txt`, beside this
report, lists every shell command that the agent ran, in order, with its
timestamp (117 commands when generated). It covers Tasks 1 to 11.
`03-02_tranche-02--completion-report-1--post-review-command-log.txt` lists,
in order, the shell commands of the review and of the repair, without
timestamps; it lists no mutating git or `gh` command. The agent ran no `git add`, `git
commit`, `git push`, `git switch`, `git checkout`, `git merge`, `git tag`,
`git rebase`, `git reset`, `gh pr create`, or `gh api` call with a method other
than `GET`. A pattern scan for those commands matched two entries, both read
as false positives: entry 2 contains `git branch -a`, which lists branches,
and entry 116 is a Python edit of this report whose replacement prose names
those commands. The other `git branch` call, `git branch --show-current`, also
lists only. The log ends before this report's last edit.
