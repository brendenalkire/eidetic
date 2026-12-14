---
date-created: 2026-12-13T14:34:39
workflow-instrument: Tranche plan
workflow-status: Approved
workflow-agent-thread-id: claude-code/49c25bd0-bbe8-4fc5-8d6d-233f1eee40d6
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
workflow-prd: .workflow-docs/202612112308_eidetic-windows-v1/01_prd.md
---

# Tranche plan: Eidetic Windows v1

## Purpose and inputs

This file breaks the parent PRD `.workflow-docs/202612112308_eidetic-windows-v1/01_prd.md`
(production `amber-lattice-recall`) into 21 tranches in dependency order.

Inputs read line by line for this plan:

- the parent PRD, including its handoff packet, primary-goal lock L01 to L41,
  settled decisions D01 to D36, derived decisions R01 to R18, uncertainties U1
  to U7, and open questions OQ1 to OQ7
- `Docs/eidetic-features.md`; on 2026-12-13 its content equals the verbatim copy
  in the PRD
- `STYLE-vocabulary.md` (repository root, ratified by D28)
- the 10 governance documents in the bundled depot
  `C:\Users\brend\.claude\skills\development-policies\references\`:
  `STYLE-architecture.md`, `STYLE-verification.md`, `STYLE-workflow-docs.md`,
  `STYLE-workflow-vocabulary.md`, `STYLE-upstream-contracts.md`,
  `STYLE-agent-handoffs.md`, `STYLE-agent-language.md`, `STYLE-writing.md`,
  `STYLE-docs.md`, and `STYLE-git.md`

The parent PRD has `workflow-status: Proposed`. The derived decisions R01 to R18
become settled only when the PRD is approved. Tasking of any tranche must not
begin until both the PRD and this tranche plan carry `workflow-status:
Approved`.

This file follows `STYLE-docs.md` and omits `---` separators between tranche
sections, although the tranche template in the planning skill shows them.
`STYLE-docs.md` is a governance document and takes precedence over the template
layout.

## Tranche index

| Tranche id | Title | Status |
| --- | --- | --- |
| 1 | Repository skeleton, governance documents, and CI gates | Proposed |
| 2 | Core domain types and persistence contracts | Proposed |
| 3 | History store and index | Proposed |
| 4 | Flattener | Proposed |
| 5 | Clipboard payload and publisher | Proposed |
| 6 | Desktop geometry and frozen frame | Proposed |
| 7 | Capture loop from the tray | Proposed |
| 8 | Global hotkey and conflict handling | Proposed |
| 9 | Window capture mode | Proposed |
| 10 | Gallery grid and one-click re-copy | Proposed |
| 11 | Gallery context menu and export | Proposed |
| 12 | Search, tags, notes, pins, and clear all | Proposed |
| 13 | Viewer display and navigation | Proposed |
| 14 | Edit mode and annotation | Proposed |
| 15 | Post-capture preview | Proposed |
| 16 | Clipboard ingest | Proposed |
| 17 | Application shell: single instance, command line, settings, first run | Proposed |
| 18 | Update check | Proposed |
| 19 | Packaging, licensing, and release workflow | Proposed |
| 20 | Website | Proposed |
| 21 | Release v1.0.0, package-manager channels, and contract freeze | Proposed |

## Dependency overview

| Tranche | Type | HITL reason | Blocked by | Lock items closed here | User stories |
| --- | --- | --- | --- | --- | --- |
| 1 | HITL | decisions: C++ style authority, Qt LTS pin, GitHub repository, MIT copyright holder | None | L41; L32 checks established | none directly |
| 2 | AFK | none | 1 | none closed; L11, L17, L31 partly established | 24, 69, 70, 79 |
| 3 | AFK | none | 2 | L09, L19, L20, L21 | 24, 25, 36, 37, 38, 39, 58, 79, 80, 81 |
| 4 | AFK | none (stop condition on cross-architecture pixel exactness) | 2 | L13 | 56 |
| 5 | HITL | paste matrix M-CB rows on physical applications; U2 | 3, 4 | L15 | 59, 78 |
| 6 | HITL | U1, R12, U4 timing on reference hardware; U6 | 2 | none closed; L04 and L06 unit parts | 12, 13, 17 |
| 7 | HITL | M-OV-1, M-DPI-1 to M-DPI-3, M-FS-1 on reference hardware; DXGI escalation | 5, 6 | L03, L04, L06, L08 | 6, 9, 10, 11, 12, 13, 17, 18, 19, 20, 64, 65, 81, 82 |
| 8 | HITL | M-HK-1, M-HK-2; U3, U5; L25 escalation | 7 | L01, L02, L25 | 1, 2, 3, 5, 64 |
| 9 | HITL | M-WIN-1 at 100% and 150% scaling | 7 | L05, L07 | 14, 15, 16 |
| 10 | AFK | none (benchmark on reference hardware) | 7 | L14a, L40 | 7, 26, 27, 30, 40, 41, 65 |
| 11 | HITL | M-DEL-1 (Recycle Bin inspection) | 10 | L14b, L14d, L14e, L14f, L23 | 28, 29, 56 |
| 12 | AFK | none | 10 | L22, L24, L39 | 30, 31, 32, 33, 34, 35, 36, 38 |
| 13 | AFK | none | 10 | L27, L29 | 34, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 65 |
| 14 | AFK | none | 4, 13 | L10, L11, L12, L14c, L38 | 48, 51, 52, 53, 54, 55, 56, 57, 58 |
| 15 | HITL | M-FOC-1 | 7, 14 | L26, L37 | 21, 22, 23 |
| 16 | HITL | R08 and U7 verification; M-ING-1 | 5, 7 | L16, L17, L18 | 61, 62, 63 |
| 17 | AFK | none | 8, 15, 16 | L28, L36 | 4, 8, 23, 37, 60, 66, 67, 68 |
| 18 | HITL | OQ3 decision; M-NET-1 with a network monitor | 17 | L30 | 71, 72 |
| 19 | HITL | D15 signing, OQ5 identity, M-PORT-1, M-PKG-1 | 18 | L31, L33 | 69, 70, 76, 77 |
| 20 | HITL | OQ6 domain; publication of the site | 19 | L35 | 73, 74, 76 |
| 21 | HITL | release publication, package-manager submission, final manual matrix | 19, 20 | L34 | 75, 76 |

## Common execution controls

Each tranche restates these controls in compressed form in its own handoff
packet. They appear here once in full so that a reviewer can check the
restatements.

### Governance documents

Every tranche, tasking document, review, audit, and delegated task derived from
this plan must read line by line, and pass forward:

1. `STYLE-architecture.md`
2. `STYLE-verification.md`
3. `STYLE-workflow-docs.md`
4. `STYLE-workflow-vocabulary.md`
5. `STYLE-upstream-contracts.md`
6. `STYLE-agent-handoffs.md`
7. `STYLE-agent-language.md`, mandatory because every tranche assigns
   responsibilities; its expansion rules for owner, wrapper, layer, boundary,
   contract, invariant, source, safe, clean, real, correct, and appropriate
   apply to every downstream document
8. `STYLE-writing.md`, including the numeral rule (spell out zero to nine)
9. `STYLE-docs.md`, including sentence-case headings and no `---` separators
10. `STYLE-git.md`, including the OneFlow model; no agent commits, branches, or
    pushes without the project owner's instruction
11. `STYLE-vocabulary.md` (ratified)
12. `STYLE-cpp.md`, once ratified (PRD OQ1)

Until Tranche 1 completes, items 1 to 10 are read from the depot path. From the
end of Tranche 1, they are read from the repository root, and the root copies
are the authority.

### Controlled vocabulary constraints

- Use the canonical terms in `STYLE-vocabulary.md`: capture, frozen frame,
  overlay, capture mode, history, gallery, tile, day group, viewer, edit mode,
  preview, shape, annotation, flatten, flattened image, redaction, redacted
  copy, sidecar, index, origin, ingest, re-copy, re-surface, last-captured time,
  prune, pin, content hash, note, original PNG, capture ID, clear all.
- Do not use: `snip`, `shot`, `item` or `entry` (for a capture or shape),
  `record` (for a capture), `library`, `archive`, `markup`, `layer` (for
  annotation), `burn`, `bake`, `blur` (for redaction), `metadata store`,
  `database` (as authoritative), `trim`, `evict`, `bump`, `star`, `favorite`,
  `toast` or `popup` or `notification` (for the preview), `source of truth`, or
  unexpanded `owner`, `wrapper`, `layer`, `boundary`, `contract`.
- "Screenshot" appears only in marketing copy, the website, and package
  descriptions.
- Prose uses the spaced term; code font marks only exact identifiers.
- A new domain term, including a new settings key or command-line flag name,
  requires the project owner's approval and an update to `STYLE-vocabulary.md`.

### Settled decisions and non-negotiables

- D01 to D36 are settled. R01 to R18 are settled once the PRD is approved.
- Non-negotiable protections: no account, telemetry, cloud storage, or network
  request other than the update check; the original PNG is never modified; the
  index is never the only record of any capture field; MIT licensing with no
  GPL code and Qt linked dynamically; no focus theft after capture.

### Authorization boundary

- Greenfield. Internal design is free within the PRD module map and the settled
  decisions.
- Forbidden: changing a settled decision without the project owner; moving a
  responsibility from its named PRD module; Win32 calls outside
  `src/platform/win/`; widgets or Win32 dependencies in `eidetic_core`; any write
  to history files outside `CaptureStore`; any flattening outside `Flattener`;
  any clipboard payload construction outside `ClipboardPayload`; any
  `QNetworkAccessManager` outside `UpdateChecker`.
- Before v1.0.0, the sidecar schema, data-folder layout, command-line flags, and
  settings keys may change, each with its version field and updated fixtures.
  From v1.0.0, changes need explicit approval, a forward migration, and a
  compatibility test.
- An internal interface between modules may change when the tasking document
  records the change and the reason.

### Common green-state gates

The labels G1 to G8 below are used in every tranche.

- G1: CMake configure and build, Debug and Release, MSVC x64, on the GitHub
  Actions Windows runner.
- G2: `ctest --output-on-failure` over all Qt Test suites, including offscreen
  widget tests (`QT_QPA_PLATFORM=offscreen` where a desktop window system is not
  needed).
- G3: `clang-format --dry-run --Werror` over `src/` and `tests/`.
- G4: `clang-tidy` with the repository configuration, zero new warnings.
- G5: `platform-leak-check`: no Win32 header outside `src/platform/win/`.
- G6: `core-macos`: `eidetic_core` and its tests build and pass on a macOS
  runner.
- G7: `governance-check`: the governance documents exist at the repository root.
- G8: `ownership-check` (proposed by TD15): source-pattern rules that reject
  named responsibility leaks. G8 supplements, and never replaces, the direct
  verification artifacts.

Every tranche also executes and records the manual matrix rows it touches
(hardware, Windows build, result) in its completion report, and keeps every
earlier lock item's verification artifact in the suite.

### Common stop conditions

Stop and escalate to the project owner when any of these holds:

- a settled decision appears wrong or conflicts with an upstream primary source
- an uncertainty U1 to U7 resolves against the design
- a responsibility would need to live in two modules
- a gate cannot stay green within one tranche
- a governance document conflicts with the PRD or this plan
- a new domain term is needed
- a paste target requires a file-reference clipboard format
- any external-facing format change after v1.0.0

## Proposed tranche-level decisions for ratification

The PRD leaves the following points open or implicit. Each one affects more
than one tranche, or a fresh tasking agent could implement two materially
different designs while claiming to follow the PRD. Each decision lists a
recommendation. Ratifying this plan ratifies the recommendations unless the
project owner amends them.

- **TD01 Foundation split.** The PRD requires one Foundation tranche first.
  This plan splits it into Tranche 1 (build system, CI gates, governance
  documents) and Tranche 2 (`DataLocation`, `Settings`, `SidecarCodec`, domain
  types, platform interfaces and fakes). Reason: Tranche 1 needs project-owner
  decisions (repository location, Qt pin, style authority); Tranche 2 is AFK.
  Both tranches belong to the Foundation family, and L31, L32, and L41 keep
  their PRD family assignment.
- **TD02 C++ style authority timing.** `STYLE-cpp.md` (OQ1) is ratified by the
  project owner before Tranche 1 is tasked, as the PRD suggests. Alternative:
  Tranche 1 drafts it as its first HITL checkpoint.
- **TD03 Prune trigger.** The PRD names `CaptureStore::prune(int cap)` but no
  caller. Recommendation: `CaptureStore` gains `setHistoryCap(int)`, fed from
  `Settings` by the composition root, and prunes inside `addImage` after a
  created result and inside `setHistoryCap` when the cap is lowered. No other
  module calls `prune` after `addImage`. Reason: `CaptureController`,
  `ClipboardIngestor`, and Save redacted copy all add captures; if each called
  `prune`, the "history never exceeds the cap" invariant would have three
  enforcement sites. The interface change is recorded in Tranche 3.
- **TD04 Layout-version writer.** The PRD lists `<data root>/layout-version`
  (R03) but names no writer. Recommendation: `CaptureStore` creates the folder
  layout and writes `layout-version` when it opens a data root. When the file
  holds a newer version than the build knows, `CaptureStore` refuses to write
  and emits `writeFailed` with that reason.
- **TD05 Pixelate block-size floor.** `Flattener` is the single enforcer of the
  10-physical-pixel floor (PRD module design). Recommendation: for a stored
  pixelate shape with a block size below 10, `Flattener::render` renders with a
  block size of 10 and logs a warning; this is the documented `Flattener`
  policy. The edit-mode block-size control reads its minimum from a `Flattener`
  constant and defines no number of its own.
- **TD06 Unknown shape types and redaction leakage.** R04 says an older
  `Flattener` does not render unknown shape types. A future redaction shape type
  would then be silently omitted when an older build copies or exports the
  capture, which leaks the content that the redaction hid. Recommendation:
  `Flattener::render` reports that the annotation contains unsupported shapes,
  and every flattened-image surface refuses to emit that capture with a
  user-visible message, except "Copy original", which emits the original as the
  user asked. This amends R04 and needs the project owner's decision before
  Tranche 4 is tasked.
- **TD07 Newer sidecar schema on write.** Story 79 requires unknown fields to
  survive a write. Recommendation: `SidecarCodec` never lowers the `schema`
  value when it rewrites a sidecar that a newer build wrote.
- **TD08 Viewer pixels.** Recommendation: the viewer's display mode shows
  `Flattener::render` output. In edit mode, the live pixelate shape displays
  pixels that `Flattener` computes. The viewer contains no block-mean code.
  Reason: a second pixelate implementation in the viewer would violate the PRD's
  "any flattening outside `Flattener`" prohibition.
- **TD09 Search semantics.** Free-text search folds case with
  `QString::toCaseFolded` (Unicode), not with SQLite `LIKE` (which folds only
  ASCII). The search escapes `%` and `_` in user text. A tag filter with several
  tags matches captures that carry every selected tag.
- **TD10 Capture completion after a disk failure.** When `CaptureStore::addImage`
  fails, `CaptureController` still publishes the image (story 20), and the
  payload still carries the origin marker format, with an empty value.
  `ClipboardIngestor` discards any payload that carries the marker format,
  whatever its value.
- **TD11 Gallery button trigger.** The gallery window hides before
  `ScreenGrabber` reads the frozen frame. Otherwise every capture triggered from
  the gallery would contain the gallery.
- **TD12 Selection area outside every monitor.** A selection across two monitors
  of different sizes can cover area that no monitor displays. Recommendation:
  the crop in `CaptureController` fills that area with opaque black. This policy
  is documented and tested. Alternatives: transparent pixels (risks the black
  paste that L15 forbids), or shrinking the selection (changes what the user
  selected).
- **TD13 Save redacted copy.** The command is enabled only when the annotation
  contains at least one pixelate shape. The redacted copy's capture mode equals
  the existing capture's capture mode.
- **TD14 Annotation persistence on undo and redo.** `ViewerWindow` calls
  `CaptureStore::setAnnotation` on every `QUndoStack::indexChanged` (push, undo,
  redo), not only on push. Otherwise the sidecar holds a state that the user
  undid.
- **TD15 `ownership-check` gate (G8).** Tranche 1 adds a CI job with
  source-pattern rules. Each rule has a planted-violation self-test. Rules:
  `QNetworkAccessManager` only in `UpdateChecker` files; `QClipboard` write calls
  (`setMimeData`, `setImage`, `setPixmap`, `setText`) only in
  `ClipboardPublisher` files; `QSettings` only in `Settings` files;
  `QStandardPaths` only in `DataLocation` files; `RegisterHotKey` only in the
  Win32 `HotkeyService` files. Tranche 3 adds the history-write rule.
- **TD16 Preview placement.** The preview appears at the bottom-right corner of
  the work area on the monitor that contains the selection's center, for 4 s.
- **TD17 Gallery re-copy key.** `Ctrl+C` on the focused tile re-copies it (story
  40). `Enter` opens the viewer. The menu key opens the context menu.
- **TD18 Website privacy and fallbacks.** The site loads no analytics,
  third-party scripts, or third-party fonts. Visitors on other platforms see the
  Windows links as secondary links with a note.

## Upstream primary sources omitted by the PRD

The PRD's "Primary upstream references" list omits the following sources, which
a tranche depends on. Each is added to the named tranche's required reading. Qt
paths are expected locations in `qtbase` at the pinned LTS tag.

- FU1 `src/gui/image/qpnghandler.cpp`, `src/gui/image/qimage.cpp`, and
  `src/gui/image/qimage_conversions.cpp`: PNG decode behavior (gamma, color
  space) and premultiplied-to-`Format_RGBA8888` conversion, which decide whether
  the content hash (R01) is stable across PNG encodings (L19). Tranches 3, 4,
  and 16.
- FU2 `src/gui/painting/qpaintengine_raster.cpp` and the draw-helper SIMD
  variants: whether antialiased stroking is bit-identical on Windows x64 and the
  macOS arm64 runner (G6 runs `Flattener` image tests). Tranche 4.
- FU3 `src/plugins/platforms/windows/qwindowswindow.cpp`: top-most, frameless,
  `Qt::WindowDoesNotAcceptFocus`, and `Qt::WA_ShowWithoutActivating` handling.
  Tranches 7 and 15.
- FU4 `src/sql/kernel/qsqldatabase.cpp` and the Qt page "Threads and the SQL
  module": a connection is used only from the thread that created it, which
  constrains the background rebuild (R05). Tranche 3.
- FU5 SQLite documentation for `PRAGMA quick_check`
  (`https://www.sqlite.org/pragma.html`) and `LIKE` case folding
  (`https://www.sqlite.org/lang_expr.html`). Tranche 3.
- FU6 `src/corelib/io/qsettings.cpp`: INI format key and value encoding.
  Tranche 2.
- FU7 `src/corelib/serialization/qjsonobject.cpp`, `qjsonvalue.cpp`, and
  `qjsondocument.cpp`: key handling and numeric precision for unknown-field
  preservation. Tranche 2.
- FU8 Microsoft Learn pages for User Interface Privilege Isolation (U3),
  `EnumWindows`, `IsIconic`, `GetWindowThreadProcessId`, `ShellExecuteW`, and
  `GetTokenInformation` (the user security identifier for R10). Tranches 8, 9,
  11, and 17.
- FU9 `src/corelib/kernel/qabstractnativeeventfilter.cpp` and the Microsoft
  Learn page on message-only windows: delivery of `WM_HOTKEY` and
  `WM_CLIPBOARDUPDATE`. Tranches 8 and 16.
- FU10 `src/gui/accessible/qaccessible.cpp` and the Qt page "Accessibility for
  QWidget applications". Tranches 10, 13, and 14.
- FU11 `src/network/kernel/qnetworkproxy_win.cpp`: whether system proxy
  configuration triggers a WPAD or PAC fetch, which would be a second network
  request (L30). Tranche 18.
- FU12 GitHub Actions documentation for hosted runners (Windows desktop session
  availability for clipboard and hotkey integration tests; macOS runner
  architecture), GitHub Pages documentation, and the
  `releases/latest/download/<asset>` redirect. Tranches 1, 5, 8, 16, and 20.
- FU13 Qt CMake manual: `qt_standard_project_setup`, `qt_add_executable`, and
  `qt_generate_deploy_app_script`. Tranches 1 and 19.
- FU14 clang-format and clang-tidy option documentation. Tranche 1.
- FU15 winget-pkgs contribution guide, Scoop Extras bucket criteria, and
  Chocolatey community package moderation rules. Tranche 21.
- FU16 Qt release and support-lifecycle page that names the current LTS
  release. Tranche 1.

Other observations from reading the depot:

- The first heading of the depot file `STYLE-writing.md` reads
  `# STYLE-docs.language.md`. Tranche 1 copies the file verbatim. Correcting it
  is the project owner's decision.
- The PRD's L41 names 10 governance documents plus `STYLE-vocabulary.md`.
  `STYLE-cpp.md` joins the `governance-check` list once ratified (OQ1).

## Preconditions that block tasking

| Precondition | Blocks tasking of | Source |
| --- | --- | --- |
| Parent PRD and this plan carry `workflow-status: Approved` | every tranche | skill rule; PRD handoff packet |
| `STYLE-cpp.md` ratified at the repository root | Tranche 1 | OQ1, TD02 |
| Qt 6 LTS release and patch version pinned by the project owner | Tranche 1 | D01, FU16 |
| Public GitHub repository created and its account or organization chosen | Tranche 1 (CI gates need it) | D17, OQ5 |
| MIT copyright-holder string for `LICENSE` supplied | Tranche 1 | D36, OQ5 |
| `qtbase` cloned at the pinned tag under `d:\Research\codebases-and-documentation\qtbase` | Tranche 2 | OQ7 |
| TD06 decided | Tranche 4 | R04 |
| Reference hardware named in `Docs/manual-matrix.md` | Tranches 6, 7, and 10 | OQ4 |
| Package identifiers and publisher name chosen | Tranche 19 | OQ5 |
| OQ3 decided | Tranche 18 | OQ3 |
| Website domain decided | Tranche 20 | OQ6 |

## Lock-item tranche map

"Establishes" means the tranche builds part of the verification artifact or the
responsible entity. "Closes" means the lock item's full verification artifact
passes at the end of that tranche.

| Lock item | Establishes | Closes |
| --- | --- | --- |
| L01 hotkey enters region selection | 7 | 8 |
| L02 hotkey conflict surfaced | none | 8 |
| L03 frozen frame | 6 | 7 |
| L04 mixed DPI and negative coordinates | 6 | 7 |
| L05 window frame bounds | none | 9 |
| L06 fullscreen monitor under cursor | 6 | 7 |
| L07 selection gestures | 7 | 9 |
| L08 every capture reaches disk and clipboard | 3 | 7 |
| L09 index loss loses nothing | 2 | 3 |
| L10 original PNG never modified | 3 | 14 |
| L11 annotation persists as editable shapes | 2 | 14 |
| L12 unbounded undo and redo | none | 14 |
| L13 redaction unrecoverable | none | 4 |
| L14a tile left-click re-copies flattened image | 5 | 10 |
| L14b context-menu Copy | 5 | 11 |
| L14c viewer `Ctrl+C` | 13 | 14 |
| L14d Save a copy | none | 11 |
| L14e Open in default viewer | none | 11 |
| L14f Copy original | 5 | 11 |
| L15 clipboard payload pastes across applications | none | 5 |
| L16 no ingest of own writes | 5 | 16 |
| L17 ingest off by default, exclusion respected | 2 | 16 |
| L18 ingest files other applications' images | none | 16 |
| L19 duplicates re-surface | none | 3 |
| L20 pinned captures survive | none | 3 |
| L21 pruning past the cap | 3 | 3 (store files); thumbnail-orphan part 10 |
| L22 clear all asks first | 3 | 12 |
| L23 single delete to Recycle Bin | 3 | 11 |
| L24 gallery responsive at 5,000 | 3, 10 | 12 |
| L25 overlay within 150 ms | 6, 7 | 8 |
| L26 no focus theft | 7 | 15 |
| L27 viewer behavior | none | 13 |
| L28 single instance and command line | none | 17 |
| L29 close hides to tray | 7, 10 | 13 |
| L30 update check is the only request | 1 (rule) | 18 |
| L31 data location honored | 2 | 19 |
| L32 platform calls behind interfaces | 1 | 1; preserved by every tranche |
| L33 licensing MIT-compatible | 1 | 19 |
| L34 distribution artifacts and channels | 19 | 21 |
| L35 website platform detection | none | 20 |
| L36 first run choices | none | 17 |
| L37 preview opens edit mode | none | 15 |
| L38 Save redacted copy | none | 14 |
| L39 search filters | 3 | 12 |
| L40 day grouping | none | 10 |
| L41 governance documents present | none | 1 |

## Supported-surface migration map

Each shared semantic below has one normalizing entity (PRD "Supported surface
matrix"). Each surface is built in exactly one tranche and receives its own
regression in that tranche.

| Semantic and normalizing entity | Surface | Tranche |
| --- | --- | --- |
| Image emitted for a capture: `Flattener::render`, then `ClipboardPayload::build` or `ExportService` | capture completion | 7 |
| | tile left-click | 10 |
| | context-menu Copy, Copy original (approved bypass), Save a copy, Open in default viewer | 11 |
| | viewer `Ctrl+C`, display mode | 13 |
| | viewer `Ctrl+C`, edit mode; Save redacted copy | 14 |
| | tile thumbnails (`ThumbnailCache` consumes `Flattener`) | 10 |
| | preview thumbnail | 15 |
| Capture trigger: `CaptureController::beginCapture(CaptureMode, TriggerSurface)` | tray menu | 7 |
| | hotkey | 8 |
| | gallery button | 10 |
| | `--capture` | 17 |
| History mutation: `CaptureStore` | capture completion | 7 |
| | ingest | 16 |
| | re-surface, prune, rebuild sidecar regeneration | 3 |
| | delete | 11 |
| | tag edit, pin toggle, note edit, clear all (gallery) | 12 |
| | tag edit (viewer) | 13 |
| | annotation save, Save redacted copy | 14 |
| Hotkey binding: `HotkeyService::registerBinding` plus `Settings` key `hotkey/binding` | default and `HotkeyDialog` | 8 |
| | settings dialog and first-run dialog | 17 |
| Data location: `DataLocation::resolve` | installed and portable (unit) | 2 |
| | installed and portable (packaged builds, M-PORT-1) | 19 |
| Ingest decision: `ClipboardIngestor` | all ingest surfaces and Eidetic's own writes | 16 |
| Tag normalization: `CaptureStore::setTags` | gallery tag editor | 12 |
| | viewer tag editor | 13 |

## Tranche 1: Repository skeleton, governance documents, and CI gates

**Type**: HITL
**Blocked by**: None — can start immediately once its preconditions hold

### Governance and required reading

- Read line by line from the depot
  `C:\Users\brend\.claude\skills\development-policies\references\`:
  `STYLE-architecture.md`, `STYLE-verification.md`, `STYLE-workflow-docs.md`,
  `STYLE-workflow-vocabulary.md`, `STYLE-upstream-contracts.md`,
  `STYLE-agent-handoffs.md`, `STYLE-agent-language.md` (mandatory; its
  expansion rules apply to all prose in this tranche's tasking),
  `STYLE-writing.md`, `STYLE-docs.md`, `STYLE-git.md`; and, at the repository
  root, `STYLE-vocabulary.md` and the ratified `STYLE-cpp.md`.
- Vocabulary: no domain identifiers are introduced except the build-version
  function; the target names `eidetic_core`, `eidetic`, and the job names in G1
  to G8 are fixed by the PRD and TD15.
- Upstream primary sources: Qt "Supported platforms"
  (`https://doc.qt.io/qt-6/supported-platforms.html`); Qt LGPL obligations
  (`https://www.qt.io/licensing/open-source-lgpl-obligations`); aqtinstall
  documentation (`https://aqtinstall.readthedocs.io/`); FU12 GitHub Actions
  hosted-runner documentation; FU13 Qt CMake manual; FU14 clang-format and
  clang-tidy option documentation; FU16 Qt release and support-lifecycle page.
- Pass forward: every tasking document, review, and delegated task from this
  tranche restates these mandates; a link to this file is not sufficient.

### Primary-goal lock

- **L41 (closes).** The work is not complete if the 10 governance documents,
  `STYLE-vocabulary.md`, and the ratified `STYLE-cpp.md` are not at the
  repository root, or if `governance-check` cannot fail.
- **L32 (establishes the checks; every later tranche preserves them).** The work
  is not complete if `platform-leak-check` or `core-macos` exists but passes a
  planted violation.
- **L33 (establishes).** The work is not complete if `THIRD-PARTY-NOTICES.md`
  does not list Qt under LGPLv3, or if any target links Qt statically.
- Tranche-specific non-completion condition: a CI job that is marked
  `continue-on-error`, skipped on pull requests, or able to pass on empty input
  without a self-test counts as absent.

### What to build

This tranche is foundational. It establishes the first green state, the CI gate
set G1 to G8, and the governance placement (D35).

- Root `CMakeLists.txt` and `CMakePresets.json` with Windows MSVC x64 Debug and
  Release presets and a macOS core-only preset. Qt is located through
  `CMAKE_PREFIX_PATH`; no preset hard-codes a local Qt path.
- Target `eidetic_core` (static library in `src/core/`) that links `Qt6::Core`,
  `Qt6::Gui`, and `Qt6::Sql` only. A CMake configure-time assertion fails if its
  link interface gains any other Qt module or a Win32 library.
- Header-only target for `src/platform/` interfaces (empty in this tranche);
  target `eidetic_platform_win` for `src/platform/win/` (empty or minimal).
- Executable `eidetic` from `src/main.cpp`: a placeholder that constructs
  `QApplication` and exits with status zero. It accepts no command-line flags
  (R09 flags arrive in Tranche 17).
- One substantive core unit: a build-version function in `eidetic_core` that returns
  the CMake project version as a `QVersionNumber`, with a Qt Test suite. This
  gives G2 and G6 a substantive test, and Tranche 18 uses the function for version
  comparison.
- `.github/workflows/ci.yml` with jobs for G1 to G8. Runner images use explicit
  labels, not `-latest`. Qt is installed with aqtinstall at the pinned version.
- Check scripts under `tools/checks/` for `platform-leak-check`,
  `governance-check`, and `ownership-check` (TD15 rules). Each script has a
  self-test under `tests/checks/` that runs it against a planted-violation
  fixture tree and asserts failure.
- `.clang-format` and `.clang-tidy` derived from `STYLE-cpp.md`.
- Governance documents copied byte for byte from the depot to the repository
  root; the copy step records a SHA-256 comparison.
- `README.md` with build, test, and run steps; `LICENSE` (MIT, with the
  copyright-holder string the project owner supplies); `THIRD-PARTY-NOTICES.md`
  listing Qt 6 under LGPLv3; `.gitignore`; `.gitattributes`.
- `Docs/manual-matrix.md` listing every row ID named in the PRD (M-HK-1, M-HK-2,
  M-OV-1, M-DPI-1 to M-DPI-3, M-WIN-1, M-FS-1, M-CB-1 to M-CB-12 for the R18
  targets in R18 order, M-ING-1, M-DEL-1, M-FOC-1, M-NET-1, M-PORT-1, M-PKG-1 to
  M-PKG-4), each with steps, expected result, and a results table (hardware,
  Windows build, date, result). Proposed M-PKG mapping: M-PKG-1 installer,
  M-PKG-2 winget, M-PKG-3 Scoop, M-PKG-4 Chocolatey.

### Legacy artifacts to retire or demote

- The depot copies of the governance documents stop being the cited authority at
  tranche end. Downstream documents cite the repository-root copies.
- `src/main.cpp` placeholder: remains only until Tranche 7 replaces it with the
  composition root in `src/app/`. It may construct `QApplication` and return. It
  must not register a hotkey, create a tray icon, parse flags, or read settings.

### Forbidden regressions

- Editing the content of any governance document while copying it, or editing
  `STYLE-vocabulary.md` or `Docs/eidetic-features.md`.
- Static linking of Qt; any GPL-only Qt module (for example Qt Charts or Qt
  Virtual Keyboard); any dependency without a permissive license.
- A check script that greps only file names, or only passes, without a
  planted-violation self-test.
- `eidetic_core` linking `Qt6::Widgets`.
- Commits, branches, or pushes by an agent without the project owner's
  instruction.

### Environment and dependency baseline

- Qt: the pinned LTS patch version, installed with a pinned aqtinstall version;
  the same version on the Windows and macOS jobs.
- Runner images pinned by explicit label (for example `windows-2022`); the macOS
  label and its architecture recorded in the workflow.
- No path overrides: no local Qt path in presets or workflow files.

### Handoff packet

- **Active authorities**: the 10 depot governance documents (copied to the root
  by this tranche), `STYLE-vocabulary.md`, ratified `STYLE-cpp.md`, the parent
  PRD once approved, this plan once approved.
- **Parent documents**: `Docs/eidetic-features.md`; the parent PRD; this plan.
- **Settled decisions and non-negotiables**: D01 (stack, Qt LTS, aqtinstall,
  Qt Test, clang gates), D17 (GitHub, Actions, macOS runner for `core-macos`),
  D35 (governance placement), D36 (MIT, dynamic LGPL Qt); TD02, TD15;
  non-negotiables as listed under "Common execution controls".
- **Authorization boundary**: greenfield; no external contract exists yet; the
  forbidden list under "Common execution controls" applies.
- **Current-state diagnosis**: the repository holds `Docs/eidetic-features.md`,
  `STYLE-vocabulary.md`, and `.workflow-docs/`; no commits, no remote, no build.
- **Primary-goal lock**: L41 closes; L32 checks established; L33 notices
  started.
- **Direct red-state repros**: list the repository root and find
  `STYLE-architecture.md` absent (L41); add `#include <windows.h>` to a file
  under `src/ui/` and see `platform-leak-check` pass (L32).
- **Owner and invariant under repair**: the `platform-leak-check` script alone
  decides whether a Win32 header appears outside `src/platform/win/`; the CMake
  assertion on `eidetic_core` alone decides its permitted link set; the
  `governance-check` script alone decides the required root documents. No second
  copy of these rules exists in other scripts or workflow steps. Verification:
  each script's planted-violation self-test.
- **Exact files or surfaces in scope**: root CMake files, `src/main.cpp`,
  `src/core/` (build-version function), `src/platform/` and `src/platform/win/`
  target scaffolding, `tests/core/`, `tests/checks/`, `tools/checks/`,
  `.github/workflows/ci.yml`, `.clang-format`, `.clang-tidy`, root governance
  documents, `README.md`, `LICENSE`, `THIRD-PARTY-NOTICES.md`,
  `Docs/manual-matrix.md`, `.gitignore`, `.gitattributes`.
- **Exact files or surfaces out of scope**: all domain modules; packaging;
  `site/`; `Docs/eidetic-features.md`; `STYLE-vocabulary.md`.
- **Required upstream primary sources**: listed under "Governance and required
  reading" above.
- **Green-state gates**: this tranche ends with G1 to G8 green for the first
  time; the start state has no build.
- **Stop conditions**: the common stop conditions; plus any precondition in
  "Preconditions that block tasking" for Tranche 1 is unmet; the macOS runner
  cannot install the pinned Qt with aqtinstall; a governance copy's SHA-256
  differs from its depot file.

### How to verify

- **Manual**: list the repository root and compare it with the governance list;
  open the CI run and confirm eight jobs, all required, all green.
- **Automated**: G1 to G8 on CI; `tests/checks/` self-tests: a fixture with
  `#include <windows.h>` under `src/ui/` fails `platform-leak-check`; a fixture
  tree missing `STYLE-architecture.md` fails `governance-check`; a fixture with
  `QNetworkAccessManager` outside `UpdateChecker` fails `ownership-check`; a
  CMake test configuration that links `Qt6::Widgets` into `eidetic_core` fails
  configure.

### Acceptance criteria

- [ ] Given a fresh clone, when the documented README steps run on Windows, then
  `eidetic_core`, the tests, and `eidetic` build in Debug and Release and
  `ctest` passes.
- [ ] Given a planted Win32 include under `src/ui/`, when `platform-leak-check`
  runs, then it fails.
- [ ] Given a missing root governance document, when `governance-check` runs,
  then it fails.
- [ ] Given the depot governance documents, when the tranche is complete, then
  downstream documents cite only the root copies, and each root copy is
  byte-identical to its depot file.
- [ ] Given the `src/main.cpp` placeholder, when the tranche is complete, then
  it registers no hotkey, creates no tray icon, and parses no flags.

### User stories addressed

- None directly. This tranche establishes the gates that every user story's
  verification runs under.

## Tranche 2: Core domain types and persistence contracts

**Type**: AFK
**Blocked by**: Tranche 1

### Governance and required reading

- Read line by line, at the repository root: `STYLE-architecture.md`,
  `STYLE-verification.md`, `STYLE-workflow-docs.md`,
  `STYLE-workflow-vocabulary.md`, `STYLE-upstream-contracts.md`,
  `STYLE-agent-handoffs.md`, `STYLE-agent-language.md` (mandatory),
  `STYLE-writing.md`, `STYLE-docs.md`, `STYLE-git.md`, `STYLE-vocabulary.md`,
  `STYLE-cpp.md`.
- Vocabulary: sidecar keys follow R04 exactly (`schema`, `id`, `createdAt`,
  `lastCapturedAt`, `width`, `height`, `contentHash`, `origin`, `captureMode`,
  `recovered`, `tags`, `pinned`, `note`, `shapes`); origin values `eidetic` and
  `clipboard`; capture mode values `region`, `window`, `fullscreen`. Settings
  keys not named in the PRD are new identifiers: they use canonical vocabulary
  and are listed in the completion report for project-owner review.
- Upstream primary sources: `src/corelib/io/qstandardpaths_win.cpp` (L31);
  FU6 `src/corelib/io/qsettings.cpp`; FU7 `qjsonobject.cpp`, `qjsonvalue.cpp`,
  `qjsondocument.cpp`; `src/corelib/kernel/qmimedata.cpp` is not needed here.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L31 (establishes; closes in Tranche 19).** The work is not complete if
  `DataLocation::resolve` returns anything other than `<executable dir>/data`
  when `eidetic.portable` exists beside the executable, or `%LOCALAPPDATA%\Eidetic`
  otherwise.
- **L17 default part (establishes; closes in Tranche 16).** The work is not
  complete if `Settings` on an empty data root reports `ingest/enabled` as
  anything but false.
- **L11 codec part (establishes; closes in Tranche 14).** The work is not
  complete if any shape type fails a `SidecarCodec` round trip with its type,
  geometry, color, stroke width, and block size intact.
- **L09 codec part (establishes; closes in Tranche 3).** The work is not
  complete if `SidecarCodec` drops an unknown top-level field or an unknown
  shape type on serialize.
- **L32 (preserves).** The platform interface headers compile in `core-macos`
  and include no Win32 header or type.

### What to build

This tranche is foundational. It defines the domain types and the three
single-authority entities that every later tranche consumes.

- Domain types in `src/core/`: `CaptureId` (R02: UTC creation time plus a random
  suffix; generation with an injected clock and random generator; parsing and
  validation; file-name-safe), `Origin`, `CaptureMode`, the shape types (arrow,
  rectangle outline, translucent highlight, pixelate; color as `#RRGGBBAA`,
  stroke width, pixelate block size), `Annotation` (ordered shapes plus
  preserved unknown shapes), `CaptureRecord` (every R04 field plus preserved
  unknown top-level fields), `HotkeyBinding` (platform-neutral key and modifier
  set; parse and serialize the form `Shift+F11`).
- `DataLocation::resolve(QString executableDir) -> DataRoot` is the single
  authoritative resolver of the data root (contract 9). It uses
  `QStandardPaths` writable `GenericDataLocation` plus `Eidetic`, after the
  reading of `qstandardpaths_win.cpp` confirms that this equals
  `%LOCALAPPDATA%`.
- `Settings` wraps `QSettings` in INI format at `<data root>/settings.ini`. It
  declares every key with its default in one table, including a settings
  version key (D31), `hotkey/binding` = `Shift+F11` (D10), `ingest/enabled` =
  false (D06), `preview/enabled` = true (D12), the history cap = 1,000 (D22),
  start-at-login = false (story 68), the update check = enabled (OQ3 default),
  the last update-check time, `firstRun/completed` = false, and the
  gallery-first-close flag (R17). It exposes typed accessors only.
- `SidecarCodec::parse(QByteArray) -> ParseResult` and
  `SidecarCodec::serialize(const CaptureRecord&, const PreservedFields&)`:
  schema version 1, unknown-field and unknown-shape preservation, malformed
  input reported as a `ParseResult` error, newer-schema input parsed for known
  fields with the schema value kept (TD07), and a forward-migration dispatch
  that holds only the version 1 identity step.
- Fixtures in `tests/fixtures/sidecars/`: one schema 1 sidecar per shape type,
  one with unknown top-level fields and an unknown shape type, one with a newer
  schema value, and malformed inputs. The fixture-load test required by the PRD
  ("Migration and compatibility verification obligations") starts here.
- Platform interfaces in `src/platform/` with fakes in `src/platform/fake/`:
  `HotkeyService`, `ScreenGrabber` (with `FrozenFrame` and `ScreenInfo`),
  `WindowEnumerator` (with the window description type), `ClipboardWatcher`,
  `ShellServices`, as listed in the PRD module design. The interface headers use
  Qt types only.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents these from forming: a second JSON reader of
  sidecars, a second resolver of the data root, raw `QSettings` access outside
  `Settings`, and default values declared outside the `Settings` table.

### Forbidden regressions

- `SidecarCodec` built on a typed struct only, so that unknown fields cannot
  survive.
- Any default value for a settings key written in a dialog, controller, or test
  helper instead of the `Settings` table.
- `DataLocation` falling back to `%APPDATA%` (roaming) or to the current working
  directory.
- A Win32 type such as `HWND` or `UINT` in a `src/platform/` interface header.
- A speculative schema version 0 or migration step without a version that needs
  it.

### Environment and dependency baseline

- Same Qt pin and runner labels as Tranche 1. No new third-party dependency;
  JSON uses Qt's JSON classes.

### Handoff packet

- **Active authorities**: the 12 root governance documents including
  `STYLE-cpp.md`; the parent PRD; this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 1 completion report.
- **Settled decisions and non-negotiables**: D04, D06, D07 (shape `type`
  discriminator), D09 (portable marker and `data` folder), D10, D12, D22, D23,
  D31, D34 (block size default 16, floor 10); R02, R03, R04; TD07; the common
  non-negotiables.
- **Authorization boundary**: common boundary; the sidecar schema, settings
  keys, and data-folder layout may change before v1.0.0 with version fields and
  fixture updates.
- **Current-state diagnosis**: after Tranche 1, the build and gates exist; no
  domain type exists.
- **Primary-goal lock**: L31, L17, L11, L09 parts established; L32 preserved.
- **Direct red-state repros**: run with `eidetic.portable` beside a test
  executable and see a path under `%LOCALAPPDATA%` (L31); serialize a sidecar
  read from the unknown-fields fixture and see a field missing (L09).
- **Owner and invariant under repair**: `DataLocation::resolve` alone resolves
  the data root; consumers `Settings`, `CaptureStore`, `HistoryIndex`,
  `ThumbnailCache`, `ExportService`, and the log sink receive the `DataRoot`;
  no consumer calls `QStandardPaths`. `Settings` alone reads and writes settings
  keys and holds defaults; no dialog or controller constructs `QSettings`.
  `SidecarCodec` alone reads and writes the sidecar JSON schema; no other code
  parses or serializes sidecar JSON. Verification: the unit tests below and G8
  rules for `QSettings` and `QStandardPaths`.
- **Exact files or surfaces in scope**: `src/core/` domain types,
  `DataLocation`, `Settings`, `SidecarCodec`; `src/platform/` interface headers;
  `src/platform/fake/`; `tests/core/`, `tests/platform/`,
  `tests/fixtures/sidecars/`.
- **Exact files or surfaces out of scope**: file writes to history (`CaptureStore`,
  Tranche 3); any Win32 implementation; UI.
- **Required upstream primary sources**: `qstandardpaths_win.cpp`, FU6, FU7.
- **Green-state gates**: G1 to G8 at start and end.
- **Stop conditions**: the common stop conditions; plus `qstandardpaths_win.cpp`
  shows that `GenericDataLocation` is not `%LOCALAPPDATA%` at the pinned tag;
  Qt JSON loses precision or content of an unknown field in a way that cannot be
  preserved.

### How to verify

- **Manual**: inspect the `Settings` key table and compare each default with
  the cited decision.
- **Automated**: `DataLocation` tests with and without the marker (and with a
  marker directory instead of a file); `Settings` default test on an empty data
  root covering every key; `SidecarCodec` round-trip test per shape type;
  unknown-field preservation test over the fixture (byte-level JSON value
  equality of each unknown field after serialize); malformed-input tests;
  newer-schema test asserting the schema value is unchanged after serialize;
  `CaptureId` generation, ordering, and parsing tests; `HotkeyBinding`
  parse and serialize tests; fakes compile and pass a smoke test on G6.
- Negative: a `SidecarCodec` that ignores unknown keys fails the
  unknown-fields fixture test.

### Acceptance criteria

- [ ] Given `eidetic.portable` beside the executable, when `DataLocation::resolve`
  runs, then it returns `<executable dir>/data`.
- [ ] Given an empty data root, when `Settings` is constructed, then
  `ingest/enabled` is false and every declared key returns its table default.
- [ ] Given the unknown-fields fixture, when it is parsed and serialized, then
  every unknown top-level field and unknown shape type is present with an equal
  value.
- [ ] Given any shape type, when a `CaptureRecord` holding it round-trips through
  `SidecarCodec`, then type, geometry, color, stroke width, and block size are
  equal.
- [ ] Given the forbidden regressions above, when G8 runs, then `QSettings`
  outside `Settings` and `QStandardPaths` outside `DataLocation` fail the job.

### User stories addressed

- User story 24: history survives restarts (persisted format defined)
- User story 69: installed data location
- User story 70: portable data location
- User story 79: unreadable or newer sidecar (codec behavior)

## Tranche 3: History store and index

**Type**: AFK
**Blocked by**: Tranche 2

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: content hash, re-surface, prune, pin, clear all, last-captured
  time, index, sidecar, origin; never `trim`, `evict`, `bump`, `mtime`, or
  `database` as authoritative.
- Upstream primary sources: `src/corelib/io/qsavefile.cpp` (contract 1);
  `src/plugins/sqldrivers/sqlite/` and the bundled SQLite build options (R05,
  L39); FU1 `qpnghandler.cpp`, `qimage.cpp`, `qimage_conversions.cpp` (R01);
  FU4 `qsqldatabase.cpp` and "Threads and the SQL module"; FU5 SQLite
  `PRAGMA quick_check` and `LIKE` documentation.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L09 (closes).** Not complete if deleting, truncating, or corrupting
  `index.sqlite` changes any capture, tag, pin, note, annotation, origin, or
  last-captured time visible through `HistoryIndex` queries after rebuild.
- **L19 (closes).** Not complete if identical pixels (also with a different PNG
  encoding, and once from each origin) create a second capture, or fail to
  update last-captured time while keeping the creation time.
- **L20 (closes).** Not complete if `prune` or `clearAll` deletes or modifies a
  pinned capture's files.
- **L21 (closes for store files).** Not complete if history exceeds the cap
  after `addImage`, if pruning orders by anything other than last-captured
  time, or if an orphaned PNG or sidecar remains. The thumbnail-orphan part
  closes in Tranche 10.
- **L10 (establishes; closes in Tranche 14).** Not complete if any
  `CaptureStore` mutation changes the SHA-256 of an original PNG file.
- **L08 store part (establishes; closes in Tranche 7).** Not complete if a
  failed write leaves a partial PNG or sidecar, or fails without `writeFailed`.
- **L22 and L23 store parts (establish).** Not complete if `clearAll` leaves
  files of unpinned captures, or if `moveToRecycleBin` passes anything other
  than the PNG and sidecar paths to `ShellServices::moveToRecycleBin`.
- **L39 query part (establishes; closes in Tranche 12).** Not complete if
  `HistoryIndex::query` fails case-insensitive substring matching over tags and
  notes (including non-ASCII text), tag filtering, or date-range filtering of
  last-captured time.
- Tranche-specific non-completion condition: `addImage` during a background
  rebuild creates a duplicate of an existing content hash.

### What to build

This tranche is foundational. It builds the two deep modules that hold history.

- `CaptureStore` (interface in PRD module design, plus the recorded changes
  below) is the sole mutator of history files and capture fields (contracts 1,
  2, 3, 8).
  - `addImage(image, origin, mode)`: converts the image to
    `QImage::Format_RGBA8888`, computes the content hash over that buffer (R01),
    encodes that same buffer as the original PNG, and so guarantees that the
    stored PNG decodes to the hashed pixels. On a hash match, it re-surfaces the
    existing capture (updates last-captured time; creation time, month folder,
    and files other than the sidecar unchanged). Otherwise it writes the PNG
    through `QSaveFile`, then the sidecar through `QSaveFile`, then calls
    `HistoryIndex::upsert`. On a sidecar failure it removes the PNG it just
    wrote and emits `writeFailed`.
  - `setTags` (strip leading and trailing whitespace; case-insensitive de-duplication by `QString::toCaseFolded`;
    first-seen casing kept; empty tags dropped), `setPinned`, `setNote`,
    `setAnnotation`: each loads the sidecar, changes one field, and rewrites the
    sidecar only.
  - `moveToRecycleBin` through `ShellServices::moveToRecycleBin` with the PNG
    and sidecar paths; `prune` and `clearAll` delete permanently and skip pinned
    captures; all emit `captureRemoved`.
  - Recorded interface changes: `setHistoryCap(int)` with pruning inside
    `addImage` and `setHistoryCap` (TD03); layout creation and `layout-version`
    writing at open (TD04); `regenerateSidecar(png path)` for R06, called only
    by `HistoryIndex::rebuild`.
- `HistoryIndex` is the disposable SQLite cache (contract 2).
  - `upsert`, `remove`, `query(HistoryQuery)` ordered by last-captured time
    descending with capture ID descending as tie-break; stored case-folded
    columns for tags and notes with escaped substring matching (TD09);
    all-of tag filter (TD09); date range over last-captured time; a lookup by
    content hash for `CaptureStore`.
  - `rebuildIfInconsistent()` per R05 on a worker thread with its own
    connection (FU4), emitting `rebuildProgress`; during a rebuild, the
    content-hash lookup stays authoritative by scanning sidecars not yet
    indexed, or `addImage` waits for the rebuild; the tasking document chooses
    one and tests it.
  - Orphaned sidecars (no PNG) are skipped and logged through a Qt logging
    category (story 80).
- G8 gains the history-write rule: `QSaveFile` or write-mode `QFile` use in a
  file that also references the captures folder, outside `CaptureStore` files,
  fails the job.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents these from forming: a second content-hash
  function, pruning calls in `addImage` callers (TD03), index reads used to
  write capture fields back to sidecars, and file modification times used for
  ordering, grouping, or pruning.

### Forbidden regressions

- Hashing the encoded PNG file bytes instead of the decoded `Format_RGBA8888`
  pixels (L19 fails for different encodings).
- Writing the sidecar before the PNG, or leaving a PNG without a sidecar after
  a failure.
- Treating the index as authoritative for any field, including during rebuild.
- `prune` that orders by creation time, file time, or capture ID.
- Search that relies on SQLite `LIKE` for case folding, or passes unescaped `%`
  and `_`.
- `clearAll` or `prune` deleting through the Recycle Bin, or `moveToRecycleBin`
  deleting permanently (D25).

### Environment and dependency baseline

- Qt's bundled SQLite through the `QSQLITE` driver; no separate SQLite build.
- Tests use temporary data roots and the fake `ShellServices`; the suites run in
  G6 on macOS.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 2 completion report.
- **Settled decisions and non-negotiables**: D04, D11, D22, D25, D32; R01, R03,
  R05, R06; TD03, TD04, TD09; original PNG never modified; index never the only
  record.
- **Authorization boundary**: common boundary; the interface changes in "What to
  build" are recorded here and authorized.
- **Current-state diagnosis**: domain types, `SidecarCodec`, `DataLocation`,
  `Settings`, and the fake `ShellServices` exist; nothing writes history.
- **Primary-goal lock**: L09, L19, L20, L21 close; L10, L08, L22, L23, L39
  parts established.
- **Direct red-state repros**: tag, pin, annotate, and note several captures,
  delete `index.sqlite` and separately overwrite it with random bytes, rebuild;
  a field is missing (L09). Set the cap to 5, add 7, re-surface the oldest; the
  re-surfaced capture is pruned or files remain (L21). Add the same pixels as
  two PNG encodings; two captures exist (L19).
- **Owner and invariant under repair**: `CaptureStore` alone creates, changes,
  moves, or deletes files under `captures/` and alone changes capture fields;
  consumers `CaptureController`, `ClipboardIngestor`, `GalleryWindow`,
  `ViewerWindow`, and `HistoryIndex::rebuild` call it; no other code writes
  under `captures/`. `HistoryIndex` alone answers history queries and decides
  rebuilds; `HistoryModel` and the gallery must not filter or sort captures
  themselves. Verification: L09 query-equality test, L10 hash test, G8
  history-write rule.
- **Exact files or surfaces in scope**: `src/core/CaptureStore.*`,
  `src/core/HistoryIndex.*`, content-hash code inside `CaptureStore`,
  `tests/core/` store and index suites, `tools/checks/` history-write rule.
- **Exact files or surfaces out of scope**: thumbnails (Tranche 10); any UI; the
  Win32 `ShellServices` (Tranche 11).
- **Required upstream primary sources**: `qsavefile.cpp`, the SQLite driver,
  FU1, FU4, FU5.
- **Green-state gates**: G1 to G8 at start and end.
- **Stop conditions**: the common stop conditions; plus FU1 shows that Qt PNG
  decoding changes pixel values between encodings (R01 would then need a
  change); `QSaveFile` rename is not atomic on the pinned Qt for Windows; the
  rebuild cannot keep the content-hash lookup authoritative without a second
  owner of hashing.

### How to verify

- **Manual**: inspect a temporary data root after a test run: layout per R03,
  `layout-version` present, no files outside the layout.
- **Automated**: L09 test (build a history, record every query result as a baseline, delete
  and separately corrupt and truncate the index, rebuild, assert identical
  results; a PNG without a sidecar gets a regenerated sidecar with `recovered`
  true); L10 test (SHA-256 of every original PNG before and after every
  `CaptureStore` mutation); L19 test (same pixels twice, as two PNG encodings,
  and once per origin; one capture, last-captured time updated, creation time
  unchanged); L20 and L21 tests including a directory scan for orphans; L22 and
  L23 store tests with the fake `ShellServices`; failure-injection tests
  (read-only folder, simulated disk full) asserting `writeFailed` and no
  partial files; `setTags` normalization tests; `HistoryIndex::query` tests per
  filter and combined, including `"INVO"` against note `"invoice"`, a non-ASCII
  case pair, and a literal `50%` search; rebuild-concurrency test adding a known
  hash during rebuild.
- Negative: an implementation that hashes PNG file bytes fails the two-encoding
  test; an index-authoritative implementation fails the corrupt-index test.

### Acceptance criteria

- [ ] Given a history with tags, pins, notes, and shapes, when the index is
  deleted or corrupted and rebuilt, then every query result equals the recorded baseline.
- [ ] Given an image whose content hash matches an existing capture, when
  `addImage` runs, then no file is created and the existing capture's
  last-captured time updates.
- [ ] Given pinned captures at the oldest positions, when the cap is exceeded
  and `clearAll` runs, then the pinned set and its files are intact.
- [ ] Given a sidecar write failure, when `addImage` runs, then no PNG or sidecar
  of that capture remains and `writeFailed` is emitted.
- [ ] Given the forbidden history-write shape in a file outside `CaptureStore`,
  when G8 runs, then the job fails.

### User stories addressed

- User story 24: history survives restarts
- User story 25: index rebuilt with every field intact
- User story 36: pin protects from pruning and clear all (store)
- User story 37: history cap prunes oldest unpinned (store)
- User story 38: clear all deletes unpinned files (store)
- User story 39: duplicate re-surfaces
- User story 58: original PNG never changes (store mutations)
- User story 79: unreadable or newer sidecar still appears
- User story 80: orphaned sidecar ignored and logged
- User story 81: disk full leaves no partial files

## Tranche 4: Flattener

**Type**: AFK
**Blocked by**: Tranche 2

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: flatten, flattened image, redaction, shape, annotation, original;
  never `burn`, `bake`, `blur`, `composite`, or `merge`.
- Upstream primary sources: FU1 `qimage.cpp` and `qimage_conversions.cpp`;
  FU2 `qpaintengine_raster.cpp` and draw-helper SIMD variants;
  `src/gui/painting/qpainter.cpp`.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L13 (closes).** Not complete if any flattened image contains, inside a
  pixelate shape, pixels that are not the uniform mean of their block in the
  original, or uses a block smaller than 10 physical pixels.
- Tranche-specific non-completion conditions: a pixelate shape whose geometry
  partly covers a pixel leaves that pixel unredacted; `Flattener::render`
  changes its input image; TD06 behavior absent for unknown shape types.

### What to build

This tranche is foundational. It builds the single authoritative flattening
implementation (contract 4) that every image-emitting surface consumes.

- `Flattener::render(const QImage& original, const Annotation&) -> QImage` (or
  a result type that also reports unsupported shapes, per TD06), a pure function
  with no I/O, in `src/core/`.
- Shapes render in annotation order onto a copy of the original. Arrow and
  rectangle outline use the shape's color and stroke width; translucent
  highlight fills with the shape's color including alpha.
- Pixelate reads original pixels, not pixels drawn by earlier shapes. Its pixel
  rectangle rounds the shape's floating-point geometry outward, so every pixel
  the shape touches is redacted. The block grid starts at that rectangle's
  top-left corner; edge blocks are partial and still uniform. Each block's
  output is the per-channel mean over `Format_RGBA8888` values, computed with
  integer arithmetic and one documented rounding rule.
- Block-size floor per TD05, with a public constant for the edit-mode control.
- Reference images in `tests/fixtures/flatten/`.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a second pixelate or shape-drawing
  implementation from forming in the viewer, thumbnails, export, or clipboard
  code (TD08).

### Forbidden regressions

- Pixelate through `QImage::scaled` (fast or smooth transformation), or a
  semi-transparent mosaic drawn over the original.
- Pixelate sampling the partly flattened image instead of the original.
- Inward or nearest rounding of pixelate geometry.
- Silently skipping an unknown shape type without the TD06 report.

### Environment and dependency baseline

- Software raster painting only (`QImage` targets); no OpenGL.
- If FU2 shows that antialiased stroking differs between Windows x64 and the
  macOS arm64 runner, the stroked-shape reference comparison method is a
  project-owner decision (stop condition); pixelate comparisons stay exact on
  every platform.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 2 completion report.
- **Settled decisions and non-negotiables**: D05, D07, D34; R04 as amended by
  TD06 (decision required before tasking); TD05; original PNG never modified.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: shape and `Annotation` types exist from Tranche
  2; no rendering code exists.
- **Primary-goal lock**: L13 closes.
- **Direct red-state repros**: a pixelate shape drawn as a semi-transparent
  mosaic, or a block whose output pixels vary (L13).
- **Owner and invariant under repair**: `Flattener::render` alone turns an
  original plus an annotation into one image; consumers `ClipboardPublisher`,
  `ExportService`, `ThumbnailCache`, `ViewerWindow` (display pixels and live
  pixelate pixels, TD08), and Save redacted copy; no other code paints shapes
  onto an image, except `ViewerWindow`'s editable `QGraphicsItem` subclasses for
  arrow, rectangle, and highlight. Verification: L13 tests and the per-surface
  comparisons in Tranches 10, 11, 13, and 14.
- **Exact files or surfaces in scope**: `src/core/Flattener.*`,
  `tests/core/` flattener suite, `tests/fixtures/flatten/`.
- **Exact files or surfaces out of scope**: every consumer.
- **Required upstream primary sources**: FU1, FU2, `qpainter.cpp`.
- **Green-state gates**: G1 to G8 at start and end.
- **Stop conditions**: the common stop conditions; plus TD06 undecided; FU2
  shows cross-platform pixel differences for stroked shapes.

### How to verify

- **Manual**: open the reference images and confirm each shape's appearance.
- **Automated**: per-shape image comparisons; pixelate uniformity test (each
  output block uniform and equal to the computed mean); leakage test (two
  originals that differ only inside a block and share its mean produce
  byte-identical flattened images); outward-rounding test (geometry at 10.5
  redacts pixel 10); floor test (block size 4 renders 10-pixel blocks and logs);
  input-immutability test (SHA-256 of the input image bytes before and after);
  empty-annotation test (output pixels equal the original); unknown-shape test
  per TD06.
- Negative: a `QImage::scaled`-based pixelate fails the uniformity and leakage
  tests.

### Acceptance criteria

- [ ] Given a pixelate shape, when `Flattener::render` runs, then every block
  inside it is uniform and equals the mean of the original block.
- [ ] Given two originals differing only inside one block with equal means, when
  both are flattened with the same annotation, then the outputs are
  byte-identical.
- [ ] Given a stored block size of 4, when flattened, then no output block is
  smaller than 10 physical pixels.
- [ ] Given a semi-transparent mosaic implementation, when the suite runs, then
  the L13 tests fail.

### User stories addressed

- User story 56: exported redaction cannot be recovered (renderer)

## Tranche 5: Clipboard payload and publisher

**Type**: HITL
**Blocked by**: Tranche 3, Tranche 4

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: re-copy, origin, flattened image, original; the marker format name
  `application/x-eidetic-capture-id` is fixed by R07.
- Upstream primary sources: `src/plugins/platforms/windows/qwindowsmimeregistry.cpp`
  (or `qwindowsmime.cpp`); `src/plugins/platforms/windows/qwindowsclipboard.cpp`;
  `src/gui/kernel/qclipboard.cpp`; `src/corelib/kernel/qmimedata.cpp`;
  Microsoft Learn "Standard clipboard formats" (`CF_DIB`, `CF_DIBV5`); FU12
  (Windows runner desktop session).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L15 (closes).** Not complete if a capture pastes as a black, transparent,
  wrong-colored, or empty image in any R18 target (M-CB-1 to M-CB-12), or if
  the payload's formats decode to different pixels.
- **L14f publisher part (establishes; closes in Tranche 11).** Not complete if
  `publish(id, PublishKind::Original)` emits anything other than the decoded
  original PNG.
- **L14a, L14b publisher part (establishes).** Not complete if
  `publish(id, PublishKind::Flattened)` emits anything other than
  `Flattener::render` output.
- **L16 marker part (establishes; closes in Tranche 16).** Not complete if any
  payload that `ClipboardPayload::build` returns lacks the marker format.
- Tranche-specific non-completion condition: a locked clipboard is retried up to
  five times over 500 ms (R16) and then reported through `publishFailed`.

### What to build

This tranche is foundational for every clipboard-writing surface.

- `ClipboardPayload::build(const QImage&, const CaptureId&) ->
  std::unique_ptr<QMimeData>`: `setImageData`, the registered `PNG` format with
  PNG bytes, and the marker format (R07; empty value under TD10). The exact
  Windows format list comes from reading `qwindowsmimeregistry.cpp` and is
  recorded in the completion report, including how Qt writes `CF_DIBV5` alpha
  (U2).
- `ClipboardPublisher::publish(CaptureId, PublishKind)` loads the original
  through `CaptureStore`, calls `Flattener::render` for `Flattened` (also for an
  empty annotation), builds the payload, writes it with retry (R16), and emits
  `published` or `publishFailed`. `publishImage(const QImage&, CaptureId)`
  serves capture completion.
- How a failed clipboard write is observed through Qt is determined from
  `qwindowsclipboard.cpp`; the completion report records it.
- The G8 rule for `QClipboard` write calls now has its single permitted file
  set.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a shortcut such as "emit the original when the
  annotation is empty", which would give the flattened semantic a second
  implementation path.

### Forbidden regressions

- Any `QClipboard` write outside `ClipboardPublisher`.
- A payload variant without the marker format.
- Writing an image with alpha that some targets paste as black, hidden by
  converting only for one target.
- A file-reference format (`CF_HDROP`) added without the project owner's
  decision (R07).

### Environment and dependency baseline

- Format and decode tests run with the Windows platform plugin, not offscreen,
  because the offscreen plugin's clipboard is in-process. If the GitHub Windows
  runner's session cannot run them, they run locally, and the completion report
  records the limitation (PRD testing decisions).

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 3 and Tranche 4
  completion reports.
- **Settled decisions and non-negotiables**: D05, D11, D13; R07, R16, R18;
  TD10; no network, no telemetry.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: `CaptureStore` and `Flattener` exist; nothing
  writes the clipboard.
- **Primary-goal lock**: L15 closes; L14a, L14b, L14f, L16 parts established.
- **Direct red-state repros**: paste into each R18 target and see a black or
  empty image (the `CF_DIBV5` alpha misinterpretation).
- **Owner and invariant under repair**: `ClipboardPayload::build` alone builds
  clipboard data and always adds the marker; `ClipboardPublisher` alone calls
  `QClipboard` write functions; consumers `CaptureController`, `GalleryWindow`,
  `ViewerWindow`; no consumer builds `QMimeData` for the clipboard.
  Verification: format-set test, decode-equality test, G8 clipboard rule, M-CB
  rows.
- **Exact files or surfaces in scope**: `src/core/ClipboardPayload.*`,
  `src/core/ClipboardPublisher.*` (or `src/app/` if the tasking document finds a
  reason, recorded), their tests, M-CB rows in `Docs/manual-matrix.md`.
- **Exact files or surfaces out of scope**: ingest (Tranche 16); UI surfaces.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8 at start and end; M-CB-1 to M-CB-12 executed
  and recorded.
- **Stop conditions**: the common stop conditions; plus U2 shows black pastes
  that cannot be avoided without changing R07; a target needs a file-reference
  format; Qt offers no observable failure for a locked clipboard.

### How to verify

- **Manual**: M-CB-1 to M-CB-12: publish a capture with alpha-free and
  alpha-bearing content, paste into Chrome, Edge, Firefox, Slack, Teams,
  Discord, Word, Outlook, PowerPoint, Paint, Paint.NET, and GIMP; record each
  result.
- **Automated**: payload format-set test; each format read back from the system
  clipboard decodes to equal pixels; marker present for every build; publisher
  tests for `Flattened` (equal to `Flattener::render`) and `Original` (equal to
  the decoded original); retry test holding the clipboard open from a helper
  process for less than and more than 500 ms.
- Negative: a publisher that copies the original for `Flattened` fails the
  annotated-capture comparison.

### Acceptance criteria

- [ ] Given a capture, when it is published, then every advertised format
  decodes to the same pixels and the marker format is present.
- [ ] Given an annotated capture, when published as `Flattened`, then the
  clipboard pixels equal `Flattener::render` output; as `Original`, they equal
  the decoded original.
- [ ] Given a clipboard locked longer than 500 ms, when publishing, then
  `publishFailed` is emitted after five retries.
- [ ] Given the 12 paste targets, when M-CB rows run, then no target shows a
  black, transparent, or empty image.

### User stories addressed

- User story 59: pastes correctly in 12 applications
- User story 78: locked clipboard retried and reported (publisher)

## Tranche 6: Desktop geometry and frozen frame

**Type**: HITL
**Blocked by**: Tranche 2

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: frozen frame (never `snapshot` or `buffer`), capture mode,
  overlay; "grab" only for the low-level read inside `ScreenGrabber`.
- Upstream primary sources: `src/plugins/platforms/windows/qwindowsscreen.cpp`;
  `src/plugins/platforms/windows/qwindowscontext.cpp` (R12);
  `src/gui/kernel/qhighdpiscaling.cpp`; Qt "High DPI"
  (`https://doc.qt.io/qt-6/highdpi.html`); Microsoft Learn "High DPI desktop
  application development"; `BitBlt` and `CAPTUREBLT`; Desktop Duplication API
  (conditional, only on escalation).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L04 unit part (establishes; closes in Tranche 7).** Not complete if
  `DesktopGeometry` tests over the repro layout (100% primary, 150% left with
  negative X, 200% above with negative Y) and a cross-monitor selection fail to
  yield exact physical rectangles.
- **L06 unit part (establishes; closes in Tranche 7).** Not complete if
  `DesktopGeometry::screenAt` returns a monitor other than the one containing
  the physical point.
- **L03 grab part (establishes; closes in Tranche 7).** Not complete if
  `ScreenGrabber::grabFrozenFrame` returns images whose sizes differ from the
  physical monitor sizes.
- **L25 grab timing (establishes; closes in Tranche 8).** Not complete if the
  GDI grab time on the reference two-monitor 4K machine is unmeasured.
- Tranche-specific non-completion conditions: U1 and R12 unresolved in the
  completion report; HDR behavior (U6) undocumented.

### What to build

This tranche is foundational. It establishes the single authoritative
coordinate mapping (contract 7) and the frozen-frame read.

- `DesktopGeometry` in `src/core/`: `fromScreens(QList<ScreenInfo>)`,
  `toPhysical(const QScreen*, QRectF)`, `toWidget(const QScreen*, QRect)`,
  `screenAt(QPoint)`. The mapping follows the U1 resolution from
  `qhighdpiscaling.cpp` and `qwindowsscreen.cpp`, including whether native
  physical monitor rectangles are required instead of `QScreen::geometry()`.
- `ScreenGrabber` Win32 implementation in `src/platform/win/`: per-monitor GDI
  `BitBlt` with `CAPTUREBLT` into `FrozenFrame` images in physical pixels, plus
  the `ScreenInfo` list (physical rectangles, scale factors, Qt screen identity)
  read at the same moment. The platform code reports native values; it performs
  no scale arithmetic.
- DPI awareness: the process runs per-monitor DPI aware version two (R12); the
  mechanism (Qt default or application manifest) is confirmed from
  `qwindowscontext.cpp` and recorded.
- Capture timing trace under `EIDETIC_TRACE_CAPTURE` for the grab step.
- U6: observed HDR behavior recorded in `Docs/` (documented, not engineered).

### Legacy artifacts to retire or demote

- None exist. The tranche prevents scale-factor arithmetic from forming in
  `OverlayWindow`, `CaptureController`, `WindowEnumerator`, or
  `ScreenGrabber`.

### Forbidden regressions

- Mapping by multiplying `QScreen::geometry()` by `devicePixelRatio` without the
  U1 resolution; it fails the negative-X 150% case.
- A virtual-desktop-wide `BitBlt` from a non-DPI-aware context.
- DXGI Desktop Duplication without the benchmark miss and the project owner's
  approval (D21).

### Environment and dependency baseline

- Reference two-monitor 4K machine named in `Docs/manual-matrix.md` (OQ4)
  before tasking. Mixed-DPI rows require three physical monitors or are
  recorded as not executable with the reason.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 2 completion report.
- **Settled decisions and non-negotiables**: D03, D20, D21; R11 (consumed in
  Tranche 7), R12; TD12 (consumed in Tranche 7).
- **Authorization boundary**: common boundary; DXGI requires approval.
- **Current-state diagnosis**: `ScreenGrabber` and `ScreenInfo` interfaces and
  fakes exist; no geometry or Win32 grab exists.
- **Primary-goal lock**: L03, L04, L06, L25 parts established.
- **Direct red-state repros**: primary at 100%, second at 150% left of the
  primary, third at 200% above; a 200 by 100 physical-pixel selection maps to a
  shifted or resized rectangle (L04).
- **Owner and invariant under repair**: `DesktopGeometry` alone converts between
  overlay widget coordinates and physical virtual-desktop pixels; consumers
  `OverlayWindow`, `CaptureController`, and the window-mode code in Tranche 9;
  forbidden duplicates: any scale arithmetic in those consumers or in platform
  code. Verification: `DesktopGeometry` unit tests and M-DPI rows in Tranche 7.
- **Exact files or surfaces in scope**: `src/core/DesktopGeometry.*`,
  `src/platform/win/` `ScreenGrabber` implementation, DPI-awareness
  configuration, `tests/core/` geometry suite, `tests/platform/` grab
  integration test, `Docs/` HDR note.
- **Exact files or surfaces out of scope**: overlay drawing and crop (Tranche
  7); window enumeration (Tranche 9).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8 at start and end; grab timing recorded.
- **Stop conditions**: the common stop conditions; plus U1 shows that Qt cannot
  map a monitor exactly; the GDI grab alone exceeds the 150 ms budget on the
  reference machine (U4), which escalates the DXGI decision.

### How to verify

- **Manual**: on the reference machine, run the grab integration test 20 times
  with `EIDETIC_TRACE_CAPTURE` and record the median; record HDR behavior if an
  HDR monitor is available.
- **Automated**: `DesktopGeometry` tests over synthetic layouts (repro layout,
  cross-monitor selection, monitor gaps, round trip `toWidget` then
  `toPhysical`); `screenAt` boundary tests; Windows integration test asserting
  `FrozenFrame` image sizes equal the native physical monitor sizes.
- Negative: a `devicePixelRatio`-multiplication mapping fails the negative-X
  150% test.

### Acceptance criteria

- [ ] Given the repro layout, when a 200 by 100 physical-pixel selection on each
  monitor converts through `DesktopGeometry`, then each result equals the
  expected physical rectangle exactly.
- [ ] Given a physical point on a secondary monitor, when `screenAt` runs, then
  it returns that monitor.
- [ ] Given the reference machine, when the grab runs 20 times, then the median
  is recorded and compared with the 150 ms budget.
- [ ] Given scale arithmetic in a consumer, when review runs, then the tranche is
  not complete.

### User stories addressed

- User story 12: mixed-DPI monitors map exactly (geometry)
- User story 13: cross-monitor selection (geometry)
- User story 17: monitor under cursor (geometry)

## Tranche 7: Capture loop from the tray

**Type**: HITL
**Blocked by**: Tranche 5, Tranche 6

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: capture, overlay, frozen frame, capture mode, origin `eidetic`;
  the tray menu labels use "Capture" and "Quit".
- Upstream primary sources: `src/widgets/util/qsystemtrayicon.cpp`; FU3
  `qwindowswindow.cpp`; Microsoft Learn `SetForegroundWindow` foreground rules;
  Microsoft Learn extended window styles; the Tranche 6 sources for geometry.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L03 (closes).** Not complete if any pixel the overlay displays or the crop
  emits comes from the live desktop. Verification: crop unit test over a
  synthetic `FrozenFrame` for region and fullscreen (window mode in Tranche 9);
  M-OV-1.
- **L04 (closes).** M-DPI-1 to M-DPI-3 on physical hardware, plus the Tranche 6
  unit tests.
- **L06 (closes).** Fullscreen click captures the monitor under the cursor;
  M-FS-1.
- **L08 (closes).** Not complete if a completed capture exists only on the
  clipboard or only on disk, or if a disk failure is silent.
- **L07 (establishes; closes in Tranche 9).** `Esc`, right-click, and a click
  without a drag cancel; the mode indicator and live physical dimensions show;
  `Tab` cycles region and fullscreen. Window mode joins the cycle in Tranche 9.
- **L25 (establishes; closes in Tranche 8).** Trigger-to-visible median over 20
  trials, timed from the start of `beginCapture`.
- **L26 controller part (establishes; closes in Tranche 15).** After completion,
  the window that was foreground before the trigger is foreground again with
  keyboard focus.
- **L29 tray part (establishes; closes in Tranche 13).** The tray menu has an
  explicit Quit, and closing every window leaves the process running.

### What to build

This tranche delivers the first end-to-end user-facing capture.

- Composition root in `src/app/` replacing the Tranche 1 placeholder
  `src/main.cpp`: constructs `DataLocation`, `Settings`, `CaptureStore` (with
  `setHistoryCap` from `Settings`, TD03), `HistoryIndex`, `ClipboardPublisher`,
  the Win32 platform services, `CaptureController`, `TrayController`; sets
  `quitOnLastWindowClosed` to false; installs the log sink under
  `<data root>/logs`.
- `TrayController` with menu commands Capture and Quit (Open gallery arrives in
  Tranche 10, Settings in Tranche 17).
- `CaptureController::beginCapture(CaptureMode, TriggerSurface)`: records the
  foreground window through `ShellServices`, reads the `FrozenFrame`, builds
  `DesktopGeometry`, presents the pre-created overlays. Re-entrant triggers
  while an overlay is open are ignored.
- `CaptureController::completeCapture`: crops the physical selection from the
  `FrozenFrame` (across monitors; area outside every monitor per TD12), calls
  `CaptureStore::addImage(image, Origin::Eidetic, mode)`, calls
  `ClipboardPublisher::publishImage`, restores the foreground window. A
  `writeFailed` or `publishFailed` signal produces a tray message; the image
  stays on the clipboard on disk failure (TD10).
- `OverlayWindow`: one frameless top-most window per screen, created hidden at
  startup and reused (R11), recreated on screen add and remove; draws its part
  of the frozen frame dimmed, the undimmed selection, the dimension label in
  physical pixels, and the capture-mode indicator; converts input only through
  `DesktopGeometry`; emits `selectionCompleted(QRect physical)`, `cancelled()`,
  `modeChanged`.
- `ShellServices` Win32 functions for recording and restoring the foreground
  window.
- `EIDETIC_TRACE_CAPTURE` extended to trigger-to-visible.
- `Docs/`: protected content (DRM) captures as black (story 82).
- A test fixture that drives `beginCapture` and the overlay `selectionCompleted`
  signal with fake platform services ("the test trigger" in L08). It is built
  only into tests and adds no `TriggerSurface` value.

### Legacy artifacts to retire or demote

- The Tranche 1 placeholder `src/main.cpp` is replaced; `src/main.cpp` may only
  call into the composition root in `src/app/`.
- The two-mode `Tab` cycle is temporary. It lives in one function that Tranche 9
  extends; no second cycle implementation may appear.

### Forbidden regressions

- Creating overlay windows on trigger (L25).
- Cropping from a fresh screen read after selection instead of the
  `FrozenFrame` (L03).
- Scale arithmetic in `OverlayWindow` or `CaptureController` (L04).
- Saving only after a successful clipboard write, or publishing only after a
  successful save.
- A capture path that bypasses `beginCapture` (for example the tray calling the
  overlay directly).
- Storing a 0 by 0 or 1 by 1 capture on a click without a drag (L07).

### Environment and dependency baseline

- Reference two-monitor 4K machine for L25; mixed-DPI rig for M-DPI rows, or
  recorded as not executable with the reason and escalated.
- Overlay gesture tests run offscreen; foreground tests run locally or on CI
  where the session allows, with the limitation recorded.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 5 and Tranche 6
  completion reports.
- **Settled decisions and non-negotiables**: D12 (preview in Tranche 15), D20,
  D21; R11, R12, R17 (gallery in Tranche 10); TD03, TD10, TD12; no focus theft.
- **Authorization boundary**: common boundary; DXGI requires approval.
- **Current-state diagnosis**: store, index, flattener, clipboard publisher,
  geometry, and GDI grab exist; no process host, tray, overlay, or controller.
- **Primary-goal lock**: L03, L04, L06, L08 close; L07, L25, L26, L29
  established.
- **Direct red-state repros**: open a fading context menu and an animated
  window, trigger, drag; the menu disappears or the PNG differs from the overlay
  (L03). Complete a capture, copy text elsewhere; the capture is absent (L08).
  Make `captures/` read-only and capture; the failure is silent (L08).
- **Owner and invariant under repair**: `CaptureController` alone orchestrates
  the capture flow from every trigger surface and alone crops from the
  `FrozenFrame`; consumers: `TrayController` now, the hotkey (Tranche 8), the
  gallery button (Tranche 10), `--capture` (Tranche 17); forbidden: any trigger
  surface that shows overlays or crops itself. Verification: one test per
  surface as each surface arrives; crop unit test.
- **Exact files or surfaces in scope**: `src/app/` composition root,
  `CaptureController`, `TrayController`; `src/ui/OverlayWindow.*`;
  `src/platform/win/` foreground functions; tests; `Docs/` DRM note; M-OV-1,
  M-DPI-1 to M-DPI-3, M-FS-1, M-FOC-1 (controller part).
- **Exact files or surfaces out of scope**: hotkey (Tranche 8); window mode
  (Tranche 9); preview (Tranche 15); gallery.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; manual rows above executed and recorded; L25
  median recorded.
- **Stop conditions**: the common stop conditions; plus the trigger-to-visible
  median exceeds 150 ms with GDI (escalate DXGI per D21); a top-most overlay
  cannot take keyboard input for `Esc` and `Tab` without breaking foreground
  restoration.

### How to verify

- **Manual**: M-OV-1 (animated window plus open menu), M-DPI-1 to M-DPI-3,
  M-FS-1, M-FOC-1 controller part (focus a text editor, capture from the tray,
  press `Ctrl+V`); 20-trial timing log.
- **Automated**: crop test over synthetic `FrozenFrame` for region and
  fullscreen, including a cross-monitor selection and a TD12 gap; offscreen
  `OverlayWindow` tests with `QTest` (`Esc`, right-click, click without drag
  cancel; drag completes; label text in physical pixels; mode indicator;
  `Tab` cycle); L08 integration test through the test trigger (PNG and sidecar
  exist, clipboard holds the payload, clipboard overwritten, capture still in
  `HistoryIndex` results); failure-injection test with an unwritable folder
  asserting the tray message signal and the clipboard payload; tray Capture test
  asserting `beginCapture(Region, TriggerSurface::Tray)`; close-all-windows test
  asserting the process stays.
- Negative: a crop path that re-reads the screen fails the synthetic
  `FrozenFrame` test, which supplies pixels that the live screen does not have.

### Acceptance criteria

- [ ] Given the tray Capture command, when the user drags and releases, then the
  capture is on disk, in the index, and on the clipboard.
- [ ] Given a click without a drag, when the overlay is open, then nothing is
  stored.
- [ ] Given an unwritable `captures/` folder, when a capture completes, then a
  user-visible message appears and the image is on the clipboard with the marker.
- [ ] Given the placeholder `src/main.cpp`, when the tranche completes, then it
  contains no logic beyond calling the composition root.
- [ ] Given a crop path that reads the live screen, when the suite runs, then the
  L03 test fails.

### User stories addressed

- User story 6: capture from the tray
- User story 9: frozen, dimmed desktop
- User story 10: undimmed selection with live dimensions
- User story 11: cancel gestures
- User story 12: mixed-DPI monitors (hardware rows)
- User story 13: cross-monitor selection
- User story 17: fullscreen monitor under cursor
- User story 18: clipboard and history at once
- User story 19: capture survives a later copy
- User story 20: disk failure visible, capture on clipboard
- User story 64: lives in the tray (tray part)
- User story 65: quit from the tray (tray part)
- User story 81: disk full visible
- User story 82: protected content documented

## Tranche 8: Global hotkey and conflict handling

**Type**: HITL
**Blocked by**: Tranche 7

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: hotkey binding, capture; the settings key `hotkey/binding`.
- Upstream primary sources: Microsoft Learn `RegisterHotKey`; FU8 User Interface
  Privilege Isolation (U3); FU9 `qabstractnativeeventfilter.cpp` and
  message-only windows; `qsystemtrayicon.cpp` (`showMessage`, `messageClicked`);
  FU12 (runner session).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L01 (closes).** Not complete if pressing the hotkey shows any window other
  than the overlay, needs a "New" action, or does nothing with no Eidetic window
  visible.
- **L02 (closes).** Not complete if a failed registration leaves the user
  without a visible explanation and a path to rebind.
- **L25 (closes).** Not complete if the median from hotkey message to overlay
  visible exceeds 150 ms over 20 trials on the reference machine.

### What to build

This tranche is user-facing. It adds the primary trigger surface.

- `HotkeyService` Win32 implementation in `src/platform/win/`: `RegisterHotKey`
  on a message-only window; `WM_HOTKEY` emits `triggered`;
  `registerBinding(HotkeyBinding) -> HotkeyRegistrationResult` (registered,
  conflict with reason, invalid); `unregister`; a rebind keeps the old binding
  when the new one fails.
- Startup registers the `Settings` binding (default `Shift+F11`, D10).
  `triggered` calls `CaptureController::beginCapture(Region,
  TriggerSurface::Hotkey)`.
- `CaptureController` routes a conflict result to a tray message through
  `TrayController`; clicking the message opens `HotkeyDialog`.
- `HotkeyDialog` records a key combination, tests it with
  `HotkeyService::registerBinding`, and saves it to `Settings` only on success.
- U3 (elevated foreground application) and U5 (Print Screen handling on Windows
  11) resolved and documented in `Docs/`.
- L25 trace measured from `WM_HOTKEY` receipt.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a low-level keyboard hook, a polling loop, or
  a second `RegisterHotKey` call site from forming.

### Forbidden regressions

- `WH_KEYBOARD_LL` or `GetAsyncKeyState` polling as a fallback.
- Silently registering a different binding on conflict.
- `HotkeyDialog` calling Win32 or writing `QSettings` directly.
- Opening the gallery or any window before the overlay on hotkey.

### Environment and dependency baseline

- The conflict integration test uses a helper process in `tests/helpers/` that
  registers `Shift+F11` first.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 7 completion report.
- **Settled decisions and non-negotiables**: D10, D21; TD15 rule for
  `RegisterHotKey`.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: the capture loop works from the tray; no hotkey.
- **Primary-goal lock**: L01, L02, L25 close.
- **Direct red-state repros**: with the gallery closed and another application
  focused, press `Shift+F11`; nothing or a non-overlay window appears (L01).
  Start a helper holding `Shift+F11`, then Eidetic; no explanation (L02).
- **Owner and invariant under repair**: `HotkeyService::registerBinding` alone
  registers global hotkeys and reports conflicts; consumers: startup, 
  `HotkeyDialog`, and in Tranche 17 the settings and first-run dialogs; no other
  code registers a hotkey. Verification: L01 and L02 integration tests; G8 rule.
- **Exact files or surfaces in scope**: `src/platform/win/` `HotkeyService`,
  `src/ui/HotkeyDialog.*`, `CaptureController` conflict routing,
  `TrayController` message, tests, `tests/helpers/` hotkey holder, `Docs/` U3
  and U5 notes, M-HK-1 and M-HK-2.
- **Exact files or surfaces out of scope**: settings dialog and first run
  (Tranche 17).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-HK-1, M-HK-2 executed; L25 median recorded.
- **Stop conditions**: the common stop conditions; plus L25 misses the budget
  (DXGI escalation); U3 shows that the overlay cannot appear over an elevated
  window in a way that breaks L01 for common cases.

### How to verify

- **Manual**: M-HK-1 (hotkey with the gallery hidden and another application
  focused); M-HK-2 (conflict with a helper); 20-trial timing from `WM_HOTKEY`.
- **Automated**: integration test posting `WM_HOTKEY` to the message-only
  window, asserting `beginCapture(Region, Hotkey)` ran and only overlay windows
  are visible; conflict test with the helper asserting
  `HotkeyRegistrationResult::Conflict` and the tray message signal; rebind
  failure test asserting the old binding stays registered; `HotkeyDialog`
  offscreen test asserting `Settings` changes only on success.
- Negative: a startup that swallows the conflict result fails the conflict test.

### Acceptance criteria

- [ ] Given no visible Eidetic window, when the hotkey message arrives, then the
  overlays become visible in region mode and no other Eidetic window appears.
- [ ] Given another process holding the binding, when Eidetic starts, then a tray
  message names the conflict and opens `HotkeyDialog` on click.
- [ ] Given a failed rebind, when the dialog closes, then the previous binding is
  still registered and stored.
- [ ] Given the reference machine, when 20 hotkey trials run, then the median is
  at most 150 ms.

### User stories addressed

- User story 1: hotkey enters region selection
- User story 2: hotkey with no open window
- User story 3: conflict surfaced with a rebind path
- User story 5: capture-the-combination dialog
- User story 64: hotkey with no window open

## Tranche 9: Window capture mode

**Type**: HITL
**Blocked by**: Tranche 7

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: capture mode `window`, frozen frame, overlay.
- Upstream primary sources: Microsoft Learn `DwmGetWindowAttribute` and
  `DWMWINDOWATTRIBUTE` (`DWMWA_EXTENDED_FRAME_BOUNDS`, `DWMWA_CLOAKED`); FU8
  `EnumWindows`, `IsIconic`, `GetWindowThreadProcessId`; the Tranche 6 DPI
  sources (whether frame bounds are physical pixels under per-monitor awareness).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L05 (closes).** Not complete if a window capture includes the invisible
  resize border, or the window list offers minimized, cloaked, fully occluded,
  or Eidetic overlay windows.
- **L07 (closes).** Not complete if `Tab` does not cycle region, window,
  fullscreen in that order.
- **L03 window part (preserves).** Window mode crops from the `FrozenFrame`.

### What to build

This tranche is user-facing.

- `WindowEnumerator` Win32 implementation: z-ordered top-level windows with
  `DWMWA_EXTENDED_FRAME_BOUNDS`, read at trigger time together with the frozen
  frame (D20). The filtering and occlusion computation is a platform-neutral
  function in `src/platform/` over plain window descriptions, so tests run on a
  fake window table; Win32 headers stay in `src/platform/win/`.
- `CaptureController::beginCapture` requests the window list with the frozen
  frame.
- `OverlayWindow` window mode: hover highlights the topmost listed window under
  the cursor (physical position through `DesktopGeometry`); one click captures
  its frame bounds from the `FrozenFrame`, including windows that span monitors.
- `Tab` order becomes region, window, fullscreen in the existing cycle function.

### Legacy artifacts to retire or demote

- The two-mode `Tab` cycle from Tranche 7 is extended in place; at tranche end,
  exactly one cycle function exists.

### Forbidden regressions

- `GetWindowRect` bounds.
- Capturing the window's own content with `PrintWindow` (D20 out of scope).
- Reading the window list at click time instead of trigger time.
- Scale arithmetic in `WindowEnumerator`.

### Environment and dependency baseline

- M-WIN-1 runs at 100% and 150% scaling on a Windows 11 machine.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 7 completion report.
- **Settled decisions and non-negotiables**: D20; the PRD "Out of scope" line on
  overlapped window content.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: region and fullscreen modes work; window mode is
  absent from the cycle.
- **Primary-goal lock**: L05 and L07 close.
- **Direct red-state repros**: capture a standard Windows 11 application window;
  the PNG has a desktop strip on the left, right, and bottom edges (L05).
- **Owner and invariant under repair**: `WindowEnumerator` alone produces the
  list of capturable windows and their frame bounds; consumers
  `CaptureController` and `OverlayWindow`; no consumer filters windows or reads
  window rectangles itself. Verification: fake-table filter tests and M-WIN-1.
- **Exact files or surfaces in scope**: `src/platform/` window filter,
  `src/platform/win/` `WindowEnumerator`, `CaptureController` request,
  `OverlayWindow` window mode, tests, M-WIN-1.
- **Exact files or surfaces out of scope**: other capture modes' behavior.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-WIN-1 executed at 100% and 150%.
- **Stop conditions**: the common stop conditions; plus frame bounds are not in
  physical pixels and need scale arithmetic outside `DesktopGeometry`.

### How to verify

- **Manual**: M-WIN-1: capture a Windows 11 application window at 100% and
  150%; inspect the edges for desktop pixels.
- **Automated**: filter tests over a fake table (minimized, cloaked, fully
  occluded, own-process, partly occluded kept); bounds tests using extended
  frame bounds; window-mode crop test over a synthetic `FrozenFrame`; overlay
  `Tab` order test.
- Negative: a filter using window rectangles fails the bounds test that supplies
  differing window and frame rectangles.

### Acceptance criteria

- [ ] Given a window with invisible resize borders, when captured in window mode,
  then the PNG equals the frozen-frame pixels inside the extended frame bounds.
- [ ] Given minimized, cloaked, fully occluded, and overlay windows, when the
  list is built, then none of them is offered.
- [ ] Given the overlay, when `Tab` is pressed three times from region, then the
  modes are window, fullscreen, region.

### User stories addressed

- User story 14: `Tab` cycles all three modes
- User story 15: hover highlight, no resize border
- User story 16: no minimized, cloaked, or occluded windows

## Tranche 10: Gallery grid and one-click re-copy

**Type**: AFK
**Blocked by**: Tranche 7

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: gallery, tile, thumbnail (the image inside a tile), day group,
  re-copy, last-captured time; never `card`, `cell`, `bucket`, or `item` for a
  tile.
- Upstream primary sources: `src/widgets/itemviews/qlistview.cpp` (uniform item
  sizes); `src/corelib/itemmodels/qabstractitemmodel.cpp`;
  `src/corelib/thread/qthreadpool.cpp`; FU10 accessibility sources;
  `qsystemtrayicon.cpp` (R17 message); `QTimeZone` documentation for injected
  time zones.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L14a (closes).** Not complete if a single left-click on a tile does anything
  but place the capture's flattened image on the clipboard without a menu,
  dialog, confirmation, or delay.
- **L40 (closes).** Not complete if tiles are not grouped by local calendar day
  of last-captured time, newest first, with time and dimensions on each tile, or
  if a re-surfaced capture stays in its old group.
- **L24 open and scroll part (establishes; closes in Tranche 12).** Not complete
  if `bench_gallery` with 5,000 captures shows more than 1 s from tray click to
  interactive (warm index), or thumbnail decoding on the UI thread.
- **L21 thumbnail part (closes).** Not complete if a pruned or deleted capture's
  thumbnail file remains.
- **L29 gallery part (establishes).** Closing the gallery hides it; the first
  close shows the R17 tray message.

### What to build

This tranche is user-facing. It completes the core capture-to-history-to-re-copy
loop.

- `HistoryModel` (`QAbstractItemModel`): presents `HistoryIndex::query` results
  as day groups ("Today", "Yesterday", dates) with an injected clock and time
  zone; updates on `CaptureStore` signals and on `rebuildProgress` (shows
  captures found so far). It never sorts or filters itself.
- `GalleryWindow`: `QListView` with uniform item sizes; a Capture button that
  hides the gallery and calls `beginCapture(Region, TriggerSurface::GalleryButton)`
  (TD11); single left-click calls `ClipboardPublisher::publish(id,
  PublishKind::Flattened)` immediately; arrow-key navigation; `Ctrl+C` re-copies
  the focused tile (TD17); accessible names for tiles and controls; close hides.
- `ThumbnailCache`: 256-device-pixel thumbnails of the flattened image (through
  `Flattener`) on a `QThreadPool` worker, stored in `cache/thumbnails/`;
  `invalidate` on `captureChanged`; removes the thumbnail file on
  `captureRemoved`.
- `TrayController` gains Open gallery.
- `bench_gallery` in `tests/bench/`: generates 5,000 captures, measures open time
  and scroll frame times; the keystroke budget is added in Tranche 12.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents: thumbnails rendered from the original,
  grouping in UTC or by file time, and a model-side sort or filter.

### Forbidden regressions

- Left-click that only selects, waits for a double-click interval, or copies the
  original.
- Synchronous decode in the delegate's paint path.
- Grouping by creation time.
- The gallery reading capture fields from index rows to write them back.

### Environment and dependency baseline

- `bench_gallery` runs on the reference mid-range SSD laptop named in
  `Docs/manual-matrix.md` (OQ4).

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 7 completion report.
- **Settled decisions and non-negotiables**: D05, D08, D27, D33; R14, R17;
  TD11, TD17.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: captures reach history and the clipboard; no
  window shows history.
- **Primary-goal lock**: L14a, L40, L21 thumbnail part close; L24 and L29 parts
  established.
- **Direct red-state repros**: left-click a tile of an annotated capture; the
  original is copied or the tile is only selected (L14a). Captures around local
  midnight fall into the wrong day group (L40).
- **Owner and invariant under repair**: `ThumbnailCache` alone produces
  thumbnails, from `Flattener` output; `HistoryModel` alone turns query results
  into day groups; `GalleryWindow` routes every copy through
  `ClipboardPublisher`. Forbidden: thumbnail rendering elsewhere, grouping
  elsewhere, clipboard writes from the gallery. Verification: L14a widget test,
  L40 model tests, off-thread assertion, G8 clipboard rule.
- **Exact files or surfaces in scope**: `src/ui/GalleryWindow.*`,
  `src/ui/HistoryModel.*`, `ThumbnailCache`, `TrayController` Open gallery,
  composition-root wiring, `tests/ui/`, `tests/bench/bench_gallery`.
- **Exact files or surfaces out of scope**: context menu (Tranche 11); search and
  curation (Tranche 12); viewer (Tranche 13).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; `bench_gallery` open and scroll results
  recorded.
- **Stop conditions**: the common stop conditions; plus the open or scroll budget
  is missed and cannot be met without moving a responsibility.

### How to verify

- **Manual**: open the gallery, click tiles, paste; check day headers around
  midnight with a changed system time zone.
- **Automated**: offscreen test clicking a tile of an annotated capture and
  comparing clipboard pixels to `Flattener::render`; model tests with injected
  clock and time zone including midnight boundaries and re-surface; thumbnail
  test asserting decode runs off the UI thread and that an annotated capture's
  thumbnail shows the shapes; thumbnail removal test on prune and delete; gallery
  button test asserting the gallery is hidden before the frame read and
  `beginCapture(Region, GalleryButton)`; close test asserting the process
  remains and the R17 message appears once; keyboard navigation and accessible
  name tests; `bench_gallery`.
- Negative: a thumbnail path that scales the original fails the annotated
  thumbnail comparison.

### Acceptance criteria

- [ ] Given an annotated capture, when its tile is left-clicked, then the
  clipboard holds its flattened image.
- [ ] Given a capture re-surfaced today from last week, when the model updates,
  then it appears first in "Today".
- [ ] Given 5,000 captures, when the gallery opens from the tray, then it is
  interactive within 1 s and no thumbnail decodes on the UI thread.
- [ ] Given a pruned capture, when pruning completes, then its thumbnail file is
  gone.

### User stories addressed

- User story 7: capture from the gallery button
- User story 26: day-grouped grid
- User story 27: single-click re-copy
- User story 30: 5,000 captures open in 1 s (open part)
- User story 40: keyboard navigation and re-copy key
- User story 41: accessible names (gallery)
- User story 65: closing the gallery hides it

## Tranche 11: Gallery context menu and export

**Type**: HITL
**Blocked by**: Tranche 10

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: menu commands Copy, Copy original, Open in default viewer, Save a
  copy, Reveal in file manager, Delete; flattened image; original PNG.
- Upstream primary sources: Microsoft Learn `IFileOperation`,
  `SHOpenFolderAndSelectItems`, and FU8 `ShellExecuteW`; Qt `QFileDialog`
  documentation.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L14b (closes).** Copy emits `Flattener::render` output.
- **L14d (closes).** Save a copy writes `Flattener::render` output as PNG.
- **L14e (closes).** Open in default viewer opens a temporary flattened PNG under
  `temp/`, never the history file; temporary files are removed at the next start.
- **L14f (closes).** Copy original emits the original and is present for
  annotated captures.
- **L23 (closes).** Delete moves the PNG and sidecar to the Recycle Bin with no
  confirmation.
- Tranche-specific non-completion condition: Save a copy can overwrite an
  original PNG when the user picks its path.

### What to build

This tranche is user-facing.

- Tile context menu (right-click and menu key) with the six commands; Copy and
  Copy original call `ClipboardPublisher::publish` with `Flattened` and
  `Original`.
- `ExportService::saveCopy(CaptureId, path)` and `openInDefaultViewer(CaptureId)`;
  temporary file names unique per open; `temp/` cleared at startup; `saveCopy`
  refuses a path inside the history folder.
- `ShellServices` Win32 functions: Recycle Bin through `IFileOperation`, reveal
  through `SHOpenFolderAndSelectItems` (the original PNG, D05), open through
  `ShellExecuteW`.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a `QFile::copy` of the original as an export
  path.

### Forbidden regressions

- Open in default viewer passing the history PNG path.
- Save a copy writing original bytes.
- Delete through `QFile::remove`, or Delete asking for confirmation.
- Context-menu code building `QMimeData`.

### Environment and dependency baseline

- M-DEL-1 runs on a Windows machine with the Recycle Bin enabled.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 10 completion report.
- **Settled decisions and non-negotiables**: D05, D25; Further notes on the
  Recycle Bin keeping unredacted content (documented in Tranche 14).
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: the gallery grid and left-click re-copy exist; no
  context menu or export.
- **Primary-goal lock**: L14b, L14d, L14e, L14f, L23 close.
- **Direct red-state repros**: Copy on an annotated capture pastes the original
  (L14b); the default viewer opens the history file (L14e); the deleted PNG is
  not in the Recycle Bin (L23).
- **Owner and invariant under repair**: `ExportService` alone writes flattened
  files outside history; `ShellServices` alone calls the shell; the context menu
  routes to `ClipboardPublisher`, `ExportService`, `ShellServices`, and
  `CaptureStore::moveToRecycleBin`. Verification: per-command tests below.
- **Exact files or surfaces in scope**: `GalleryWindow` context menu,
  `src/core/ExportService.*` (or `src/app/`, recorded), `src/platform/win/`
  shell functions, startup `temp/` cleanup, tests, M-DEL-1.
- **Exact files or surfaces out of scope**: curation commands (Tranche 12).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-DEL-1 executed.
- **Stop conditions**: the common stop conditions.

### How to verify

- **Manual**: M-DEL-1: delete a capture and restore it from the Recycle Bin.
- **Automated**: offscreen tests for Copy and Copy original comparing clipboard
  pixels; `saveCopy` test decoding the file and comparing to `Flattener::render`;
  `saveCopy` refusal test for a path inside `captures/`; `openInDefaultViewer`
  test with the fake `ShellServices` asserting a `temp/` path and flattened
  pixels, and removal at the next start; Delete test asserting both paths reach
  the fake `ShellServices` and no dialog appears; reveal test asserting the
  original path.
- Negative: an Open implementation that passes the history path fails the
  path assertion.

### Acceptance criteria

- [ ] Given an annotated capture, when Copy runs, then the clipboard holds the
  flattened image; when Copy original runs, then it holds the original.
- [ ] Given Save a copy to a user path, when the file is decoded, then it equals
  `Flattener::render` output.
- [ ] Given a chosen path equal to the original PNG, when Save a copy runs, then
  it refuses and the original is unchanged.
- [ ] Given Delete, when it runs, then no confirmation appears and the PNG and
  sidecar are in the Recycle Bin.

### User stories addressed

- User story 28: context-menu commands
- User story 29: deleted capture recoverable from the Recycle Bin
- User story 56: exported image flattened

## Tranche 12: Search, tags, notes, pins, and clear all

**Type**: AFK
**Blocked by**: Tranche 10

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: note (never `comment` or `caption`), pin (never `star` or
  `favorite`), clear all (never `reset` or `wipe`).
- Upstream primary sources: Qt `QMessageBox` documentation; the Tranche 3 SQLite
  sources for query performance.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L39 (closes).** The search box filters live by free text, tag, and date
  range through `HistoryIndex::query`.
- **L22 (closes).** Clear all shows a confirmation; cancel changes nothing.
- **L24 (closes).** `bench_gallery` per-keystroke re-filter within 100 ms at
  5,000 captures.
- Tranche-specific non-completion condition: the tag editor seeds its list from
  an index row instead of `CaptureStore::load`.

### What to build

This tranche is user-facing.

- Search box, tag filter, and date-range control that build a `HistoryQuery` and
  re-query `HistoryModel` on each change.
- Tag editor (gallery surface for tag normalization), note editor, pin toggle
  with a pinned indicator on tiles; each loads the capture through
  `CaptureStore::load` and writes through `setTags`, `setNote`, `setPinned`.
- Clear all command with a `QMessageBox` confirmation, calling
  `CaptureStore::clearAll`.
- `bench_gallery` keystroke measurement.
- Every control is keyboard-operable with an accessible name.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a `QSortFilterProxyModel` or other
  model-side filter from becoming a second search implementation.

### Forbidden regressions

- Client-side filtering of model rows.
- Tag normalization in the editor.
- Clear all without confirmation, or deleting pinned captures.

### Environment and dependency baseline

- Same reference laptop as Tranche 10 for the keystroke benchmark.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 10 completion report.
- **Settled decisions and non-negotiables**: D25, D32, D33; TD09.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: query filters exist in `HistoryIndex` (Tranche 3);
  no UI exposes them.
- **Primary-goal lock**: L22, L24, L39 close.
- **Direct red-state repros**: add note "invoice", type "INVO"; the capture is
  hidden (L39). Invoke clear all; captures vanish without a prompt (L22).
- **Owner and invariant under repair**: `HistoryIndex::query` alone filters;
  `CaptureStore::setTags` alone normalizes tags; consumers are the gallery
  controls; no control filters or normalizes. Verification: widget tests below
  and the Tranche 3 query tests.
- **Exact files or surfaces in scope**: `GalleryWindow` search and curation
  controls, `HistoryModel` query input, tests, `bench_gallery`.
- **Exact files or surfaces out of scope**: viewer tag editor (Tranche 13).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; keystroke benchmark recorded.
- **Stop conditions**: the common stop conditions; plus the 100 ms budget cannot
  be met with `HistoryIndex::query`.

### How to verify

- **Manual**: search, tag, note, pin, and clear all on a populated history.
- **Automated**: widget tests typing into the search box and asserting the model
  holds exactly the `HistoryIndex::query` result; tag-editor test entering
  `" Invoice "`, `"invoice"` and asserting one stored tag `Invoice` and that the
  editor read from `CaptureStore::load`; clear-all tests for confirm and cancel;
  pin test followed by clear all; keystroke benchmark.
- Negative: a proxy-model filter fails the test that compares model rows with a
  query using a non-ASCII case pair.

### Acceptance criteria

- [ ] Given note "invoice", when "INVO" is typed, then the capture is shown.
- [ ] Given clear all, when the user cancels, then no capture changes; when the
  user confirms, then unpinned captures and files are gone and pinned remain.
- [ ] Given 5,000 captures, when a key is typed in search, then the model
  re-filters within 100 ms.

### User stories addressed

- User story 30: search within 100 ms (keystroke part)
- User story 31: free-text search
- User story 32: tag filter
- User story 33: date-range filter
- User story 34: add and remove tags (gallery)
- User story 35: notes
- User story 36: pin (gallery)
- User story 38: clear all with confirmation

## Tranche 13: Viewer display and navigation

**Type**: AFK
**Blocked by**: Tranche 10

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: viewer (never `lightbox` or `image window`), edit mode (Tranche
  14), flattened image.
- Upstream primary sources: `src/widgets/graphicsview/` (`QGraphicsView`
  transforms); Qt "High DPI" (100% equals one original pixel per physical
  pixel); `QScreen::availableGeometry` documentation; FU10 accessibility
  sources.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L27 (closes).** Every viewer rule in the PRD lock item passes, including
  fit-to-window for a 7680 by 2160 capture on a 1920 by 1080 monitor and `Esc`
  focusing the tile.
- **L29 (closes).** Closing the viewer hides it; with L29's tray and gallery
  parts, closing any window leaves the process and the hotkey active.
- **L14c display part (establishes; closes in Tranche 14).** `Ctrl+C` at any zoom
  or pan emits the whole flattened image.
- Tranche-specific non-completion condition: 100% zoom shows more or fewer than
  one original pixel per physical screen pixel on a scaled monitor.

### What to build

This tranche is user-facing.

- `ViewerWindow::open(CaptureId, ViewerMode::Display)` from double-click,
  `Enter`, and a hover control on the tile; `closedOnCapture` makes the gallery
  focus the tile.
- Display of `Flattener::render` output (TD08); window sized to the image, capped
  at 80% of the work area; fit-to-window when larger; `F11` fullscreen with a
  dimmed backdrop and no chrome; zoom by `Ctrl`+wheel and `+` and `-`; spacebar
  toggles fit and 100%; drag-pan beyond fit; `←` and `→` follow the order the
  gallery currently shows; `Ctrl+C` calls `ClipboardPublisher::publish(id,
  Flattened)`.
- Viewer tag editor (second tag-normalization surface), through
  `CaptureStore::load` and `setTags`.
- Unsupported-shape indicator (R04 as amended by TD06).
- Close hides; accessible names.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents viewport grabs (`QGraphicsView::grab`) as a
  copy path.

### Forbidden regressions

- `Ctrl+C` copying the visible viewport or the original.
- Navigation order computed separately from `HistoryModel`.
- Opening at 100% when the capture exceeds the screen.

### Environment and dependency baseline

- Offscreen widget tests; one manual check on a 150% monitor for the 100% rule.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 10 completion report.
- **Settled decisions and non-negotiables**: D13, D26, D27; TD06, TD08.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: the gallery exists; no viewer.
- **Primary-goal lock**: L27, L29 close; L14c display part established.
- **Direct red-state repros**: open a 7680 by 2160 capture on a 1920 by 1080
  monitor; it opens at 100% (L27). Zoom to 400%, pan, `Ctrl+C`; the viewport is
  copied (L14c).
- **Owner and invariant under repair**: `ViewerWindow` alone implements viewer
  rules; it obtains pixels from `Flattener` and copies through
  `ClipboardPublisher`. Verification: one offscreen test per rule.
- **Exact files or surfaces in scope**: `src/ui/ViewerWindow.*`, gallery open
  and focus hooks, tests.
- **Exact files or surfaces out of scope**: edit mode (Tranche 14).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8.
- **Stop conditions**: the common stop conditions.

### How to verify

- **Manual**: open, zoom, pan, navigate, and `F11` on a 150% monitor; confirm
  100% is pixel-exact.
- **Automated**: offscreen tests, one per L27 rule; `Ctrl+C` tests at several
  zoom levels comparing to `Flattener::render`; viewer tag-editor normalization
  test; close test asserting the process remains.
- Negative: a viewport-grab copy fails the 400% comparison.

### Acceptance criteria

- [ ] Given a capture larger than the screen, when the viewer opens, then it is
  fit-to-window.
- [ ] Given zoom 400% and a pan, when `Ctrl+C` is pressed, then the clipboard
  holds the whole flattened image.
- [ ] Given `Esc`, when the viewer closes, then the capture's tile has focus.
- [ ] Given the viewer closed, when the hotkey is pressed, then the overlay
  appears.

### User stories addressed

- User story 34: tags from the viewer
- User story 41: accessible names (viewer)
- User story 42: open by double-click, `Enter`, hover control
- User story 43: 80% work-area cap
- User story 44: `F11` fullscreen
- User story 45: zoom and presets
- User story 46: pan
- User story 47: previous and next
- User story 48: `Ctrl+C` whole flattened image (display mode)
- User story 49: `Esc` returns to the tile
- User story 50: large capture opens fit-to-window
- User story 65: closing the viewer hides it

## Tranche 14: Edit mode and annotation

**Type**: AFK
**Blocked by**: Tranche 4, Tranche 13

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: edit mode, shape, annotation, redaction, redacted copy, flattened
  image; never `markup`, `layer`, `burn`, or `blur`.
- Upstream primary sources: `src/gui/util/qundostack.cpp` (limit zero means
  unlimited; `indexChanged`); `src/widgets/graphicsview/` (item selection and
  transforms); FU10 accessibility sources.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L10 (closes).** The file-hash test covers every `CaptureStore` mutation
  reachable from edit mode and Save redacted copy.
- **L11 (closes).** After restart, every shape type reloads as an editable,
  selectable `QGraphicsItem` with type, geometry, color, stroke width, and block size.
- **L12 (closes).** No undo limit; create, move, resize, recolor, change stroke
  width, change block size, and delete each have one `QUndoCommand` subclass.
- **L14c (closes).** `Ctrl+C` in edit mode emits `Flattener::render` of the
  current annotation.
- **L38 (closes).** Save redacted copy creates a second capture whose original
  PNG equals the flattened image; the first capture is byte-identical.
- Tranche-specific non-completion conditions: undo leaves the sidecar holding
  the undone state (TD14); the live pixelate display computes block means
  outside `Flattener` (TD08); an unknown shape type is lost after an edit.

### What to build

This tranche is user-facing.

- Edit mode in `ViewerWindow`: tools for arrow, rectangle outline, translucent
  highlight, pixelate; per-shape color and stroke width; pixelate block size
  with the minimum from the `Flattener` constant (TD05); select, move, resize,
  recolor, delete.
- `QUndoStack` with `setUndoLimit(0)`; one `QUndoCommand` subclass per
  operation type; `CaptureStore::setAnnotation` on every `indexChanged` (TD14),
  carrying preserved unknown shapes.
- Scene coordinates equal original physical pixels (R04).
- Live pixelate pixels from `Flattener` (TD08).
- Save redacted copy (TD13): `CaptureStore::addImage(Flattener::render(...),
  Origin::Eidetic, existing capture mode)`.
- User interface text and `Docs/` state that the original keeps unredacted
  content and that a deleted original stays in the Recycle Bin until emptied
  (D24, Further notes).

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a viewer-local pixelate implementation and a
  separate editor window (D26).

### Forbidden regressions

- Block means computed in a `QGraphicsItem` paint function.
- Saving only on push.
- Save redacted copy calling `setAnnotation` or changing the existing capture.
- Shapes stored in widget coordinates.

### Environment and dependency baseline

- Offscreen widget tests; restart tests use a temporary data root and a fresh
  process or fresh object graph.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 4 and Tranche 13
  completion reports.
- **Settled decisions and non-negotiables**: D07, D24, D26, D34; R04 as amended
  by TD06; TD05, TD08, TD13, TD14; original PNG never modified.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: the viewer displays and copies; no editing.
- **Primary-goal lock**: L10, L11, L12, L14c, L38 close.
- **Direct red-state repros**: draw each shape type, close, restart, reopen; a
  shape is missing or not selectable (L11). Perform 500 operations; undo stops
  early or skips a type (L12). Save a redacted copy; the existing PNG changed
  (L38).
- **Owner and invariant under repair**: `ViewerWindow` edit mode alone edits
  shapes and persists through `CaptureStore::setAnnotation`; `Flattener` alone
  computes flattened and pixelate pixels; `CaptureStore` alone writes.
  Verification: tests below and the L10 hash test.
- **Exact files or surfaces in scope**: `ViewerWindow` edit mode, shape scene
  classes, undo commands, Save redacted copy, tests, `Docs/` redaction note.
- **Exact files or surfaces out of scope**: text annotation (D07); the preview
  (Tranche 15).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8.
- **Stop conditions**: the common stop conditions; plus `QUndoStack` limit
  semantics differ from the PRD reading.

### How to verify

- **Manual**: annotate, undo, redo, save a redacted copy, inspect both captures.
- **Automated**: save-reload-select test for every shape type across a restart;
  500-operation undo and redo test with shape-list equality and sidecar equality
  after each undo; `Ctrl+C` in edit mode with shapes compared to
  `Flattener::render`; L38 test (two captures, first byte-identical, second
  equals the flattened image); L10 hash test across every edit-mode mutation;
  unknown-shape survival test; block-size minimum test reading the `Flattener`
  constant.
- Negative: a push-only save fails the sidecar-after-undo assertion.

### Acceptance criteria

- [ ] Given one shape of each type, when Eidetic restarts and the capture
  reopens, then each shape is selectable with its properties.
- [ ] Given 500 operations of every type, when undone to empty and redone, then
  the shape list and sidecar match each state.
- [ ] Given a capture with a pixelate shape, when Save redacted copy runs, then a
  new capture exists and the existing original PNG is byte-identical.
- [ ] Given a pixelate preview implemented in the viewer, when review runs, then
  the tranche is not complete.

### User stories addressed

- User story 48: `Ctrl+C` flattened in edit mode
- User story 51: draw four shape types
- User story 52: color, stroke width, block size
- User story 53: select, move, resize, recolor, delete
- User story 54: unbounded undo and redo
- User story 55: edit shapes months later
- User story 56: exported redaction unrecoverable
- User story 57: Save redacted copy
- User story 58: original PNG never changes

## Tranche 15: Post-capture preview

**Type**: HITL
**Blocked by**: Tranche 7, Tranche 14

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: preview (never `toast`, `popup`, or `notification`).
- Upstream primary sources: Microsoft Learn extended window styles
  (`WS_EX_NOACTIVATE`); `SetForegroundWindow` rules; FU3 `qwindowswindow.cpp`.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L37 (closes).** A preview appears after each capture while
  `preview/enabled` is true, does not activate, opens the viewer in edit mode
  when clicked, and can be turned off.
- **L26 (closes).** With the preview shown, the prior foreground application
  keeps keyboard focus; `Ctrl+V` immediately after capture lands there.

### What to build

This tranche is user-facing.

- `PreviewWindow`: non-activating (`ShellServices` sets `WS_EX_NOACTIVATE`;
  `Qt::WindowDoesNotAcceptFocus` and `Qt::WA_ShowWithoutActivating` as FU3
  confirms), placed per TD16, thumbnail from `ThumbnailCache`; a click calls
  `ViewerWindow::open(id, ViewerMode::Edit)`.
- `CaptureController::completeCapture` shows the preview after foreground
  restoration when `preview/enabled` is true.

### Legacy artifacts to retire or demote

- None exist.

### Forbidden regressions

- `raise` or `activateWindow` on the preview; activation on hover; a click that
  opens the gallery.

### Environment and dependency baseline

- M-FOC-1 runs on a Windows machine with a text editor.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 7 and Tranche 14
  completion reports.
- **Settled decisions and non-negotiables**: D12; TD16; no focus theft.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: captures restore focus; no preview.
- **Primary-goal lock**: L26, L37 close.
- **Direct red-state repros**: focus a text editor, capture, press `Ctrl+V`
  immediately; the paste misses (L26). Click the preview; the gallery opens
  (L37).
- **Owner and invariant under repair**: `PreviewWindow` alone shows the
  post-capture thumbnail; `ShellServices` alone applies Win32 window styles.
  Verification: tests below and M-FOC-1.
- **Exact files or surfaces in scope**: `src/ui/PreviewWindow.*`, controller
  call, `ShellServices` style function, tests, M-FOC-1.
- **Exact files or surfaces out of scope**: settings dialog toggle (Tranche 17).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-FOC-1 executed.
- **Stop conditions**: the common stop conditions; plus Qt cannot show a
  top-most window without activation on the pinned version.

### How to verify

- **Manual**: M-FOC-1 with the preview enabled.
- **Automated**: local integration test comparing `GetForegroundWindow` before
  trigger and after the preview appears, with a helper window; offscreen
  click-routing test; disabled-setting test asserting no preview.
- Negative: a preview shown with `show()` and `activateWindow()` fails the
  foreground comparison.

### Acceptance criteria

- [ ] Given a focused text editor, when a capture completes, then the editor is
  foreground and the preview is visible.
- [ ] Given the preview, when clicked, then the viewer opens in edit mode.
- [ ] Given `preview/enabled` false, when a capture completes, then no preview
  appears.

### User stories addressed

- User story 21: preview without focus
- User story 22: preview opens edit mode
- User story 23: preview can be turned off (setting)

## Tranche 16: Clipboard ingest

**Type**: HITL
**Blocked by**: Tranche 5, Tranche 7

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: ingest (never `import` or `sniff`), origin `clipboard`.
- Upstream primary sources: Microsoft Learn `AddClipboardFormatListener`;
  Microsoft Learn "Clipboard formats" (cloud clipboard and clipboard history
  formats; R08, U7); `qwindowsclipboard.cpp`; FU1 conversions; FU9 message-only
  windows; FU12 (runner session).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L16 (closes).** With ingest enabled, no `ClipboardPublisher` write
  (capture completion, re-copy, Copy original, viewer copy) causes a
  `CaptureStore` mutation.
- **L17 (closes).** Ingest is off on a fresh profile; with ingest on, content
  carrying the exclusion formats is not ingested.
- **L18 (closes).** With ingest on, an image another application places on the
  clipboard is filed with origin `clipboard`.

### What to build

This tranche is user-facing.

- `ClipboardWatcher` Win32 implementation: `AddClipboardFormatListener` on a
  message-only window; reports each change with the exclusion flags (R08 as
  verified against the Microsoft documentation).
- `ClipboardIngestor`: active only while `ingest/enabled` is true; discards
  content with the marker format (any value, TD10) or exclusion flags; reads the
  image; calls `CaptureStore::addImage(image, Origin::Clipboard, std::nullopt)`.
  It logs no clipboard content.
- Composition-root wiring and `setEnabled` on settings change.

### Legacy artifacts to retire or demote

- None exist. The tranche prevents a timer-based clipboard poll and a second
  inspector of clipboard changes.

### Forbidden regressions

- Ingest active for any interval before `Settings` is read.
- Matching the marker's value instead of its presence.
- Logging or caching clipboard pixels outside `CaptureStore`.

### Environment and dependency baseline

- Integration tests use a helper process that writes images to the clipboard;
  they run with the Windows platform plugin.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 5 and Tranche 7
  completion reports.
- **Settled decisions and non-negotiables**: D06, D11; R07, R08; TD10;
  privacy non-negotiables.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: every publish carries the marker; nothing watches
  the clipboard.
- **Primary-goal lock**: L16, L17, L18 close.
- **Direct red-state repros**: enable ingest, re-copy an old capture; it
  re-surfaces or appears twice (L16). With ingest on, place an image with the
  exclusion format; it is ingested (L17). Enable ingest, copy an image in a
  browser; history does not change (L18).
- **Owner and invariant under repair**: `ClipboardIngestor` alone decides whether
  a clipboard change becomes a capture; `ClipboardWatcher` alone receives
  clipboard notifications. The L16 test at the `ClipboardPublisher` API level is
  an exact proxy for every surface because G8 restricts clipboard writes to
  `ClipboardPublisher`. Verification: tests below.
- **Exact files or surfaces in scope**: `src/platform/win/` `ClipboardWatcher`,
  `ClipboardIngestor`, wiring, tests, `tests/helpers/` clipboard writer,
  M-ING-1.
- **Exact files or surfaces out of scope**: first-run and settings toggles
  (Tranche 17).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-ING-1 executed.
- **Stop conditions**: the common stop conditions; plus U7 shows that the
  exclusion formats are named differently or not documented.

### How to verify

- **Manual**: M-ING-1: `Win+Shift+S` and browser "Copy image" with ingest on and
  off.
- **Automated**: with ingest enabled, publish each `PublishKind` and
  `publishImage`; assert no `CaptureStore` mutation; helper writes an image with
  and without each exclusion format; fresh-profile test asserting no ingest;
  origin `clipboard` and `captureMode` null in the sidecar.
- Negative: an ingestor without the marker check fails the re-copy test.

### Acceptance criteria

- [ ] Given ingest enabled, when any publish kind runs, then history is
  unchanged.
- [ ] Given a fresh profile, when a browser copies an image, then history is
  unchanged.
- [ ] Given ingest enabled, when a helper writes an image, then a capture with
  origin `clipboard` appears.
- [ ] Given the exclusion format, when a helper writes an image, then history is
  unchanged.

### User stories addressed

- User story 61: browser and OS screenshot images ingested
- User story 62: excluded content not ingested
- User story 63: re-copy not duplicated

## Tranche 17: Application shell: single instance, command line, settings, first run

**Type**: AFK
**Blocked by**: Tranche 8, Tranche 15, Tranche 16

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: command-line flags `--capture` and `--hidden` (R09); settings keys
  from the `Settings` table.
- Upstream primary sources: `src/network/socket/qlocalserver.cpp` and
  `qlocalserver_win.cpp` (R10); Microsoft Learn Run and RunOnce registry keys
  (R13); FU8 `GetTokenInformation`; Qt `QCommandLineParser` documentation.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L28 (closes).** A second launch forwards its flags and exits; `--capture`
  triggers a capture in the running instance; `--hidden` shows no window.
- **L36 (closes).** The first run on a fresh profile shows one dialog that
  explains ingest (default off) and shows the hotkey with a one-click change; it
  does not appear after completion.

### What to build

This tranche is user-facing.

- `SingleInstance::claim(CommandLine)` with the per-user name from the current
  user's security identifier (R10, obtained through a platform function); the
  forwarded message carries a protocol version (D31); a forwarded launch without
  flags opens the gallery.
- `--capture [region|window|fullscreen]` calls
  `beginCapture(mode, TriggerSurface::CommandLine)`; `--hidden` starts in the
  tray.
- `SettingsDialog`: hotkey (through `HotkeyDialog`), ingest toggle with the
  retention explanation, preview toggle, history cap (applied through
  `CaptureStore::setHistoryCap`, TD03), start-at-login (default off; R13 Run
  value with `--hidden` through `ShellServices`; portable-build note).
- `FirstRunDialog` and `firstRun/completed`.
- `TrayController` gains Settings; menu order Capture, Open gallery, Settings,
  Quit.

### Legacy artifacts to retire or demote

- None exist.

### Forbidden regressions

- A second instance creating a tray icon or registering the hotkey before
  forwarding.
- `--capture` showing overlays without `beginCapture`.
- Dialogs constructing `QSettings` or declaring defaults.
- A Run-key write outside `ShellServices`.

### Environment and dependency baseline

- Integration tests launch two processes; `QtNetwork` is linked for
  `QLocalServer` only; G8 still restricts `QNetworkAccessManager`.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 8, 15, and 16
  completion reports.
- **Settled decisions and non-negotiables**: D06, D10, D22, D31; R09, R10, R13;
  TD03.
- **Authorization boundary**: common boundary; flag names and the forwarding
  protocol may change before v1.0.0 with its version field.
- **Current-state diagnosis**: every feature works; no single instance, flags,
  settings dialog, or first run.
- **Primary-goal lock**: L28 and L36 close.
- **Direct red-state repros**: launch twice; two tray icons appear (L28). Fresh
  profile; no dialog, or the dialog on every start (L36).
- **Owner and invariant under repair**: `SingleInstance` alone decides primary
  versus forwarded; `Settings` alone stores the choices; `CaptureController`
  alone starts captures. Verification: tests below.
- **Exact files or surfaces in scope**: `src/app/SingleInstance.*`, command-line
  parsing, `src/ui/SettingsDialog.*`, `src/ui/FirstRunDialog.*`, platform SID
  and Run-key functions, `TrayController` menu, tests.
- **Exact files or surfaces out of scope**: update check toggle (Tranche 18).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8.
- **Stop conditions**: the common stop conditions.

### How to verify

- **Manual**: launch twice; run `eidetic --capture window`; enable start-at-login
  and sign out and in.
- **Automated**: two-process test asserting the second exits after forwarding;
  `--capture` and `--hidden` forwarding tests; first-run tests on an empty and a
  completed data root; settings-dialog tests asserting each control writes its
  key through `Settings` and the cap change prunes; Run-key test through a fake
  `ShellServices`.
- Negative: a second instance that starts its own tray fails the two-process
  test's tray count assertion.

### Acceptance criteria

- [ ] Given a running instance, when Eidetic launches again, then the second
  process exits and the gallery of the first opens.
- [ ] Given `--capture fullscreen`, when forwarded, then `beginCapture(Fullscreen,
  CommandLine)` runs.
- [ ] Given a fresh profile, when Eidetic starts, then the first-run dialog shows
  ingest off and the hotkey, once.
- [ ] Given start-at-login enabled, when checked, then the Run value contains
  `--hidden`.

### User stories addressed

- User story 4: hotkey shown on first run
- User story 8: `eidetic --capture`
- User story 23: preview toggle in settings
- User story 37: history cap in settings
- User story 60: first-run ingest choice
- User story 66: second launch focuses the running instance
- User story 67: `--hidden`
- User story 68: start-at-login, off by default

## Tranche 18: Update check

**Type**: HITL
**Blocked by**: Tranche 17

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: update check; tray notification (not the preview).
- Upstream primary sources: GitHub REST "Get the latest release"; Qt
  `QNetworkAccessManager` documentation; FU11 `qnetworkproxy_win.cpp`;
  `QVersionNumber` documentation.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L30 (closes).** Not complete if the application makes any request other
  than the update check, checks more than once per 24 hours, or checks while the
  setting is off.

### What to build

This tranche is user-facing.

- `UpdateChecker(Settings&, Clock&)`: `maybeCheck` at startup and on a daily
  timer; the last-check time persisted in `Settings`; creates a
  `QNetworkAccessManager` only when a check is due and enabled; requests the
  GitHub latest-release endpoint for the repository chosen under OQ5 with a
  generic `User-Agent` of the form `Eidetic/<version>` and no identifiers;
  compares with the build version from Tranche 1; on a newer version, requests a
  tray notification linking the website download page (wording per OQ3).
- Settings-dialog toggle for the update check.

### Legacy artifacts to retire or demote

- None exist.

### Forbidden regressions

- Any other network client, any request at startup when disabled, automatic
  download (D14), headers that identify the machine or user.

### Environment and dependency baseline

- M-NET-1 uses a network monitor for at least one full day; it records any PAC,
  WPAD, or certificate-revocation traffic (FU11) and escalates it.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 17 completion report.
- **Settled decisions and non-negotiables**: D14; no telemetry.
- **Authorization boundary**: common boundary.
- **Current-state diagnosis**: no network code exists; G8 forbids
  `QNetworkAccessManager` everywhere except `UpdateChecker` files.
- **Primary-goal lock**: L30 closes.
- **Direct red-state repros**: run for a day with a network monitor; a request
  to any other endpoint appears, or the check runs with the setting off.
- **Owner and invariant under repair**: `UpdateChecker` alone makes network
  requests; G8 and M-NET-1 verify it.
- **Exact files or surfaces in scope**: `src/app/UpdateChecker.*`, settings
  toggle, tray notification, tests, M-NET-1.
- **Exact files or surfaces out of scope**: installers and site.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; M-NET-1 executed.
- **Stop conditions**: the common stop conditions; plus FU11 shows that Qt's
  proxy configuration performs an extra request that cannot be disabled
  without the project owner's decision.

### How to verify

- **Manual**: M-NET-1 with the setting on and off.
- **Automated**: scheduling tests with an injected clock (no check within
  24 hours; no check when disabled; no `QNetworkAccessManager` constructed when
  disabled); version comparison tests; notification test with a fake response;
  G8 rule.
- Negative: a checker that constructs its client at startup fails the disabled
  test.

### Acceptance criteria

- [ ] Given the setting off, when Eidetic runs, then no network client is
  constructed.
- [ ] Given a check within the last 24 hours, when `maybeCheck` runs, then no
  request is made.
- [ ] Given a newer release, when the check completes, then a tray notification
  links the download page and nothing is downloaded.

### User stories addressed

- User story 71: update notification
- User story 72: update check can be turned off

## Tranche 19: Packaging, licensing, and release workflow

**Type**: HITL
**Blocked by**: Tranche 18

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: "screenshot" is allowed in package descriptions only.
- Upstream primary sources: Inno Setup documentation
  (`https://jrsoftware.org/ishelp/`); Qt "Qt for Windows deployment"; Qt LGPL
  obligations; SignPath Foundation terms; FU13 Qt CMake deployment functions;
  GitHub Actions release documentation (FU12).
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L31 (closes).** M-PORT-1: the portable build writes nothing outside its
  folder; the installed build writes data only under `%LOCALAPPDATA%\Eidetic`.
- **L33 (closes).** Release artifacts contain `LICENSE` and a complete
  `THIRD-PARTY-NOTICES.md`; Qt is dynamic; no GPL code or GPL-only Qt module.
- **L34 artifacts part (establishes; closes in Tranche 21).** The release
  workflow produces the installer and the portable zip.

### What to build

This tranche is release-focused.

- `packaging/inno/eidetic.iss`: per-user install without administrator rights
  (D30), from `windeployqt` output; Start-menu shortcut; uninstaller keeps the
  data root unless the user selects removal (R15) and removes the start-at-login
  Run value if present.
- `packaging/portable/`: zip with `eidetic.portable` and an empty `data/`.
- Stable asset names without version numbers (for example
  `Eidetic-Setup-x64.exe`, `Eidetic-portable-x64.zip`) so that Tranche 20 can
  fall back to the `releases/latest/download/` URL.
- Tag-triggered release workflow: Release build, deployment, installer, zip,
  SHA-256 checksums, draft GitHub release.
- `THIRD-PARTY-NOTICES.md` checked against the shipped DLLs; CI check that both
  license files are in each artifact.
- SignPath application (D15); if not approved, unsigned artifacts and SmartScreen
  instructions in `README.md`.

### Legacy artifacts to retire or demote

- None exist.

### Forbidden regressions

- An installer that requests elevation, writes to `Program Files`, or deletes
  the data root by default.
- Statically linked Qt in any artifact.
- Publishing a non-draft release from CI without the project owner.

### Environment and dependency baseline

- Release builds use the same Qt pin; Inno Setup version pinned in the workflow.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 18 completion report.
- **Settled decisions and non-negotiables**: D09, D15, D17, D30, D36; R13, R15;
  OQ5 identity.
- **Authorization boundary**: common boundary; publication of artifacts is the
  project owner's action.
- **Current-state diagnosis**: the application is feature-complete; no
  packaging.
- **Primary-goal lock**: L31 and L33 close; L34 artifacts established.
- **Direct red-state repros**: run the portable build from a USB folder; files
  appear in `%LOCALAPPDATA%\Eidetic` or `%APPDATA%` (L31). A release zip
  without the Qt LGPL notice (L33).
- **Owner and invariant under repair**: the release workflow alone produces
  release artifacts; `THIRD-PARTY-NOTICES.md` alone lists dependencies.
  Verification: artifact-content CI check and M-PORT-1.
- **Exact files or surfaces in scope**: `packaging/inno/`, `packaging/portable/`,
  release workflow, `THIRD-PARTY-NOTICES.md`, `README.md` SmartScreen section,
  M-PORT-1, M-PKG-1.
- **Exact files or surfaces out of scope**: package-manager manifests (Tranche
  21); site (Tranche 20).
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; artifact-content check; M-PORT-1 and M-PKG-1
  executed.
- **Stop conditions**: the common stop conditions; plus a shipped DLL has a
  license incompatible with MIT distribution.

### How to verify

- **Manual**: M-PORT-1 with a file-system monitor; M-PKG-1 install and uninstall
  with and without data removal.
- **Automated**: release workflow on a pre-release tag lists both artifacts and
  checksums; artifact-content check for `LICENSE` and `THIRD-PARTY-NOTICES.md`;
  check that no Qt static library is linked.
- Negative: an artifact without `THIRD-PARTY-NOTICES.md` fails the content
  check.

### Acceptance criteria

- [ ] Given the portable zip, when run from a removable drive, then no file
  appears outside its folder.
- [ ] Given the installer, when run without administrator rights, then it
  installs per user; when uninstalled without the removal option, then the data
  root remains.
- [ ] Given a release artifact, when inspected, then `LICENSE` and
  `THIRD-PARTY-NOTICES.md` are present and match the shipped DLLs.

### User stories addressed

- User story 69: installed data location (packaged)
- User story 70: portable data location (packaged)
- User story 76: SmartScreen instructions in the README
- User story 77: uninstall keeps history by default

## Tranche 20: Website

**Type**: HITL
**Blocked by**: Tranche 19

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory).
- Vocabulary: "screenshot" is allowed on the website.
- Upstream primary sources: GitHub REST "Get the latest release"; FU12 GitHub
  Pages documentation and the `releases/latest/download/` redirect.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L35 (closes).** A Windows visitor sees a primary button linking the latest
  installer file and a secondary portable link; a macOS visitor sees "coming
  soon"; no visitor navigates version numbers.

### What to build

This tranche is user-facing (distribution).

- `site/`: static page, platform-detection function, latest-release query with
  fallback to `releases/latest/download/<stable asset name>`, macOS "coming
  soon" state, other-platform state (TD18), SmartScreen instructions (story 76),
  no analytics or third-party assets (TD18).
- GitHub Pages deployment workflow (domain per OQ6).

### Legacy artifacts to retire or demote

- None exist.

### Forbidden regressions

- A primary button that links a release page; analytics or trackers.

### Environment and dependency baseline

- The detection function's tests run in CI without network access.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; Tranche 19 completion report.
- **Settled decisions and non-negotiables**: D17, D18; TD18; OQ6.
- **Authorization boundary**: common boundary; site publication is the project
  owner's action.
- **Current-state diagnosis**: artifacts exist with stable names; no site.
- **Primary-goal lock**: L35 closes.
- **Direct red-state repros**: open the site on Windows; the button links a
  release page (L35).
- **Owner and invariant under repair**: the detection function in `site/` alone
  decides the visitor's platform state. Verification: tests below.
- **Exact files or surfaces in scope**: `site/`, Pages workflow.
- **Exact files or surfaces out of scope**: the application.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; site tests.
- **Stop conditions**: the common stop conditions.

### How to verify

- **Manual**: open the deployed site on Windows and macOS.
- **Automated**: detection tests with Windows and macOS user-agent strings and
  `navigator.userAgentData` values; link test with a mocked API response and
  with a failing API asserting the fallback URL.
- Negative: a link to `/releases/tag/...` fails the installer-file assertion.

### Acceptance criteria

- [ ] Given a Windows user agent, when the page loads, then the primary button
  links the installer file and a secondary link names the portable build.
- [ ] Given a macOS user agent, when the page loads, then "coming soon" appears.
- [ ] Given an API failure, when the page loads on Windows, then the button links
  the stable `latest/download` installer URL.

### User stories addressed

- User story 73: one download button on Windows
- User story 74: macOS coming soon
- User story 76: SmartScreen instructions on the website

## Tranche 21: Release v1.0.0, package-manager channels, and contract freeze

**Type**: HITL
**Blocked by**: Tranche 19, Tranche 20

### Governance and required reading

- Read line by line, at the repository root: the 12 governance documents listed
  in Tranche 2 (`STYLE-agent-language.md` mandatory), with `STYLE-git.md`
  release-branch steps performed by the project owner.
- Vocabulary: "screenshot" is allowed in package descriptions.
- Upstream primary sources: winget manifest documentation; Scoop app manifests;
  Chocolatey package creation; FU15 submission and moderation rules.
- Pass forward as in Tranche 1.

### Primary-goal lock

- **L34 (closes).** v1.0.0 has a per-user installer, a portable zip, a
  published winget manifest, a Scoop manifest, and a Chocolatey package.
- Tranche-specific non-completion conditions: the sidecar fixtures are not
  frozen as the compatibility baseline; any manual matrix row is unexecuted on
  the release build without a recorded reason.

### What to build

This tranche is release-focused.

- Final full gate run and full manual matrix pass on the release candidate.
- Release branch, tag, and publication by the project owner (OneFlow).
- `packaging/winget/`, `packaging/scoop/`, `packaging/chocolatey/` manifests;
  `winget validate`, Scoop manifest checks, `choco pack`; submissions approved
  by the project owner.
- `tests/fixtures/sidecars/` frozen as the v1.0.0 baseline; a `Docs/` page lists
  the external contracts frozen at v1.0.0 (sidecar schema 1, layout version,
  settings keys, command-line flags, forwarding protocol version).
- `README.md` installation section.

### Legacy artifacts to retire or demote

- Pre-release fixture variants that do not match schema 1 as shipped are
  removed or renamed so that the baseline set is unambiguous.

### Forbidden regressions

- Changing any external contract during this tranche without approval.
- Agent-performed tags, pushes, or package submissions.

### Environment and dependency baseline

- Release build from the pinned Qt and Inno Setup versions; freshly installed Windows 10
  22H2 and Windows 11 machines for M-PKG rows.

### Handoff packet

- **Active authorities**: the 12 root governance documents; the parent PRD;
  this plan.
- **Parent documents**: the parent PRD; this plan; all earlier completion
  reports.
- **Settled decisions and non-negotiables**: D03, D15, D16, D31; the migration
  obligations from v1.0.0.
- **Authorization boundary**: publication actions belong to the project owner.
- **Current-state diagnosis**: artifacts, site, and the application exist;
  nothing is published.
- **Primary-goal lock**: L34 closes; every earlier lock item re-verified.
- **Direct red-state repros**: `winget install` for the package identifier finds
  nothing (L34).
- **Owner and invariant under repair**: the manifests in `packaging/` are the
  only channel definitions; the fixture set is the only compatibility baseline.
- **Exact files or surfaces in scope**: `packaging/winget/`, `packaging/scoop/`,
  `packaging/chocolatey/`, fixtures, contract page in `Docs/`, `README.md`,
  M-PKG-2 to M-PKG-4.
- **Exact files or surfaces out of scope**: features; macOS.
- **Required upstream primary sources**: listed under "Governance and required
  reading".
- **Green-state gates**: G1 to G8; the full manual matrix recorded.
- **Stop conditions**: the common stop conditions; plus a channel rejects the
  package for a reason that needs a product change.

### How to verify

- **Manual**: M-PKG-2 to M-PKG-4 on freshly installed machines; full manual matrix.
- **Automated**: release workflow output; `winget validate`; Scoop checks;
  `choco pack`; fixture-load test.
- Negative: a fixture-load test that skips the frozen set fails when a frozen
  fixture is removed.

### Acceptance criteria

- [ ] Given the published release, when `winget`, Scoop, and Chocolatey install
  Eidetic, then each installs v1.0.0.
- [ ] Given the frozen fixtures, when the suite runs, then every fixture loads
  and unknown fields survive a write.
- [ ] Given a manual matrix row, when the tranche completes, then its result on
  the release build is recorded.

### User stories addressed

- User story 75: install with winget, Scoop, or Chocolatey
- User story 76: SmartScreen instructions in the README
