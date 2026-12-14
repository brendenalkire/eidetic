---
date-created: 2026-12-12T00:03:24
workflow-instrument: PRD
workflow-status: Approved
workflow-agent-thread-id: claude-code/18f7b64b-c6a7-4269-bd6f-2b090d9e1879
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
---

# PRD: Eidetic Windows v1

## User statement

The user supplied the feature specification below and stated:

> I have done most of this is 'eidetic-features.md'

The feature specification at `Docs/eidetic-features.md` is the user statement by
incorporation. It is reproduced verbatim so that later edits to that file
cannot silently change this PRD's input. Where an interview decision in this
PRD supersedes a line of the specification, the section "Implementation
decisions" names the superseded line.

````markdown
# Eidetic — Feature Specification

Input for PRD generation. This document describes **what the app does**, not how
it is built or in what order. Sequencing, architecture, and milestones are
deliberately absent.

Eidetic is a free, open-source screenshot tool for Windows and macOS. Its
premise: the built-in snipping tools capture well and remember nothing. Eidetic
keeps every capture in a searchable, browsable history you can re-copy from
with one click.

Prior art it competes with: Windows Snipping Tool, ShareX, Greenshot,
Flameshot, Lightshot (Windows); CleanShot X, Shottr, Snagit (macOS).
The differentiator is persistent history plus annotation, not capture itself.

---

## 1. Capture

**Invocation**

- A configurable global hotkey puts the user directly into region selection.
  No window appears first, no "New" button. Default `Ctrl+Alt+S`.
- The hotkey works regardless of which application has focus, including when
  Eidetic has no visible window.
- Hotkey conflicts with other applications are detected at registration and
  surfaced to the user rather than failing silently.
- Capture can also be triggered from the tray menu, from the app window, and
  from the command line against an already-running instance.

**The selection overlay**

- On trigger, the entire desktop is captured to memory and displayed frozen and
  dimmed. Animations, hover states, and open menus cannot move mid-capture.
- The user drags a rectangle; the selected region shows undimmed at full
  brightness while the rest stays dark.
- Live pixel dimensions display beside the selection as it is drawn.
- `Esc` or right-click cancels. A click without a drag cancels.
- Spans all monitors as one surface, including monitors at different scaling
  factors and monitors positioned left of or above the primary display.

**Capture modes**

Three modes, cycled with `Tab` while the overlay is open. The active mode is
indicated on screen.

| Mode | Behavior |
| --- | --- |
| Region | Drag a rectangle. The default. |
| Window | Hovering highlights the window under the cursor; one click captures it. Uses true visible frame bounds, not the window rect with its invisible resize borders. Minimized and fully occluded windows are not offered. |
| Fullscreen | One click captures the entire monitor under the cursor. |

**On completion**

Every capture simultaneously goes to the clipboard and is saved to disk. There
is no "do you want to save this" step, and no capture is ever lost to a
clipboard overwrite.

---

## 2. History and gallery

**Persistence**

- Each capture is written as a PNG plus a metadata record holding its
  timestamp, pixel dimensions, content hash, tags, pinned state, and any
  annotations.
- History survives restarts and updates.
- If the metadata store is deleted or corrupted, it rebuilds itself from the
  PNG files on disk. Losing the index must never mean losing captures.

**Browsing**

- A thumbnail grid, newest first, with timestamp and dimensions on each tile.
- **A single left-click on a thumbnail puts that capture back on the
  clipboard.** This is the app's most-used interaction and should need no
  menu, no dialog, and no confirmation.
- The grid stays responsive with thousands of items.
- Right-click on a tile offers: copy, open in the default viewer, save a copy
  to a chosen location, reveal in file manager, and delete.

**Finding things**

- A live search box filters by free text, tag, and date range.
- Captures can be tagged, with multiple tags per capture.
- Captures can be pinned. Pinned captures are excluded from both "Clear all"
  and from automatic trimming.
- History is capped at a configurable number of captures; the oldest unpinned
  items are pruned when the cap is exceeded.
- "Clear all" deletes the history and the underlying files, after confirmation,
  and leaves pinned items alone.

---

## 3. Viewer

A thumbnail is enough to recognize a capture and not enough to read one. The
viewer is how a user actually looks at something they saved.

- Opens by double-click, by `Enter` on a selected tile, or from a control that
  appears on hover.
- **Windowed mode**: a resizable window sized to the image, capped at 80% of
  the available work area.
- **Fullscreen mode**: toggled with `F11`, with a dimmed backdrop and no chrome.
- Zoom with `Ctrl` + scroll wheel, or `+` / `-`. Two presets, fit-to-window and
  100%, toggled with the spacebar.
- Pan by dragging, once zoomed beyond fit.
- `←` and `→` move to the previous and next capture without leaving the viewer.
- `Ctrl+C` copies whatever is currently displayed.
- `Esc` closes and returns focus to that capture's tile in the gallery.
- A capture larger than the screen opens fit-to-window, never at 100%.

---

## 4. Annotation

- Tools: arrow, rectangle outline, translucent highlight, and pixelate for
  redaction.
- Each shape carries its own color and stroke width.
- **Annotations are non-destructive.** Shapes are stored alongside the capture,
  not burned into it. Reopening an annotated capture restores the shapes as
  editable objects, indefinitely.
- Undo and redo, unbounded within an editing session.
- Copying or exporting an annotated capture produces a flattened image. The
  original PNG on disk is never modified.
- Redaction is the one exception to non-destructive: on export, pixelate
  genuinely resamples the underlying region rather than drawing an opaque shape
  over it, so the hidden content cannot be recovered from the exported file.

---

## 5. Clipboard behavior

- Captures are placed on the clipboard in multiple formats so they paste
  correctly into browsers, chat clients, office suites, and image editors
  alike. A capture that pastes as a black rectangle in one common application
  is a defect, not a quirk.
- Optionally, images copied by *other* applications — the OS screenshot
  shortcut, "copy image" in a browser — are also filed into the history. This
  makes the gallery a general image-clipboard history rather than only a record
  of Eidetic's own captures.
- Duplicate images are detected by content hash and not stored twice.

---

## 6. Application shell

- Lives in the system tray and runs in the background. The hotkey works whether
  or not a window is open.
- Closing the window hides it to the tray; it does not quit. Quitting is an
  explicit action from the tray menu.
- Single instance. Launching the app again focuses the running copy rather than
  starting a second one.
- Command line: a flag to trigger a capture in the running instance (so users
  can bind their own OS-level shortcut), and a flag to start hidden in the tray.
- Optional start-at-login.
- The hotkey is user-configurable through a capture-the-combination dialog.
- Settings and history live in the user's standard per-user application data
  location.
- Returning the app to view after a capture must not steal keyboard focus from
  whatever application the user is about to paste into.

---

## 7. Platform and distribution

- **Windows first**, then macOS. The macOS build must handle the screen
  recording permission prompt gracefully, including the case where permission
  is denied or not yet granted.
- Distributed from a project website with a prominent download button that
  detects the visitor's platform. Version numbers and release pages are
  plumbing the user should not have to navigate.
- Also published through the platform package managers users of this kind of
  tool actually use.
- Free and open source under MIT.
- **No account. No telemetry. No cloud storage.** The only network request the
  application makes is an update check, at most once a day, which can be turned
  off.
- Captures never leave the user's machine unless the user moves them.

---

## 8. Out of scope

Named here so a PRD does not quietly adopt them:

| Not building | Reason |
| --- | --- |
| OCR / text extraction | Wanted eventually, not in the first release |
| Scrolling-window capture | Requires scroll injection and image stitching |
| GIF or video capture | A different pipeline; arguably a different product |
| Cloud sync and share links | Requires hosting, accounts, and a privacy policy |
| Paid tiers, licensing, activation | The project is free; no revenue machinery |

---

## 9. Undecided

These are genuinely open. A PRD should surface them as decisions, not invent
answers for them.

1. **Does capturing other applications' clipboard images default to on or
   off?** On is more useful; off is more honest about a tool that would
   otherwise silently retain everything a user copies.
2. **Is text annotation included?** It is the most-requested markup tool and
   the one that drags in font selection, input-method handling, and
   hit-testing on rotated text.
3. **Flat gallery or grouped by day?** Flat is simpler; grouping becomes
   obviously right somewhere past a few hundred captures.
4. **Portable executable, installer, or both?** An installer makes package
   managers and start-at-login cleaner. A portable build is friendlier on
   locked-down lab and library machines.
5. **Minimum OS versions.** Needs fixing before any capture API is chosen.
````

## Problem statement

### User-facing problem

The capture tools built into Windows capture an image and then forget it. The
image lives only on the clipboard until the next copy overwrites it. A user who
needs an image from 10 minutes ago must capture it again, if the screen
content still exists. Third-party tools add saving and annotation, but they
treat history as a folder of files rather than as a searchable, one-click
re-copy surface, and they often stop the user with save dialogs.

Eidetic must make every capture permanent, findable, and re-copyable with one
click, add non-destructive annotation with unrecoverable redaction, and do so
without accounts, telemetry, cloud storage, or focus theft.

### Architectural problem

The repository is greenfield. It contains no code. The architectural problem is
therefore to choose responsibilities before code exists, so that the following
cross-cutting semantics each have exactly one implementation:

- the image a capture emits to the clipboard or to a file, which at least eight
  surfaces consume
- the mutation of history on disk, which at least 12 operations perform
- the mapping between overlay coordinates and physical monitor pixels across
  monitors at different scaling factors and negative coordinates
- the filter that keeps Eidetic from ingesting its own clipboard writes
- the resolution of the data location for installed and portable builds
- the platform boundary that lets a later macOS PRD add a new implementation of
  the platform interfaces without redesigning the core

If any of these semantics is implemented separately at several sites, the
product will drift: one copy surface will emit the original while another emits
the flattened image, one deletion path will remove a pinned capture, or one
coordinate path will offset captures on a 150% monitor placed left of the
primary display. This PRD assigns each semantic to one named module before the
first tranche begins.

## Target outcome

When the work is complete, the following statements are true:

- Eidetic v1.0.0 for Windows 10 22H2 and Windows 11 (x64) is published on
  GitHub Releases as a per-user Inno Setup installer and a portable zip, and
  through winget, Scoop, and Chocolatey.
- A static website in `site/` detects the visitor's platform and links the
  latest Windows installer and portable build without exposing version
  navigation.
- Pressing the global hotkey (default `Shift+F11`) shows the frozen, dimmed
  overlay across all monitors within 150 ms on the reference two-monitor 4K
  setup, in region mode, with no intermediate window.
- Every completed capture is written to disk as an original PNG and a sidecar,
  placed on the clipboard in multiple formats, and announced by a
  non-activating preview, without taking keyboard focus from the foreground
  application.
- The gallery shows history grouped by day, newest first, and a single
  left-click on a tile re-copies the capture's flattened image.
- The viewer displays, zooms, pans, navigates, and, in edit mode, annotates
  captures with arrow, rectangle, highlight, and pixelate shapes, with unbounded
  undo and redo per session.
- Every copy or export surface emits the flattened image produced by the single
  `Flattener` implementation, except "Copy original".
- Deleting or corrupting the index loses no capture, tag, pin, note, or
  annotation.
- The application makes no network request other than the optional, at most
  daily, update check.
- The core library (`eidetic_core`) and the UI code contain no Win32 calls; all
  platform calls sit behind interfaces in `src/platform/`, and the core library
  builds and passes its tests on a macOS CI runner.
- The applicable governance documents are present at the repository root, and
  the codebase follows them.

## Primary-goal lock

Each lock item below is a separate non-completion condition. Greenfield work
has no historical bug; each red-state repro therefore names the equivalent
failure shape that the verification artifact must fail. "Tranche family" names
the group of tranches expected to close the item; the tranche document assigns
the exact tranche.

### L01 Hotkey enters region selection directly

- **Not complete if:** pressing the hotkey shows any window other than the
  overlay, requires a "New" action, or does nothing while Eidetic has no visible
  window.
- **Red-state repro:** with the gallery closed and another application focused,
  press `Shift+F11`; a gallery window, a tray menu, or nothing appears.
- **Closed by:** `HotkeyService` (Win32 implementation) and
  `CaptureController::beginCapture`; tranche family Capture.
- **Verification artifact:** integration test that posts the registered hotkey
  message to the `HotkeyService` window and asserts that
  `CaptureController::beginCapture(CaptureMode::Region, TriggerSurface::Hotkey)`
  runs and the overlay windows become visible with no other top-level Eidetic
  window shown; manual matrix row M-HK-1 (hotkey with gallery hidden, with
  another application focused).

### L02 Hotkey conflict is surfaced, not silent

- **Not complete if:** a failed hotkey registration leaves the user without a
  visible explanation and a path to rebind.
- **Red-state repro:** start a helper process that registers `Shift+F11` first,
  then start Eidetic; Eidetic starts without telling the user that the hotkey is
  unavailable.
- **Closed by:** `HotkeyService::registerBinding`, which returns a
  `HotkeyRegistrationResult` with the failure reason, and
  `CaptureController`, which routes the failure to the conflict notification and
  `HotkeyDialog`; tranche family Capture.
- **Verification artifact:** integration test with a helper process holding the
  binding; asserts a `HotkeyRegistrationResult::Conflict` and that the conflict
  notification is raised; manual matrix row M-HK-2.

### L03 Overlay shows a frozen frame

- **Not complete if:** any pixel the overlay displays or the capture crops comes
  from the live desktop instead of the frozen frame.
- **Red-state repro:** open a context menu with a fade-out animation and an
  animated window, trigger a capture, then drag a selection; the menu
  disappears or the animation moves under the selection, or the resulting PNG
  differs from what the overlay displayed.
- **Closed by:** `ScreenGrabber::grabFrozenFrame` and
  `CaptureController`, which crops only from the `FrozenFrame` it received;
  tranche family Capture.
- **Verification artifact:** unit test that feeds a synthetic `FrozenFrame` to
  the crop path and asserts the output pixels equal the frozen-frame pixels
  for region, window, and fullscreen modes; manual matrix row M-OV-1
  (animated window plus open menu).

### L04 Mixed-DPI and negative-coordinate monitors map exactly

- **Not complete if:** a capture on any monitor, at any scaling factor, at any
  position relative to the primary display, is offset, scaled, cropped, or
  contains black regions relative to the selection the overlay displayed.
- **Red-state repro:** primary monitor at 100%, second monitor at 150% placed
  left of the primary (negative X), third at 200% above the primary (negative
  Y); select a 200 by 100 physical-pixel region on each; the PNG is shifted,
  resized, or partly black.
- **Closed by:** `DesktopGeometry`, the single authoritative mapping between
  overlay widget coordinates and physical virtual-desktop pixels; tranche
  family Capture.
- **Verification artifact:** `DesktopGeometry` unit tests over synthetic
  monitor layouts (the layout in the repro, plus a selection that crosses two
  monitors with different scaling factors) asserting exact physical rectangles;
  manual matrix rows M-DPI-1 to M-DPI-3 on real hardware.

### L05 Window mode uses visible frame bounds

- **Not complete if:** a window capture includes the invisible resize border,
  or the window list offers minimized, cloaked, fully occluded, or Eidetic's own
  overlay windows.
- **Red-state repro:** capture a standard Windows 11 application window in
  window mode; the PNG contains a strip of the desktop behind the window on the
  left, right, and bottom edges (the `GetWindowRect` border).
- **Closed by:** `WindowEnumerator` (Win32 implementation), which reads
  `DWMWA_EXTENDED_FRAME_BOUNDS` and `DWMWA_CLOAKED` and snapshots z-order at
  trigger time; tranche family Capture.
- **Verification artifact:** unit test of the `WindowEnumerator` filtering and
  bounds logic over a fake window table; manual matrix row M-WIN-1 inspecting
  the captured edges at 100% and 150% scaling.

### L06 Fullscreen mode captures the monitor under the cursor

- **Not complete if:** fullscreen mode captures the virtual desktop, the
  primary monitor, or a monitor other than the one under the cursor.
- **Red-state repro:** with the cursor on a secondary monitor, click in
  fullscreen mode; the PNG is the primary monitor or all monitors.
- **Closed by:** `DesktopGeometry::screenAt` and `CaptureController`; tranche
  family Capture.
- **Verification artifact:** unit test over synthetic layouts; manual matrix
  row M-FS-1.

### L07 Selection gestures follow the specification

- **Not complete if:** `Esc`, right-click, or a click without a drag in region
  mode produces a capture; `Tab` does not cycle region, window, fullscreen; the
  active capture mode is not shown; live pixel dimensions are not shown while
  dragging.
- **Red-state repro:** in region mode, click once without dragging; a 0 by 0
  or 1 by 1 capture is stored.
- **Closed by:** `OverlayWindow` and `CaptureController`; tranche family
  Capture.
- **Verification artifact:** offscreen widget tests driving `QTest` mouse and
  key events into `OverlayWindow`, asserting cancel versus capture outcomes,
  mode cycling, and the dimension label text in physical pixels.

### L08 Every capture reaches disk and clipboard

- **Not complete if:** any completed capture exists only on the clipboard, only
  on disk, or depends on a save prompt; or a disk write failure is not shown to
  the user.
- **Red-state repro:** complete a capture, then copy text in another
  application; the capture is absent from history. Separately, make the
  captures folder read-only and capture; the failure is silent.
- **Closed by:** `CaptureController::completeCapture`, which calls
  `CaptureStore::addImage` and then `ClipboardPublisher::publish` with the
  result; tranche family History.
- **Verification artifact:** integration test that drives a capture through the
  test trigger, asserts the original PNG and sidecar exist and the clipboard
  holds the payload, overwrites the clipboard, and asserts the capture remains
  in `HistoryIndex` results; a failure-injection test with an unwritable folder
  asserting a user-visible error signal.

### L09 Index loss loses nothing

- **Not complete if:** deleting, truncating, or corrupting the index changes
  any capture, tag, pin, note, annotation, origin, or last-captured time visible
  after restart.
- **Red-state repro:** tag, pin, annotate, and note several captures; delete
  `index.sqlite` (and separately overwrite it with random bytes); restart; tags,
  pins, notes, or shapes are missing, or the gallery is empty.
- **Closed by:** `SidecarCodec` (sidecar is authoritative) and
  `HistoryIndex::rebuild`; tranche family History.
- **Verification artifact:** test that builds a history, snapshots all
  `HistoryIndex` query results, deletes and separately corrupts the index,
  rebuilds, and asserts identical results; a test that a PNG without a sidecar
  receives a regenerated sidecar during rebuild.

### L10 Original PNG is never modified

- **Not complete if:** any operation other than deletion changes the bytes of
  an original PNG.
- **Red-state repro:** annotate a capture, add a redaction, tag it, pin it,
  re-copy it, save a redacted copy; the original PNG's file hash has changed.
- **Closed by:** `CaptureStore`, the sole writer of history files, which writes
  each original PNG once; tranche family Viewer and edit mode.
- **Verification artifact:** test that records the SHA-256 of the original PNG
  file bytes, runs every `CaptureStore` mutation, and asserts the file hash is
  unchanged; code check that no code outside `CaptureStore` opens history files
  for writing.

### L11 Annotation persists as editable shapes

- **Not complete if:** reopening an annotated capture, after restart, does not
  restore every shape with its type, geometry, color, stroke width, and block
  size as an editable item.
- **Red-state repro:** draw one shape of each type, close the viewer, restart
  Eidetic, reopen the capture; any shape is missing, flattened, or not
  selectable.
- **Closed by:** `SidecarCodec` shape serialization and `ViewerWindow` edit
  mode, which loads shapes into `QGraphicsScene` items; tranche family Viewer
  and edit mode.
- **Verification artifact:** `SidecarCodec` round-trip tests for every shape
  type; offscreen widget test that saves, reloads, and selects each shape.

### L12 Undo and redo are unbounded within a session

- **Not complete if:** an undo limit exists, or any shape operation (create,
  move, resize, recolor, change stroke width, change block size, delete) is
  missing from undo history.
- **Red-state repro:** perform 500 shape operations; undo stops before the
  first, or one operation type is skipped.
- **Closed by:** `ViewerWindow` edit mode's `QUndoStack` with an undo limit of
  zero (unlimited) and one `QUndoCommand` subclass per operation type; tranche
  family Viewer and edit mode.
- **Verification artifact:** offscreen widget test performing every operation
  type in a long sequence, undoing to empty, and redoing to the final state with
  shape-list equality checks.

### L13 Redaction is unrecoverable in every flattened image

- **Not complete if:** any flattened image contains, inside a pixelate shape,
  pixels that are not the uniform mean of their block in the original, or uses
  a block size below 10 physical pixels.
- **Red-state repro:** a pixelate shape drawn as a semi-transparent mosaic over
  the original, or a block whose output pixels still vary.
- **Closed by:** `Flattener::render`, the sole flattening implementation;
  tranche family Viewer and edit mode.
- **Verification artifact:** image tests asserting each output block is
  uniform and equals the block mean; a leakage test in which two originals that
  differ only inside a block but share its mean produce byte-identical
  flattened images; a test that the block-size floor rejects values below 10.

### L14a Tile left-click re-copies the flattened image

- **Not complete if:** a single left-click on a tile does anything other than
  place the capture's flattened image on the clipboard without a menu, dialog,
  or confirmation.
- **Red-state repro:** a left-click only selects the tile, or copies the
  original of an annotated capture.
- **Closed by:** `GalleryWindow`, which calls
  `ClipboardPublisher::publish(captureId, PublishKind::Flattened)`; tranche
  family Gallery.
- **Verification artifact:** offscreen widget test clicking a tile of an
  annotated capture and comparing the clipboard image to `Flattener::render`
  output.

### L14b Context-menu Copy emits the flattened image

- **Not complete if:** the context menu's Copy item emits anything other than
  the `Flattener::render` output.
- **Red-state repro:** Copy on an annotated capture pastes the original.
- **Closed by:** `GalleryWindow` context menu calling `ClipboardPublisher`;
  tranche family Gallery.
- **Verification artifact:** offscreen widget test as in L14a for the context
  menu.

### L14c Viewer Ctrl+C emits the whole flattened image

- **Not complete if:** `Ctrl+C` in the viewer, in either mode, at any zoom or
  pan, emits anything other than the whole flattened image.
- **Red-state repro:** zoom to 400%, pan, press `Ctrl+C`; the clipboard holds
  the visible viewport, or the original.
- **Closed by:** `ViewerWindow` calling `ClipboardPublisher`; tranche family
  Viewer and edit mode.
- **Verification artifact:** offscreen widget test at several zoom levels and
  in edit mode with unsaved shapes, comparing to `Flattener::render` of the
  current annotation.

### L14d Save a copy writes the flattened image

- **Not complete if:** "Save a copy" writes the original of an annotated
  capture, or writes anything other than the `Flattener::render` output encoded
  as PNG.
- **Red-state repro:** save a copy of an annotated capture; the saved file
  shows no shapes, or shows a recoverable redaction.
- **Closed by:** `ExportService::saveCopy`, which calls `Flattener::render`;
  tranche family Gallery.
- **Verification artifact:** test decoding the saved file and comparing to
  `Flattener::render` output.

### L14e Open in default viewer opens the flattened image

- **Not complete if:** "Open in the default viewer" on an annotated capture
  opens the original PNG.
- **Red-state repro:** the default image viewer opens the history file of an
  annotated capture, showing no shapes and the unredacted content.
- **Closed by:** `ExportService::openInDefaultViewer`, which writes a temporary
  flattened PNG under the data location's `temp` folder and opens it through
  `ShellServices::openWithDefaultApplication`; tranche family Gallery.
- **Verification artifact:** test with a fake `ShellServices` asserting the
  opened path is a temporary file whose decoded pixels equal
  `Flattener::render` output, and that temporary files are removed at the next
  start.

### L14f Copy original emits the original

- **Not complete if:** "Copy original" emits the flattened image, or is
  missing from the context menu of an annotated capture.
- **Red-state repro:** "Copy original" on an annotated capture pastes the
  shapes.
- **Closed by:** `ClipboardPublisher::publish(captureId, PublishKind::Original)`;
  tranche family Gallery.
- **Verification artifact:** offscreen widget test comparing clipboard pixels
  to the decoded original PNG.

### L15 Clipboard payload pastes correctly across common applications

- **Not complete if:** a capture pastes as a black rectangle, a transparent
  image, a wrong-colored image, or nothing in any application on the paste
  matrix.
- **Red-state repro:** paste into each application on the paste matrix; any
  paste shows a black or empty image (the classic `CF_DIBV5` alpha
  misinterpretation).
- **Closed by:** `ClipboardPayload::build`, the sole builder of the
  multi-format clipboard payload; tranche family Clipboard.
- **Verification artifact:** unit test asserting the payload's format set and
  that each format decodes to the same pixels; manual matrix rows M-CB-1 to
  M-CB-n, one per paste target, recorded in the completion report.

### L16 Eidetic never ingests its own clipboard writes

- **Not complete if:** any `ClipboardPublisher` write (capture completion,
  re-copy, Copy original, viewer copy) is ingested or re-surfaces a capture.
- **Red-state repro:** enable ingest, re-copy an old capture; it re-surfaces to
  the top or appears twice.
- **Closed by:** `ClipboardPayload::build`, which adds the Eidetic origin
  marker, and `ClipboardIngestor`, the only code that inspects clipboard
  changes, which discards payloads carrying the marker; tranche family
  Clipboard.
- **Verification artifact:** integration test with ingest enabled performing
  each publish kind and asserting no `CaptureStore` mutation occurs.

### L17 Ingest is off by default and respects exclusion formats

- **Not complete if:** ingest is enabled on a fresh profile before the user
  chooses it at first run or in settings; or, when enabled, ingest files images
  whose clipboard data is marked for exclusion from clipboard monitoring.
- **Red-state repro:** fresh profile, copy an image in a browser; it appears in
  history. Separately, with ingest on, a clipboard write carrying the
  `ExcludeClipboardContentFromMonitorProcessing` format is ingested.
- **Closed by:** `Settings` default for `ingest/enabled` and
  `ClipboardIngestor`; tranche family Clipboard.
- **Verification artifact:** test of the default settings on an empty data
  location; integration test placing an image with the exclusion format on the
  clipboard and asserting no ingest.

### L18 Ingest files other applications' images when enabled

- **Not complete if:** with ingest enabled, an image placed on the clipboard by
  another application (OS screenshot shortcut, browser "Copy image") is not
  filed into history with origin `clipboard`.
- **Red-state repro:** enable ingest, copy an image in a browser; history does
  not change.
- **Closed by:** `ClipboardWatcher` (Win32 implementation) and
  `ClipboardIngestor`, which calls `CaptureStore::addImage`; tranche family
  Clipboard.
- **Verification artifact:** integration test using a helper process that
  writes an image to the clipboard; manual matrix row M-ING-1 (Win+Shift+S,
  browser "Copy image").

### L19 Duplicates re-surface instead of duplicating

- **Not complete if:** a new image whose content hash equals an existing
  capture's creates new files, or is dropped without the existing capture moving
  to the top.
- **Red-state repro:** capture the same static region twice; two PNGs exist, or
  the gallery is unchanged after the second capture.
- **Closed by:** `CaptureStore::addImage`, the sole implementation of content
  hashing and de-duplication; tranche family History.
- **Verification artifact:** test adding identical pixel data twice (also with
  different PNG encodings, and once from each origin) and asserting one capture
  with an updated last-captured time and unchanged creation time.

### L20 Pinned captures survive pruning and clear all

- **Not complete if:** pruning or clear all deletes, or modifies the files of, a
  pinned capture.
- **Red-state repro:** pin the oldest capture, exceed the history cap, run clear
  all; the pinned capture is gone.
- **Closed by:** `CaptureStore::prune` and `CaptureStore::clearAll`; tranche
  family History.
- **Verification artifact:** test exceeding the cap with pinned captures at the
  oldest positions, then running clear all, asserting the pinned set is intact.

### L21 Pruning removes the oldest unpinned captures past the cap

- **Not complete if:** history exceeds the configured cap (default 1,000) after
  a capture completes, or pruning orders by anything other than last-captured
  time, or leaves orphaned files.
- **Red-state repro:** set the cap to 5, add 7 captures, re-surface the oldest;
  the re-surfaced capture is pruned, or orphaned PNG, sidecar, or thumbnail
  files remain.
- **Closed by:** `CaptureStore::prune`; tranche family History.
- **Verification artifact:** test asserting the surviving set and a directory
  scan with no orphaned files.

### L22 Clear all asks first and deletes files

- **Not complete if:** clear all runs without a confirmation, or leaves files of
  unpinned captures on disk.
- **Red-state repro:** invoke clear all; captures vanish without a prompt, or
  their PNG files remain.
- **Closed by:** `GalleryWindow` confirmation and `CaptureStore::clearAll`;
  tranche family History.
- **Verification artifact:** offscreen widget test asserting a confirmation
  dialog and that cancel changes nothing; store test asserting files are gone.

### L23 Single delete goes to the Recycle Bin

- **Not complete if:** deleting one capture from the gallery permanently
  removes its files, or asks for confirmation.
- **Red-state repro:** delete a capture; its PNG is not in the Recycle Bin.
- **Closed by:** `CaptureStore::moveToRecycleBin`, which calls
  `ShellServices::moveToRecycleBin` for the PNG and sidecar; tranche family
  History.
- **Verification artifact:** test with a fake `ShellServices` asserting both
  files are passed; manual matrix row M-DEL-1.

### L24 Gallery stays responsive at 5,000 captures

- **Not complete if:** with 5,000 captures on the reference hardware, the
  gallery takes more than 1 s from tray click to interactive (warm index), a
  search keystroke takes more than 100 ms to re-filter, or thumbnail decoding
  blocks the UI thread.
- **Red-state repro:** generate 5,000 captures, open the gallery, type in search,
  and scroll quickly; the window freezes or exceeds the budgets.
- **Closed by:** `HistoryIndex` queries, `HistoryModel`, and `ThumbnailCache`
  (off-thread decoding); tranche family Gallery.
- **Verification artifact:** benchmark executable `bench_gallery` that
  generates 5,000 captures and reports open, per-keystroke filter, and scroll
  frame times against the budgets; results recorded in the completion report.

### L25 Overlay appears within 150 ms

- **Not complete if:** on the reference two-monitor 4K setup, the time from
  hotkey message to overlay visible exceeds 150 ms at the median of 20 trials.
- **Red-state repro:** measure the trigger-to-visible time; it exceeds 150 ms.
- **Closed by:** `ScreenGrabber` (GDI implementation first) and pre-created
  hidden `OverlayWindow` instances; tranche family Capture.
- **Verification artifact:** instrumented timing log (`EIDETIC_TRACE_CAPTURE`)
  over 20 trials, recorded in the completion report. If the GDI implementation
  misses the budget, the tranche escalates the DXGI Desktop Duplication
  implementation decision to the user.

### L26 No focus theft after capture

- **Not complete if:** after a capture completes, the application that was in
  the foreground before the trigger is not the foreground window with keyboard
  focus, or the preview activates.
- **Red-state repro:** focus a text editor, capture, then press `Ctrl+V`
  immediately; the paste does not land in the text editor.
- **Closed by:** `CaptureController::completeCapture`, which records and
  restores the prior foreground window through `ShellServices`, and
  `PreviewWindow`, which is shown non-activating; tranche family Capture.
- **Verification artifact:** local integration test comparing
  `GetForegroundWindow` before trigger and after completion with a helper
  window; manual matrix row M-FOC-1.

### L27 Viewer behavior follows the specification

- **Not complete if:** any viewer rule fails: opens from double-click, `Enter`,
  and the hover control; windowed size capped at 80% of the work area; `F11`
  fullscreen with dimmed backdrop and no chrome; zoom by `Ctrl`+wheel and `+`
  and `-`; spacebar toggles fit and 100%; pan once zoomed beyond fit; `←` and
  `→` navigate; `Esc` closes and focuses the capture's tile; a capture larger
  than the screen opens fit-to-window.
- **Red-state repro:** open a 7680 by 2160 capture on a 1920 by 1080 monitor;
  it opens at 100%. Separately, press `Esc`; focus does not return to the tile.
- **Closed by:** `ViewerWindow`; tranche family Viewer and edit mode.
- **Verification artifact:** offscreen widget tests, one per rule, using
  `QTest` key and mouse events.

### L28 Single instance and command line

- **Not complete if:** a second launch starts a second instance; `--capture`
  does not trigger a capture in the running instance; `--hidden` shows a window.
- **Red-state repro:** launch Eidetic twice; two tray icons appear.
- **Closed by:** `SingleInstance`, which uses a per-user `QLocalServer` name,
  and `CaptureController::beginCapture(..., TriggerSurface::CommandLine)`;
  tranche family Shell.
- **Verification artifact:** integration test launching two processes and
  asserting the second exits after forwarding its command; test of `--capture`
  and `--hidden` forwarding.

### L29 Close hides to tray

- **Not complete if:** closing the gallery or viewer quits the process, or the
  tray menu lacks an explicit Quit.
- **Red-state repro:** close the gallery; the process exits and the hotkey stops
  working.
- **Closed by:** `TrayController` and window close handling; tranche family
  Shell.
- **Verification artifact:** offscreen test asserting the process remains and
  the hotkey binding stays registered after close.

### L30 The update check is the only network request

- **Not complete if:** the application makes any network request other than the
  update check, makes the update check more than once per 24 hours, or makes it
  while the setting is off.
- **Red-state repro:** run Eidetic for a day with a network monitor; a request
  appears to any endpoint other than the GitHub Releases API, or the check runs
  with the setting off.
- **Closed by:** `UpdateChecker`, the only code permitted to create a
  `QNetworkAccessManager`; tranche family Shell.
- **Verification artifact:** test of the scheduling rule with an injected
  clock; build check that `QNetworkAccessManager` appears only in the
  `UpdateChecker` source files; manual matrix row M-NET-1 with a network
  monitor.

### L31 Data location is honored for installed and portable builds

- **Not complete if:** an installed build stores data anywhere but
  `%LOCALAPPDATA%\Eidetic`, or a portable build (marker file present) writes
  settings or history outside its folder.
- **Red-state repro:** run the portable build from a USB folder; files appear in
  `%LOCALAPPDATA%\Eidetic` or `%APPDATA%`.
- **Closed by:** `DataLocation::resolve`, the single authoritative resolver;
  tranche family Foundation.
- **Verification artifact:** unit tests of `DataLocation::resolve` with and
  without the marker; manual matrix row M-PORT-1 with a file-system monitor.

### L32 Platform calls stay behind the platform interfaces

- **Not complete if:** any file outside `src/platform/win/` includes
  `windows.h` or another Win32 header, or calls a Win32 function; or
  `eidetic_core` fails to build and pass its tests on macOS.
- **Red-state repro:** `src/ui/OverlayWindow.cpp` calls `SetWindowPos`
  directly.
- **Closed by:** the CMake target structure (`eidetic_core` links only QtCore,
  QtGui, QtSql) and the CI platform-leak check; tranche family Foundation.
- **Verification artifact:** CI job `platform-leak-check` that fails on Win32
  includes outside `src/platform/win/`; CI job `core-macos` that builds
  `eidetic_core` and runs its tests on a macOS runner.

### L33 Licensing stays MIT-compatible

- **Not complete if:** any GPL-licensed code is copied into the repository, Qt
  is linked statically, a GPL-only Qt module is used, or release artifacts lack
  third-party license notices.
- **Red-state repro:** a function adapted from Flameshot, ShareX, or Greenshot
  source; or a release zip without the Qt LGPL notice.
- **Closed by:** the dependency list in `THIRD-PARTY-NOTICES.md` and the release
  packaging scripts; tranche family Release.
- **Verification artifact:** release checklist item verifying the dependency
  list against the shipped DLLs; CI check that the release artifact contains
  `LICENSE` and `THIRD-PARTY-NOTICES.md`.

### L34 Distribution artifacts and channels exist

- **Not complete if:** v1.0.0 lacks a per-user Inno Setup installer, a portable
  zip, a published winget manifest, a Scoop manifest, or a Chocolatey package.
- **Red-state repro:** `winget install` for the Eidetic package identifier
  fails to find it.
- **Closed by:** `packaging/` scripts and release workflow; tranche family
  Release.
- **Verification artifact:** CI release workflow output listing artifacts;
  validation output from `winget validate`, Scoop manifest checks, and
  `choco pack`; manual install and uninstall rows M-PKG-1 to M-PKG-4.

### L35 Website download button detects the platform

- **Not complete if:** a Windows visitor does not see a primary download button
  linking the latest installer (with the portable build as a secondary link), a
  macOS visitor does not see a "coming soon" state, or the visitor must navigate
  version numbers.
- **Red-state repro:** open the site on Windows; the button links a release
  page instead of the installer file.
- **Closed by:** `site/` platform-detection script and GitHub Releases API
  query; tranche family Release.
- **Verification artifact:** browser test of the detection function with
  Windows and macOS user-agent strings; manual check of the deployed site.

### L36 First run offers ingest and hotkey choices

- **Not complete if:** the first run on a fresh profile does not show a one-time
  dialog that explains ingest (default off) and shows the hotkey with a
  one-click change, or shows it again after completion.
- **Red-state repro:** fresh profile start; no dialog, or the dialog appears on
  every start.
- **Closed by:** `FirstRunDialog` and `Settings` key `firstRun/completed`;
  tranche family Shell.
- **Verification artifact:** offscreen widget test on an empty data location,
  then on a completed one.

### L37 Post-capture preview opens edit mode

- **Not complete if:** after a capture, no preview appears (while enabled), the
  preview activates, the preview does not open the viewer in edit mode when
  clicked, or the preview cannot be turned off.
- **Red-state repro:** capture; nothing appears, or clicking the preview opens
  the gallery.
- **Closed by:** `PreviewWindow` and `Settings` key `preview/enabled`; tranche
  family Capture.
- **Verification artifact:** offscreen widget test of click routing; manual
  matrix row M-FOC-1 for activation.

### L38 Save redacted copy creates a separate capture

- **Not complete if:** "Save redacted copy" modifies the existing capture, or
  produces a capture whose original PNG is not the `Flattener::render` output.
- **Red-state repro:** save a redacted copy; the existing capture's PNG has
  changed, or the new capture's redaction is recoverable.
- **Closed by:** `CaptureStore::addImage` with the flattened image and
  origin `eidetic`; tranche family Viewer and edit mode.
- **Verification artifact:** test asserting two captures exist, the first is
  byte-identical, and the second's decoded pixels equal the flattened image.

### L39 Search filters by free text, tag, and date range

- **Not complete if:** search does not filter live by case-insensitive
  substring over tags and notes, by tag, and by date range of last-captured
  time.
- **Red-state repro:** add a note "invoice", type "INVO"; the capture is not
  shown.
- **Closed by:** `HistoryIndex::query`; tranche family Gallery.
- **Verification artifact:** `HistoryIndex` query tests for each filter and
  their combination.

### L40 Gallery is grouped by day, newest first

- **Not complete if:** tiles are not grouped into day groups by local calendar
  day of last-captured time, newest first, with each tile showing last-captured
  time and pixel dimensions.
- **Red-state repro:** captures around local midnight fall into the wrong day
  group, or a re-surfaced capture stays in its old group.
- **Closed by:** `HistoryModel`; tranche family Gallery.
- **Verification artifact:** model tests with an injected time zone and clock,
  including midnight boundaries and re-surface.

### L41 Governance documents are present in the repository

- **Not complete if:** the 10 applicable governance documents and
  `STYLE-vocabulary.md` are not at the repository root, or downstream documents
  do not mandate reading them line by line.
- **Red-state repro:** list the repository root; `STYLE-architecture.md` is
  absent.
- **Closed by:** the Foundation tranche; workflow documents downstream.
- **Verification artifact:** file presence check in CI (`governance-check`
  job).

## User stories

### Capture

1. As a user, I press `Shift+F11` from any application and am immediately in
   region selection, so that capturing takes one keystroke.
2. As a user, I press the hotkey while Eidetic has no open window, and capture
   still works.
3. As a user whose hotkey is already taken by another application, I see a
   notification that names the conflict and opens the hotkey dialog, so that I
   can rebind instead of wondering why nothing happens.
4. As a developer who uses `Shift+F11` for "Step Out" in a debugger, I see the
   hotkey on first run with a one-click change option.
5. As a user, I rebind the hotkey by pressing the new combination in a
   capture-the-combination dialog.
6. As a user, I trigger a capture from the tray menu.
7. As a user, I trigger a capture from a button in the gallery.
8. As a user, I bind my own OS shortcut to `eidetic --capture`, and the running
   instance enters the overlay.
9. As a user, I see the whole desktop frozen and dimmed, so that menus and
   animations cannot change under my selection.
10. As a user, I drag a rectangle and see it undimmed with live pixel
    dimensions beside it.
11. As a user, I cancel with `Esc`, right-click, or a click without a drag, and
    nothing is stored.
12. As a user with three monitors at 100%, 150%, and 200% scaling, one placed
    left of and one above the primary, I capture on any of them and get exactly
    the pixels I selected.
13. As a user, I drag a selection across two monitors and get one image of the
    selected physical pixels.
14. As a user, I press `Tab` to cycle region, window, and fullscreen modes, and
    see the active mode on screen.
15. As a user in window mode, I hover to highlight a window and click once to
    capture it, without its invisible resize border.
16. As a user in window mode, I am not offered minimized, cloaked, or fully
    occluded windows.
17. As a user in fullscreen mode, I click once to capture the monitor under the
    cursor.
18. As a user, every completed capture is on my clipboard and in my history at
    once, with no save prompt.
19. As a user, I copy something else after capturing, and the capture is still
    in history.
20. As a user, if Eidetic cannot write the capture to disk, I see an error
    instead of losing the capture silently; the capture remains on the
    clipboard.
21. As a user, after capturing, a small preview appears in a screen corner
    without taking keyboard focus, so that I can paste immediately.
22. As a user, I click the preview to open the capture in the viewer's edit
    mode.
23. As a user, I turn the preview off in settings.

### History and gallery

24. As a user, I find my captures after restarting Eidetic or updating it.
25. As a user, I delete the index file by accident, and Eidetic rebuilds it on
    the next start with every capture, tag, pin, note, and annotation intact.
26. As a user, I see a thumbnail grid grouped by day (Today, Yesterday, dates),
    newest first, with time and dimensions on each tile.
27. As a user, I single-left-click a tile and the capture is on my clipboard,
    with no menu, dialog, or confirmation.
28. As a user, I right-click a tile and choose Copy, Copy original, Open in
    default viewer, Save a copy, Reveal in file manager, or Delete.
29. As a user, I delete a capture and find it in the Recycle Bin if I change my
    mind.
30. As a user with 5,000 captures, the gallery opens within 1 s and search
    updates within 100 ms per keystroke.
31. As a user, I type in the search box and see captures whose tags or notes
    contain the text, case-insensitively.
32. As a user, I filter by one or more tags.
33. As a user, I filter by a date range.
34. As a user, I add and remove multiple tags on a capture.
35. As a user, I add a note to a capture so that I can find it by text later.
36. As a user, I pin a capture so that pruning and clear all never remove it.
37. As a user, I set the history cap, and the oldest unpinned captures are
    pruned when it is exceeded.
38. As a user, I run clear all, confirm it, and every unpinned capture and its
    files are deleted while pinned captures remain.
39. As a user, I capture the same unchanged region twice, and the existing
    capture moves to the top instead of being stored twice.
40. As a keyboard user, I move between tiles with arrow keys, re-copy with a key,
    open the viewer with `Enter`, and open the context menu with the menu key.
41. As a screen-reader user, tiles and controls announce accessible names.

### Viewer and edit mode

42. As a user, I open the viewer by double-click, `Enter`, or the hover control.
43. As a user, the viewer window fits the image up to 80% of the work area.
44. As a user, I press `F11` for fullscreen with a dimmed backdrop and no
    chrome.
45. As a user, I zoom with `Ctrl`+wheel or `+` and `-`, and toggle fit and 100%
    with the spacebar.
46. As a user, I pan by dragging once zoomed beyond fit.
47. As a user, I move to the previous or next capture with `←` and `→`.
48. As a user, I press `Ctrl+C` and get the whole flattened image regardless of
    zoom.
49. As a user, I press `Esc` and return to the capture's tile in the gallery
    with focus on it.
50. As a user, a capture larger than my screen opens fit-to-window.
51. As a user, I enter edit mode and draw arrows, rectangle outlines,
    translucent highlights, and pixelate shapes.
52. As a user, I set each shape's color and stroke width, and each pixelate
    shape's block size (at least 10 px).
53. As a user, I select, move, resize, recolor, and delete shapes.
54. As a user, I undo and redo every operation in the session without a limit.
55. As a user, I close and reopen an annotated capture months later and edit
    the same shapes.
56. As a user, I copy or export an annotated capture and get a flattened image
    in which redacted content cannot be recovered.
57. As a user, I choose "Save redacted copy" to create a new capture with
    redactions flattened in, then delete the unredacted original if I want.
58. As a user, the original PNG on disk never changes, whatever I do in edit
    mode.

### Clipboard

59. As a user, I paste a capture into Chrome, Edge, Firefox, Slack, Teams,
    Discord, Word, Outlook, PowerPoint, Paint, Paint.NET, and GIMP, and it
    appears correctly in each.
60. As a user on first run, I choose whether images copied by other
    applications are filed into history; the default is off.
61. As a user with ingest on, images I copy in a browser or with the OS
    screenshot shortcut appear in history with origin `clipboard`.
62. As a user with ingest on, images that a password manager or other privacy
    tool marks as excluded from clipboard monitoring are not ingested.
63. As a user with ingest on, re-copying from the gallery does not create a
    duplicate or reorder history.

### Application shell

64. As a user, Eidetic lives in the tray and the hotkey works with no window
    open.
65. As a user, closing a window hides it; I quit explicitly from the tray menu.
66. As a user, launching Eidetic again focuses the running instance.
67. As a user, I start Eidetic hidden with `--hidden`.
68. As a user, I enable start-at-login in settings; it is off by default.
69. As a user of the installed build, my settings and history are in
    `%LOCALAPPDATA%\Eidetic`.
70. As a user of the portable build on a lab machine, all data stays in the
    portable folder.
71. As a user, I receive a tray notification when a newer version exists,
    linking to the download page; nothing is downloaded or installed
    automatically.
72. As a user, I turn the update check off, and Eidetic makes no network
    requests.

### Distribution

73. As a visitor to the website on Windows, I click one download button and get
    the installer.
74. As a visitor on macOS, I see that a macOS build is coming.
75. As a user, I install with `winget`, Scoop, or Chocolatey.
76. As a user of an unsigned release, I find instructions for the SmartScreen
    prompt on the website and in the README.
77. As a user, I uninstall with the installer's uninstaller, and my history is
    left in place unless I choose to remove it.

### Error states and edge cases

78. As a user, if the clipboard is locked by another application when a capture
    completes, Eidetic retries briefly and, on failure, keeps the capture in
    history and tells me the clipboard write failed.
79. As a user, if a sidecar is unreadable or has a newer schema version than
    this build understands, the capture still appears, unknown fields are
    preserved on write, and the problem is logged.
80. As a user, if a PNG is missing for a sidecar, the orphaned sidecar is
    ignored by the gallery and reported in the log, not shown as a broken tile.
81. As a user, if the disk is full, a capture fails with a visible error, and
    no partial PNG or sidecar remains.
82. As a user, protected content (DRM video) captures as black, which is the
    operating system's behavior and is documented.

## Authorized disruption boundary

- **Internal redesign allowed:** all internal design, within the module map in
  "Target architecture" and the settled decisions in "Implementation
  decisions". The repository is greenfield; there is no existing code to
  preserve. Internal interfaces between modules may change during the work when
  a tranche document records the change and the reason.
- **Internal redesign forbidden:**
  - changing any settled decision without explicit user approval
  - moving a responsibility assigned to a named module in this PRD to another
    module without updating this PRD through the user
  - Win32 calls outside `src/platform/win/`
  - Widgets or Win32 dependencies in `eidetic_core`
  - any write to history files outside `CaptureStore`
  - any flattening outside `Flattener`
  - any clipboard payload construction outside `ClipboardPayload`
  - any `QNetworkAccessManager` outside `UpdateChecker`
- **External breaking changes allowed:** before v1.0.0, the sidecar JSON
  schema, data-folder layout, command-line flags, and settings keys may change
  freely, but each carries a version field from the first tranche. No released
  version exists to break.
- **Required migration or compatibility obligations:** from v1.0.0 onward, any
  change to the sidecar schema, data-folder layout, command-line flags, or
  settings keys requires explicit user approval, a forward migration, and a
  test that sidecars written by every released version still load. This PRD
  covers work up to and including v1.0.0.
- **Non-negotiable protections:**
  - no account, telemetry, cloud storage, or network request other than the
    update check
  - the original PNG is never modified
  - the index is never the only record of any capture field
  - MIT licensing with no GPL code; Qt linked dynamically
  - no focus theft after capture

## Current-state architecture

- **Existing responsible entities:** none. The repository contains only
  `Docs/eidetic-features.md`, this PRD, and `STYLE-vocabulary.md`. The
  repository has no commits and no git remote.
- **Existing failure modes:** none in code. The specification has five gaps,
  which this PRD resolves:
  - Rebuilding the index from PNG files alone would lose tags, pins, and
    annotations, because the PNG may not be modified. Resolved by the sidecar
    decision.
  - Several surfaces emit images without a defined rule for annotated captures.
    Resolved by the flattened-everywhere decision and `Flattener`.
  - Pixelate protects exports, but the unredacted original remains in history.
    Resolved by "Save redacted copy" and documentation.
  - Ingest would see Eidetic's own clipboard writes. Resolved by the origin
    marker in `ClipboardPayload` and the filter in `ClipboardIngestor`.
  - The default `Ctrl+Alt+S` equals `AltGr+S` on Windows and blocks characters
    on some keyboard layouts. Resolved by the user's choice of `Shift+F11`.
- **Existing coupling, duplication, or design debt:** none in code. The
  governance depot exists only inside the `development-policies` skill; the
  Foundation tranche copies the applicable documents into the repository. No
  C++ style authority exists yet (see "Open questions").

## Target architecture

### Repository layout

```text
CMakeLists.txt
CMakePresets.json
src/
  core/          eidetic_core static library (QtCore, QtGui, QtSql only)
  platform/      platform interfaces (headers), fake implementations for tests
  platform/win/  Win32 implementations (only place Win32 headers are allowed)
  app/           application orchestration, tray, single instance, updates
  ui/            Qt Widgets windows and models
  main.cpp
tests/
  core/  platform/  app/  ui/  integration/  bench/  helpers/
packaging/
  inno/  portable/  winget/  scoop/  chocolatey/
site/
Docs/
  manual-matrix.md
STYLE-*.md  LICENSE  THIRD-PARTY-NOTICES.md  README.md
```

### Major modules and responsibilities

The module map was approved by the user. Namespaces are `eidetic::core`,
`eidetic::platform`, `eidetic::app`, and `eidetic::ui`.

| Module | Single responsibility |
| --- | --- |
| `CaptureStore` | sole mutator of history files and of capture fields |
| `SidecarCodec` | sole reader and writer of the sidecar JSON schema, including migration |
| `HistoryIndex` | disposable SQLite cache: rebuild and query |
| `Flattener` | sole renderer of a capture plus annotation into one image |
| `ClipboardPayload` | sole builder of the multi-format clipboard payload with origin marker |
| `ClipboardPublisher` | sole writer to the system clipboard |
| `ClipboardIngestor` | sole consumer of clipboard change notifications |
| `ExportService` | sole writer of flattened files outside history (Save a copy, temporary open) |
| `DesktopGeometry` | sole mapping between overlay coordinates and physical virtual-desktop pixels |
| `DataLocation` | sole resolver of installed versus portable data paths |
| `Settings` | sole reader and writer of settings keys and defaults |
| `ThumbnailCache` | sole producer of thumbnails, decoded off the UI thread |
| `HotkeyService` (interface plus Win32) | register, detect conflicts, rebind, deliver hotkey events |
| `ScreenGrabber` (interface plus Win32) | read the frozen frame of every monitor |
| `WindowEnumerator` (interface plus Win32) | snapshot visible windows with frame bounds and z-order |
| `ClipboardWatcher` (interface plus Win32) | deliver clipboard change notifications and exclusion flags |
| `ShellServices` (interface plus Win32) | Recycle Bin, reveal, open with default application, start-at-login, foreground restore, non-activating show |
| `SingleInstance` | per-user instance lock and command forwarding |
| `CaptureController` | sole orchestrator of the capture flow from every trigger surface |
| `TrayController` | tray icon, tray menu, quit |
| `UpdateChecker` | the only network request |
| `OverlayWindow` | one per screen; draws the frozen frame and selection |
| `GalleryWindow` and `HistoryModel` | day-grouped grid, search, context menu |
| `ViewerWindow` | display, navigation, and edit mode |
| `PreviewWindow` | non-activating post-capture thumbnail |
| `SettingsDialog`, `HotkeyDialog`, `FirstRunDialog` | user configuration |

### Ownership boundaries

- `eidetic_core` (all modules in `src/core/`) links QtCore, QtGui, and QtSql
  only. It depends on no platform interface except through constructor-injected
  interfaces declared in `src/platform/`. The `platform-leak-check` CI job and
  the `core-macos` CI job fail if this boundary is crossed.
- `src/platform/win/` is the only directory that includes Win32 headers.
- `src/ui/` calls `eidetic_core` and the platform interfaces; it never writes
  history files, never builds clipboard payloads, and never flattens.
- `src/app/` wires concrete implementations and owns process lifetime.

### Shared contracts and invariants

1. **History mutation.** `CaptureStore` is the only code that creates, changes,
   moves, or deletes files in the history folder and the only code that changes
   capture fields (tags, pin, note, shapes, last-captured time). It writes each
   file through `QSaveFile` (temporary file plus atomic rename), writes the
   original PNG before the sidecar, and updates `HistoryIndex` after the sidecar.
   Consumers: `CaptureController`, `ClipboardIngestor`, `GalleryWindow`,
   `ViewerWindow`, `HistoryIndex::rebuild` (for regenerated sidecars).
   Forbidden duplicates: any `QFile` or `QSaveFile` write under the history
   folder outside `CaptureStore`. Verification: L09, L10, and the code check in
   L10.
2. **Sidecar authority.** The sidecar is authoritative for every capture field.
   `HistoryIndex` is derived and disposable. No code reads a capture field from
   the index for the purpose of writing it back to a sidecar. Verification:
   L09.
3. **Original immutability.** After `CaptureStore::addImage` writes an original
   PNG, no code writes to that file. Verification: L10.
4. **Flattened image.** `Flattener::render(const QImage& original, const
   Annotation&) -> QImage` is the single authoritative flattening
   implementation. Verification: L13, L14a to L14e.
5. **Clipboard payload.** `ClipboardPayload::build` is the single authoritative
   builder of clipboard data; it always adds the origin marker.
   `ClipboardPublisher` is the only code that calls
   `QGuiApplication::clipboard()->setMimeData`. Verification: L15, L16.
6. **Ingest filter.** `ClipboardIngestor` is the only code that decides whether
   a clipboard change becomes a capture. It discards payloads carrying the
   origin marker and payloads flagged for exclusion. Verification: L16, L17.
7. **Coordinates.** `DesktopGeometry` is the single authoritative mapping
   between overlay widget coordinates (Qt device-independent pixels per screen)
   and physical virtual-desktop pixels. `OverlayWindow`, `WindowEnumerator`
   results, `ScreenGrabber` output, and the crop step consume physical
   virtual-desktop rectangles only through `DesktopGeometry`. Verification:
   L04, L06.
8. **Last-captured time.** `CaptureStore` sets `lastCapturedAt` on creation and
   re-surface only. `HistoryModel` ordering, day grouping, and `prune` consume
   it. No code uses file modification times for these purposes. Verification:
   L19, L21, L40.
9. **Data location.** `DataLocation::resolve` is the single authoritative
   resolver of the data root. `Settings`, `CaptureStore`, `HistoryIndex`,
   `ThumbnailCache`, `ExportService` (temporary files), and logging receive the
   resolved root. Verification: L31.
10. **Network.** `UpdateChecker` is the only code that creates a
    `QNetworkAccessManager`. Verification: L30.

### Supported surface matrix for shared public semantics

| Semantic | Normalizing entity | Supported surfaces | Verification |
| --- | --- | --- | --- |
| Image emitted for a capture | `Flattener::render` then `ClipboardPayload::build` or `ExportService` | tile left-click, context Copy, viewer `Ctrl+C` (both modes), Save a copy, Open in default viewer, capture completion, Save redacted copy; "Copy original" is the one approved bypass of `Flattener` | L14a to L14f, L38 |
| Capture trigger | `CaptureController::beginCapture(CaptureMode, TriggerSurface)` | hotkey, tray menu, gallery button, `--capture` | L01, L28, plus one test per surface |
| History mutation | `CaptureStore` | capture completion, ingest, re-surface, tag edit, pin toggle, note edit, annotation save, delete, clear all, prune, Save redacted copy, rebuild | L09, L10, L19 to L23 |
| Hotkey binding | `HotkeyService::registerBinding` plus `Settings` key `hotkey/binding` | default, first-run dialog, settings `HotkeyDialog` | L02, L36 |
| Data location | `DataLocation::resolve` | installed build, portable build | L31 |
| Clipboard ingest decision | `ClipboardIngestor` | OS screenshot shortcut, browser "Copy image", any other application, Eidetic's own writes (rejected) | L16, L17, L18 |
| Tag normalization | `CaptureStore::setTags` (trim whitespace, case-insensitive de-duplication, preserve first-seen casing) | gallery tag editor, viewer tag editor | test per surface |

### Target deep modules and simplified interfaces

The deep modules are `CaptureStore`, `Flattener`, `HistoryIndex`,
`DesktopGeometry`, and `CaptureController`. Each hides substantial complexity
behind a small interface; see "Module design".

## Implementation decisions

### Settled decisions from the interview

Each decision below is settled. Downstream work must not reopen it without the
user.

- **D01 Stack.** C++20, Qt 6 Widgets, CMake with presets, MSVC on Windows x64.
  Qt is pinned to the current Qt 6 long-term-support (LTS) release at the start
  of the Foundation tranche, installed in CI with aqtinstall. Unit and widget
  tests use Qt Test. clang-format and clang-tidy run as CI gates. Third-party
  dependencies are limited to permissive licenses.
- **D02 Scope.** This PRD delivers the full feature set on Windows only. macOS,
  its screen recording permission handling, and Homebrew distribution belong to
  a later PRD. Platform-specific code sits behind interfaces so that the macOS
  PRD adds implementations without redesigning the core.
- **D03 Minimum operating systems.** Windows 10 22H2 and Windows 11, x64. This
  resolves specification item 9.5.
- **D04 Persistence.** Each capture is `<capture ID>.png` plus `<capture
  ID>.json` (the sidecar). A SQLite index (Qt SQL, `QSQLITE` driver) is a
  disposable search cache rebuilt from the sidecars.
- **D05 Annotated output.** Every copy or export surface emits the flattened
  image. "Open in default viewer" opens a temporary flattened PNG. "Reveal in
  file manager" reveals the original PNG. The context menu adds "Copy
  original".
- **D06 Ingest default.** Off. The first run shows a one-time choice that
  explains what ingest retains. This resolves specification item 9.1.
- **D07 Text annotation.** Out of v1. The sidecar shape schema carries a `type`
  discriminator and a schema version so that a text shape can be added later
  without migrating existing sidecars. This resolves specification item 9.2.
- **D08 Gallery grouping.** Grouped by local calendar day of last-captured
  time, newest first. This resolves specification item 9.3.
- **D09 Packaging.** Both a per-user Inno Setup installer and a portable zip.
  The portable build is identified by a marker file `eidetic.portable` beside
  the executable, and keeps its data in a `data` folder beside the executable.
  This resolves specification item 9.4.
- **D10 Default hotkey.** `Shift+F11`. This supersedes the specification's
  "Default `Ctrl+Alt+S`" (section 1). The first run shows the hotkey with a
  one-click change option, because `Shift+F11` is "Step Out" in common
  debuggers.
- **D11 De-duplication.** Applies to all origins. A new image whose content
  hash matches an existing capture creates no files; the existing capture
  re-surfaces with an updated last-captured time. Eidetic's own clipboard
  writes carry an origin marker and are never ingested.
- **D12 Post-capture feedback.** A non-activating preview appears in a screen
  corner for a few seconds. Clicking it opens the viewer in edit mode. It can
  be turned off.
- **D13 Viewer copy.** `Ctrl+C` copies the whole flattened image at any zoom.
  This narrows the specification's "copies whatever is currently displayed".
- **D14 Updates.** Notify only. At most one query per 24 hours to the GitHub
  Releases API "latest release" endpoint; if newer, a tray notification links
  the website download page. The check can be turned off. Nothing is
  downloaded or executed.
- **D15 Code signing.** Apply to SignPath Foundation. v1.0.0 may ship unsigned
  if approval is pending, with SmartScreen instructions on the website and in
  the README.
- **D16 Package managers.** winget, Scoop, and Chocolatey.
- **D17 Hosting.** Public GitHub repository, GitHub Actions on Windows runners
  (plus one macOS runner for `core-macos`), artifacts on GitHub Releases.
- **D18 Website.** A minimal static site in `site/`, deployed with GitHub
  Pages. Windows visitors get the installer (and portable link); macOS visitors
  see "coming soon".
- **D19 Verification model.** Automated tests for all logic; a scripted manual
  matrix in `Docs/manual-matrix.md` for OS-integration contracts, with results
  recorded in each tranche completion report.
- **D20 Window mode.** Crops from the frozen frame. The window list and frame
  bounds (`DWMWA_EXTENDED_FRAME_BOUNDS`) are snapshotted with the frozen frame
  at trigger time.
- **D21 Overlay latency.** At most 150 ms from hotkey to overlay visible on the
  reference two-monitor 4K setup. GDI capture per monitor first; DXGI Desktop
  Duplication only if the benchmark misses the budget and the user approves.
- **D22 History cap.** Default 1,000 captures, configurable.
- **D23 Data location.** `%LOCALAPPDATA%\Eidetic` for settings and history in
  the installed build. This narrows the specification's "standard per-user
  application data location" to the Local folder, so that captures do not roam.
- **D24 Redaction privacy.** Edit mode offers "Save redacted copy", which
  creates a new capture from the flattened image. The original capture is
  unchanged. The user interface and documentation state that the original keeps
  the unredacted content.
- **D25 Deletion.** Single delete moves the PNG and sidecar to the Recycle Bin
  without confirmation. Clear all (after confirmation) and pruning delete
  permanently.
- **D26 Editing location.** Edit mode inside the viewer. No separate editor
  window.
- **D27 Localization and accessibility.** English only in v1. Every
  user-visible string passes through `tr()`. The gallery and viewer are fully
  keyboard-operable, and controls carry accessible names.
- **D28 Vocabulary.** The vocabulary in `STYLE-vocabulary.md` is ratified.
- **D29 Module map.** The module map in "Target architecture" is approved, and
  every module has tests.
- **D30 Installer.** Inno Setup, per-user installation without administrator
  rights, with `windeployqt` output.
- **D31 External contracts.** The sidecar schema, data-folder layout,
  command-line flags, and settings keys carry version fields from the first
  tranche and become stable external contracts at v1.0.0.
- **D32 Free-text search.** Matches tags and a new per-capture note field,
  case-insensitively by substring. This extends the specification's metadata
  list with `note`.
- **D33 Gallery performance.** With 5,000 captures on the reference hardware:
  gallery interactive within 1 s of a tray click (warm index); each search
  keystroke re-filters within 100 ms; thumbnails are decoded off the UI thread
  into a disposable on-disk thumbnail cache.
- **D34 Pixelate block size.** Per-shape property, default 16 physical pixels,
  floor 10 physical pixels; the user may enlarge it. Each output block is the
  uniform mean of its source block.
- **D35 Governance placement.** The Foundation tranche copies the 10
  applicable governance documents to the repository root. `STYLE-vocabulary.md`
  already exists at the root.
- **D36 Licensing.** MIT. Qt linked dynamically under LGPLv3, using only
  LGPL-licensed Qt modules. Flameshot, ShareX, and Greenshot are GPLv3: they may
  be studied for behavior, but no code from them may be copied or adapted.

### Derived decisions

These follow from the settled decisions. The user reviews them with this
draft; once the PRD is approved, they are settled.

- **R01 Content hash.** SHA-256 over the width and height (unsigned 32-bit
  little-endian) followed by the pixel bytes of the image converted to
  `QImage::Format_RGBA8888`, row by row without padding.
- **R02 Capture ID.** UTC creation time plus a random suffix, for example
  `20261212T000324Z-7f3a9c`. Sortable, file-name-safe, and unique.
- **R03 Data-folder layout.**

  ```text
  <data root>/
    settings.ini
    captures/<YYYY-MM>/<capture ID>.png
    captures/<YYYY-MM>/<capture ID>.json
    index/index.sqlite
    cache/thumbnails/<capture ID>.png
    temp/
    logs/
    layout-version        (contains the data-folder layout version)
  ```

  The `YYYY-MM` folder is the month of creation and never changes on
  re-surface.
- **R04 Sidecar schema version 1.**

  ```json
  {
    "schema": 1,
    "id": "20261212T000324Z-7f3a9c",
    "createdAt": "2026-12-12T00:03:24.512Z",
    "lastCapturedAt": "2026-12-12T00:03:24.512Z",
    "width": 1920,
    "height": 1080,
    "contentHash": "sha256:...",
    "origin": "eidetic",
    "captureMode": "region",
    "recovered": false,
    "tags": ["invoice"],
    "pinned": false,
    "note": "",
    "shapes": [
      {"type": "arrow", "id": "s1", "color": "#E53935FF", "strokeWidth": 4,
       "from": [10.0, 20.0], "to": [200.0, 120.0]},
      {"type": "pixelate", "id": "s2", "rect": [40.0, 40.0, 300.0, 60.0],
       "blockSize": 16}
    ]
  }
  ```

  Shape geometry is in the original's physical pixel coordinates. `captureMode`
  is `null` for origin `clipboard`. `SidecarCodec` preserves unknown top-level
  fields and unknown shape types on write, so that a sidecar written by a newer
  version is not damaged by an older one. Unknown shape types are not rendered
  by an older `Flattener`, and the viewer marks such a capture as containing
  unsupported shapes.
- **R05 Index rebuild trigger.** `HistoryIndex` rebuilds in the background when
  the index file is missing, fails `PRAGMA integrity_check` (quick form), has an
  index schema version different from the build's, or disagrees with a
  directory scan of sidecar count and newest sidecar modification time. During
  a rebuild, the gallery shows the captures found so far.
- **R06 Recovery of PNG files without sidecars.** `HistoryIndex::rebuild`
  asks `CaptureStore` to regenerate a sidecar with the fields derivable from the
  PNG (dimensions, content hash, times from the capture ID or file time),
  `origin` `eidetic`, `recovered` `true`, and empty tags, note, and shapes.
- **R07 Clipboard payload formats.** `ClipboardPayload::build` sets the image
  through `QMimeData::setImageData` (which Qt's Windows clipboard support
  converts to device-independent bitmap formats), adds the registered `PNG`
  clipboard format with PNG bytes, and adds the origin marker format
  `application/x-eidetic-capture-id` holding the capture ID. The exact
  Windows-side format list is verified from the Qt sources named under
  "Primary upstream references" and from the paste matrix. If a paste target
  needs a file reference, adding one requires a user decision.
- **R08 Ingest exclusion.** `ClipboardIngestor` skips clipboard content that
  carries `ExcludeClipboardContentFromMonitorProcessing`, or
  `CanIncludeInClipboardHistory` with value zero, subject to verification
  against the Microsoft clipboard-format documentation.
- **R09 Command-line flags.** `--capture [region|window|fullscreen]` (default
  `region`) and `--hidden`. A second process forwards its flags over
  `SingleInstance` and exits.
- **R10 Single-instance name.** The `QLocalServer` name combines "Eidetic" with
  the current user's security identifier, so that instances are per user. The
  installed and portable builds share the name, so whichever starts second
  forwards to the first.
- **R11 Overlay windows.** One frameless, top-most `OverlayWindow` per screen,
  created hidden at startup and reused, so that the latency budget does not
  include window creation. Screen add and remove events recreate them.
- **R12 DPI awareness.** The process runs per-monitor DPI aware (version two).
  The exact mechanism Qt uses is verified from the Qt sources before the Capture
  tranche.
- **R13 Start at login.** Default off. When enabled, `ShellServices` writes the
  `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` value with `--hidden`.
  In the portable build, enabling it is allowed and the settings dialog states
  that it writes to the registry.
- **R14 Thumbnails.** `ThumbnailCache` produces thumbnails with a longest edge
  of 256 device pixels on a worker thread and stores them as PNG in
  `cache/thumbnails/`. The cache is disposable.
- **R15 Uninstall.** The Inno Setup uninstaller leaves the data root in place
  unless the user selects an option to remove it.
- **R16 Clipboard retry.** `ClipboardPublisher` retries a locked clipboard up to
  five times over 500 ms, then reports a failure signal. The capture remains in
  history.
- **R17 Close behavior.** The first time the gallery is closed, a tray
  notification states that Eidetic is still running in the tray.
- **R18 Paste matrix targets.** Chrome, Edge, Firefox, Slack desktop, Teams,
  Discord, Word, Outlook, PowerPoint, Paint, Paint.NET, and GIMP.

## Module design

### CaptureStore

- **Public surfaces:** every history-changing user action; history survival
  across restarts; de-duplication; pruning; clear all; Recycle Bin delete.
- **Responsibility:** `CaptureStore` writes original PNGs and sidecars
  atomically, computes content hashes, de-duplicates and re-surfaces, sets
  tags, pin, note, and shapes, prunes, clears, and deletes. It notifies
  `HistoryIndex` and emits change signals to the UI.
- **Interface:**

  ```cpp
  class CaptureStore : public QObject {
  public:
    CaptureStore(DataRoot root, HistoryIndex& index, platform::ShellServices& shell);
    AddResult addImage(const QImage& image, Origin origin,
                       std::optional<CaptureMode> mode);  // created or re-surfaced
    std::optional<CaptureRecord> load(const CaptureId& id) const;
    QImage loadOriginal(const CaptureId& id) const;
    void setTags(const CaptureId& id, const QStringList& tags);
    void setPinned(const CaptureId& id, bool pinned);
    void setNote(const CaptureId& id, const QString& note);
    void setAnnotation(const CaptureId& id, const Annotation& annotation);
    void moveToRecycleBin(const CaptureId& id);
    int prune(int cap);       // returns number of captures removed
    int clearAll();           // returns number of captures removed
  signals:
    void captureAdded(CaptureId), captureChanged(CaptureId),
         captureRemoved(CaptureId), writeFailed(QString reason);
  };
  ```

- **Tested:** yes; unit tests with a temporary data root and fake
  `ShellServices`; L08 to L10, L19 to L23, L38.

### SidecarCodec

- **Public surfaces:** the sidecar file format (external contract from
  v1.0.0).
- **Responsibility:** `SidecarCodec` parses and serializes sidecar schema
  version 1, preserves unknown fields and shape types, and migrates older
  schema versions forward.
- **Interface:** `ParseResult parse(QByteArray)`, `QByteArray serialize(const
  CaptureRecord&, const PreservedFields&)`.
- **Tested:** yes; round-trip, unknown-field preservation, malformed input,
  newer-schema input; L09, L11.

### HistoryIndex

- **Public surfaces:** gallery contents and order, search, rebuild after index
  loss.
- **Responsibility:** `HistoryIndex` maintains the SQLite cache of capture
  fields, decides when to rebuild (R05), rebuilds from sidecars, and answers
  queries.
- **Interface:** `void upsert(const CaptureRecord&)`, `void remove(CaptureId)`,
  `QList<IndexRow> query(const HistoryQuery&) const` (free text, tags, date
  range, ordered by last-captured time descending), `void
  rebuildIfInconsistent()`, `signal rebuildProgress(int)`.
- **Tested:** yes; L09, L24 (benchmark), L39.

### Flattener

- **Public surfaces:** every image emitted for a capture (see the surface
  matrix).
- **Responsibility:** `Flattener` renders arrows, rectangle outlines,
  translucent highlights, and pixelate shapes onto a copy of the original, in
  shape order. Pixelate resamples original pixels into uniform block means and
  enforces the block-size floor.
- **Interface:** `QImage render(const QImage& original, const Annotation&
  annotation)`; a pure function with no I/O.
- **Tested:** yes; image comparisons per shape type, L13 leakage tests.

### ClipboardPayload and ClipboardPublisher

- **Public surfaces:** every clipboard write; paste behavior in other
  applications.
- **Responsibility:** `ClipboardPayload::build(const QImage&, const CaptureId&)
  -> std::unique_ptr<QMimeData>` builds the multi-format payload with the origin
  marker. `ClipboardPublisher::publish(CaptureId, PublishKind)` loads the
  original through `CaptureStore`, calls `Flattener::render` for
  `PublishKind::Flattened`, builds the payload, writes the clipboard with retry
  (R16), and emits `published` or `publishFailed`. `ClipboardPublisher::
  publishImage(const QImage&, CaptureId)` serves capture completion.
- **Tested:** yes; payload format tests, L14a to L14c, L14f, L15, L16.

### ClipboardIngestor

- **Public surfaces:** ingest of images from other applications.
- **Responsibility:** `ClipboardIngestor` receives `ClipboardWatcher`
  notifications while `Settings` key `ingest/enabled` is true, discards payloads
  with the origin marker or exclusion flags, extracts the image, and calls
  `CaptureStore::addImage(image, Origin::Clipboard, std::nullopt)`.
- **Interface:** constructed with `ClipboardWatcher&`, `CaptureStore&`, and
  `Settings&`; no public methods besides `setEnabled(bool)`.
- **Tested:** yes; L16 to L18.

### ExportService

- **Public surfaces:** Save a copy; Open in default viewer.
- **Responsibility:** `ExportService` writes flattened PNGs to a user-chosen
  path or to `temp/`, opens temporary files through `ShellServices`, and clears
  `temp/` at startup.
- **Interface:** `bool saveCopy(CaptureId, const QString& path)`, `bool
  openInDefaultViewer(CaptureId)`.
- **Tested:** yes; L14d, L14e.

### DesktopGeometry

- **Public surfaces:** every capture mode's pixel selection; overlay drawing.
- **Responsibility:** `DesktopGeometry` holds the monitor layout captured with
  the frozen frame (physical rectangles, scaling factors, Qt screen mapping) and
  converts between overlay widget coordinates and physical virtual-desktop
  pixels.
- **Interface:** `static DesktopGeometry fromScreens(const
  QList<ScreenInfo>&)`, `QRect toPhysical(const QScreen*, QRectF widgetRect)
  const`, `QRectF toWidget(const QScreen*, QRect physicalRect) const`, `int
  screenAt(QPoint physical) const`.
- **Tested:** yes; synthetic layouts; L04, L06.

### DataLocation and Settings

- **Public surfaces:** where data lives; every setting.
- **Responsibility:** `DataLocation::resolve(QString executableDir)` returns
  the portable `data` folder when `eidetic.portable` exists beside the
  executable, else `%LOCALAPPDATA%\Eidetic` (through
  `QStandardPaths::GenericDataLocation` plus "Eidetic", verified against
  `qstandardpaths_win.cpp`). `Settings` wraps `QSettings` in INI format at
  `<data root>/settings.ini`, declares every key with its default, and is the
  only code that reads or writes settings keys.
- **Interface:** `DataRoot DataLocation::resolve(...)`; typed accessors on
  `Settings` (for example `bool ingestEnabled()`, `HotkeyBinding
  hotkeyBinding()`, `int historyCap()`).
- **Tested:** yes; L31, L17 defaults, L36.

### ThumbnailCache

- **Public surfaces:** tile thumbnails; gallery responsiveness.
- **Responsibility:** `ThumbnailCache` generates and caches thumbnails of the
  flattened image on a worker thread pool and emits `thumbnailReady`.
- **Interface:** `void request(CaptureId)`, `signal thumbnailReady(CaptureId,
  QImage)`, `void invalidate(CaptureId)`.
- **Tested:** yes; off-thread assertion, invalidation on annotation change;
  L24.

### Platform interfaces (HotkeyService, ScreenGrabber, WindowEnumerator, ClipboardWatcher, ShellServices)

- **Public surfaces:** global hotkey; frozen frame; window mode; ingest
  notifications; Recycle Bin, reveal, open, start-at-login, focus restoration,
  non-activating windows.
- **Responsibility:** abstract interfaces in `src/platform/` with Win32
  implementations in `src/platform/win/` and fake implementations in
  `src/platform/fake/` for tests. `HotkeyService` uses `RegisterHotKey` and
  reports conflicts. `ScreenGrabber` reads each monitor with GDI into a
  `FrozenFrame`. `WindowEnumerator` returns visible, uncloaked, non-minimized
  windows in z-order with `DWMWA_EXTENDED_FRAME_BOUNDS`, excluding Eidetic's own
  windows. `ClipboardWatcher` uses `AddClipboardFormatListener` and reports the
  exclusion formats. `ShellServices` wraps `IFileOperation` (Recycle Bin),
  `SHOpenFolderAndSelectItems`, `ShellExecuteW`, the Run registry key,
  foreground restoration, and `WS_EX_NOACTIVATE` window styling.
- **Interface:** one abstract class per service, for example `class
  HotkeyService { virtual HotkeyRegistrationResult registerBinding(const
  HotkeyBinding&) = 0; virtual void unregister() = 0; signal triggered(); }`.
- **Tested:** yes; core behavior through fakes; Win32 implementations through
  integration tests and manual matrix rows.

### SingleInstance

- **Public surfaces:** second launch; `--capture`; `--hidden`.
- **Responsibility:** `SingleInstance` claims the per-user `QLocalServer` name
  (R10), or connects to it, forwards parsed flags, and exits.
- **Interface:** `static std::variant<Primary, Forwarded> claim(const
  CommandLine&)`, `signal commandReceived(CommandLine)`.
- **Tested:** yes; L28.

### CaptureController

- **Public surfaces:** every capture trigger; capture completion; preview;
  focus behavior.
- **Responsibility:** `CaptureController::beginCapture(CaptureMode,
  TriggerSurface)` records the foreground window, requests a `FrozenFrame` and
  window snapshot, builds `DesktopGeometry`, and shows the overlays.
  `completeCapture` crops the selection from the frozen frame, calls
  `CaptureStore::addImage`, calls `ClipboardPublisher::publishImage`, restores
  the foreground window, and shows `PreviewWindow`. It routes hotkey conflicts
  to the notification and `HotkeyDialog`.
- **Interface:** `void beginCapture(CaptureMode, TriggerSurface)`; slots for
  overlay `selectionCompleted` and `cancelled`.
- **Tested:** yes; with fake platform services; L01, L03, L08, L26.

### TrayController and UpdateChecker

- **Public surfaces:** tray icon and menu; quit; update notification.
- **Responsibility:** `TrayController` owns the `QSystemTrayIcon` and its menu
  (Capture, Open gallery, Settings, Quit). `UpdateChecker` queries the GitHub
  Releases API at most once per 24 hours when enabled, compares semantic
  versions, and requests a tray notification.
- **Interface:** `UpdateChecker(Settings&, Clock&)`, `void maybeCheck()`,
  `signal updateAvailable(QVersionNumber, QUrl)`.
- **Tested:** yes; L29, L30.

### OverlayWindow

- **Public surfaces:** the overlay.
- **Responsibility:** `OverlayWindow` draws its screen's part of the frozen
  frame dimmed, the undimmed selection, the live dimension label, the
  capture-mode indicator, and the window highlight; it converts input through
  `DesktopGeometry` and emits physical rectangles.
- **Interface:** `void present(const FrozenFrame&, const DesktopGeometry&,
  CaptureMode)`, `signal selectionCompleted(QRect physical)`, `signal
  cancelled()`, `signal modeChanged(CaptureMode)`.
- **Tested:** yes; L07; manual matrix rows M-OV-1 and M-DPI-1 to M-DPI-3.

### GalleryWindow and HistoryModel

- **Public surfaces:** gallery grid, day groups, single-click re-copy, context
  menu, search, tags, pin, note, clear all, keyboard navigation.
- **Responsibility:** `HistoryModel` (a `QAbstractItemModel`) presents
  `HistoryIndex` query results as day groups and tiles. `GalleryWindow` hosts a
  `QListView` with uniform item sizes, the search box, and the context menu,
  and routes every action to `ClipboardPublisher`, `ExportService`,
  `ShellServices`, or `CaptureStore`.
- **Interface:** Qt model and view; no history writes.
- **Tested:** yes; L14a, L14b, L14d to L14f, L22, L24, L39, L40.

### ViewerWindow

- **Public surfaces:** viewer and edit mode.
- **Responsibility:** `ViewerWindow` displays a capture in a `QGraphicsView`,
  implements zoom, pan, navigation, fullscreen, and close-to-tile, and in edit
  mode edits shapes as `QGraphicsItem` subclasses with a `QUndoStack` (limit
  zero). It saves the annotation through `CaptureStore::setAnnotation` when
  each undo command is pushed, and offers "Save redacted copy".
- **Interface:** `void open(CaptureId, ViewerMode)`, `signal
  closedOnCapture(CaptureId)`.
- **Tested:** yes; L11, L12, L14c, L27, L38.

### PreviewWindow, SettingsDialog, HotkeyDialog, FirstRunDialog

- **Public surfaces:** post-capture preview; settings; hotkey rebinding; first
  run.
- **Responsibility:** `PreviewWindow` shows a non-activating thumbnail and
  routes a click to `ViewerWindow::open(id, ViewerMode::Edit)`.
  `SettingsDialog` edits `Settings`. `HotkeyDialog` records a key combination
  and calls `HotkeyService::registerBinding` to test it before saving.
  `FirstRunDialog` presents the ingest choice and the hotkey.
- **Tested:** yes; L36, L37.

### Packaging and site

- **Public surfaces:** installer, portable zip, package-manager manifests,
  website.
- **Responsibility:** `packaging/inno/eidetic.iss` builds the per-user
  installer from `windeployqt` output; `packaging/portable/` builds the zip with
  `eidetic.portable`; `packaging/winget/`, `packaging/scoop/`, and
  `packaging/chocolatey/` hold manifests; `site/` holds the static page and its
  platform-detection script.
- **Tested:** yes; L33 to L35.

## Governance and controlled vocabulary

### Governance documents to read line by line downstream

Every downstream tranche document, tasking document, review, audit, and
delegated task must require line-by-line reading of these documents and pass
the mandate forward.

Bundled depot, at
`C:\Users\brend\.claude\skills\development-policies\references\` until the
Foundation tranche copies them to the repository root:

1. `STYLE-architecture.md`: responsible-entity repair, one invariant per
   entity, anti-fix prohibition, authorization boundary, green-state discipline.
2. `STYLE-verification.md`: contract-level and visual verification,
   multi-surface verification, weak-proxy prohibition.
3. `STYLE-workflow-docs.md`: required sections, handoff packet, primary-goal
   lock, revalidation.
4. `STYLE-workflow-vocabulary.md`: workflow terms (tranche, lock item,
   red-state repro, handoff packet).
5. `STYLE-upstream-contracts.md`: primary-source reading, divergence rules.
6. `STYLE-agent-handoffs.md`: sender and receiver obligations.
7. `STYLE-agent-language.md`: mandatory whenever prose uses ownership,
   contract, boundary, layer, invariant, compatibility, verification, source, or
   responsibility language. Its expansion rules apply to every downstream
   document.
8. `STYLE-writing.md`: prose rules, including numerals (spell out zero to nine).
9. `STYLE-docs.md`: sentence-case headings, no `---` separators, list
   parallelism.
10. `STYLE-git.md`: commit message rules and the OneFlow branching model.

Repository root:

11. `STYLE-vocabulary.md`: Eidetic domain vocabulary (ratified).

Not applicable: `STYLE-julia.md`, `STYLE-julia--instructional-interactive-repl.md`,
and `STYLE-makie.md`, because Eidetic contains no Julia or Makie code.

Missing and required: a C++ style authority (`STYLE-cpp.md`). See "Open
questions". The depot's `CONTRIBUTING.md` and `STYLE-python.md` are listed by
the `development-policies` skill but do not exist; `STYLE-python.md` does not
apply. A repository `CONTRIBUTING.md` is not required by this PRD.

### Vocabulary decisions

- The ratified domain terms are in `STYLE-vocabulary.md`. Key terms: capture,
  frozen frame, overlay, capture mode, history, gallery, tile, day group,
  viewer, edit mode, preview, shape, annotation, flatten, redaction, redacted
  copy, sidecar, index, origin, ingest, re-copy, re-surface, last-captured time,
  prune, pin, content hash, note.
- "Index" means only the disposable SQLite cache. The specification's "metadata
  store" maps to sidecars (authoritative) plus the index (cache).
- "Origin" replaces "source" for how a capture entered history, because
  `STYLE-agent-language.md` restricts "source".
- "Screenshot" may appear only in marketing copy, the website, and package
  descriptions.

### Terms to avoid

`snip`, `shot`, `item` or `entry` (for a capture), `library`, `archive`,
`markup`, `layer` (for annotation), `burn`, `bake`, `blur` (for redaction),
`metadata store`, `database` (as authoritative), `trim`, `evict`, `bump`,
`star`, `favorite`, `toast` (for preview), `source of truth`, and unexpanded
`owner`, `wrapper`, `layer`, `boundary`, `contract`.

## Primary upstream references

No upstream primary source has been read for this PRD. No
`codebases-and-documentation` folder exists in the workspace. Each source below
must be read line by line by the first tranche that depends on the contract it
defines, and the tranche document must name it. Recommended: clone `qtbase` at
the pinned LTS tag into `d:\Research\codebases-and-documentation\qtbase`
before the Foundation tranche is tasked.

### Qt 6 (pinned LTS tag)

File paths are the expected locations in `qtbase`; the reading tranche confirms
them at the pinned tag.

- `src/plugins/platforms/windows/qwindowsmimeregistry.cpp` (or
  `qwindowsmime.cpp` in older layouts): image clipboard formats on Windows; R07,
  L15.
- `src/plugins/platforms/windows/qwindowsclipboard.cpp`: clipboard ownership
  and change handling; L16, L18.
- `src/plugins/platforms/windows/qwindowsscreen.cpp`: screen geometry and
  `grabWindow`; L04, L25.
- `src/plugins/platforms/windows/qwindowscontext.cpp`: DPI awareness setup;
  R12.
- `src/gui/kernel/qhighdpiscaling.cpp`: device-independent to device pixel
  mapping across screens; L04.
- `src/gui/kernel/qclipboard.cpp`, `src/corelib/kernel/qmimedata.cpp`.
- `src/corelib/io/qsavefile.cpp`: atomic write semantics; contract 1.
- `src/corelib/io/qstandardpaths_win.cpp`: `%LOCALAPPDATA%` resolution; L31.
- `src/network/socket/qlocalserver.cpp` and `qlocalserver_win.cpp`:
  single-instance naming; R10.
- `src/gui/util/qundostack.cpp`: undo limit semantics; L12.
- `src/widgets/util/qsystemtrayicon.cpp`: tray behavior.
- `src/widgets/graphicsview/`: `QGraphicsScene` item selection and transforms;
  L11.
- `src/plugins/sqldrivers/sqlite/` and the bundled SQLite build options: R05,
  L39.
- Qt documentation: "High DPI" (`https://doc.qt.io/qt-6/highdpi.html`),
  "Supported platforms" (`https://doc.qt.io/qt-6/supported-platforms.html`),
  "Qt for Windows deployment" (`https://doc.qt.io/qt-6/windows-deployment.html`),
  and the Qt LGPL obligations (`https://www.qt.io/licensing/open-source-lgpl-obligations`);
  D01, D03, D36.

### Win32 (Microsoft Learn)

- `RegisterHotKey`: `https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-registerhotkey`; L01, L02.
- `DwmGetWindowAttribute` and `DWMWINDOWATTRIBUTE` (`DWMWA_EXTENDED_FRAME_BOUNDS`, `DWMWA_CLOAKED`): `https://learn.microsoft.com/windows/win32/api/dwmapi/ne-dwmapi-dwmwindowattribute`; L05.
- `AddClipboardFormatListener`: `https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-addclipboardformatlistener`; L18.
- Clipboard formats, including the cloud clipboard and clipboard history formats: `https://learn.microsoft.com/windows/win32/dataxchg/clipboard-formats`; R08, L17.
- Standard clipboard formats (`CF_DIB`, `CF_DIBV5`): `https://learn.microsoft.com/windows/win32/dataxchg/standard-clipboard-formats`; L15.
- High DPI desktop application development: `https://learn.microsoft.com/windows/win32/hidpi/high-dpi-desktop-application-development-on-windows`; L04, R12.
- `BitBlt` and `CAPTUREBLT`: `https://learn.microsoft.com/windows/win32/api/wingdi/nf-wingdi-bitblt`; L25.
- `SetForegroundWindow` foreground rules: `https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-setforegroundwindow`; L26.
- Extended window styles (`WS_EX_NOACTIVATE`): `https://learn.microsoft.com/windows/win32/winmsg/extended-window-styles`; L26, L37.
- `IFileOperation`: `https://learn.microsoft.com/windows/win32/api/shobjidl_core/nn-shobjidl_core-ifileoperation`; L23.
- `SHOpenFolderAndSelectItems`: `https://learn.microsoft.com/windows/win32/api/shlobj_core/nf-shlobj_core-shopenfolderandselectitems`.
- Run and RunOnce registry keys: `https://learn.microsoft.com/windows/win32/setupapi/run-and-runonce-registry-keys`; R13.
- Desktop Duplication API (conditional on L25 escalation): `https://learn.microsoft.com/windows/win32/direct3ddxgi/desktop-dup-api`.

### Distribution and services

- GitHub REST API "Get the latest release": `https://docs.github.com/rest/releases/releases#get-the-latest-release`; D14, L35.
- Inno Setup documentation: `https://jrsoftware.org/ishelp/`; D30.
- winget manifest documentation: `https://learn.microsoft.com/windows/package-manager/package/manifest`; L34.
- Scoop app manifests: `https://github.com/ScoopInstaller/Scoop/wiki/App-Manifests`; L34.
- Chocolatey package creation: `https://docs.chocolatey.org/en-us/create/create-packages`; L34.
- SignPath Foundation terms: `https://signpath.org/`; D15.
- aqtinstall documentation: `https://aqtinstall.readthedocs.io/`; D01.

### Prior art (behavior reference only)

Flameshot (`flameshot-org/flameshot`), ShareX (`ShareX/ShareX`), and Greenshot
(`greenshot/greenshot`) are GPLv3. Contributors may study their behavior. No
code from them may be copied or adapted (D36, L33).

### Known uncertainties

These are inferences, not verified facts. Each must be resolved from the
primary sources above before the dependent tranche is tasked, and escalated to
the user if it blocks implementation.

- U1: How Qt 6 lays out mixed-DPI screens in device-independent coordinates,
  and whether `DesktopGeometry` must read native physical monitor rectangles
  instead of `QScreen::geometry()`.
- U2: Which clipboard formats Qt writes for `QMimeData::setImageData` on
  Windows, and whether its `CF_DIBV5` alpha handling causes black pastes in any
  matrix target.
- U3: Whether `RegisterHotKey` hotkeys fire while an elevated application has
  focus, and whether an unelevated overlay can display over it.
- U4: Whether GDI capture of two 4K monitors meets the 150 ms budget.
- U5: Whether the Windows 11 shell's Print Screen handling affects users who
  rebind to Print Screen.
- U6: How GDI capture renders HDR-enabled monitors.
- U7: Whether the clipboard exclusion formats in R08 are documented as named.

## Tranche gates

### Required green checks at tranche start and end

The Foundation tranche starts from the current repository state (this PRD,
`STYLE-vocabulary.md`, `Docs/eidetic-features.md`; no build). It ends with the
first green state. Every later tranche starts and ends with all of these green:

- CMake configure and build, Debug and Release, MSVC x64, on the GitHub Actions
  Windows runner.
- All Qt Test suites (`ctest --output-on-failure`), including offscreen widget
  tests (`QT_QPA_PLATFORM=offscreen` where the test does not need a real
  window system).
- `clang-format --dry-run --Werror` over `src/` and `tests/`.
- `clang-tidy` with the repository configuration, with zero new warnings.
- `platform-leak-check`: no Win32 headers outside `src/platform/win/`.
- `core-macos`: `eidetic_core` and its tests build and pass on a macOS runner.
- `governance-check`: the governance documents named in this PRD exist at the
  repository root (from the end of the Foundation tranche onward).

### Required docs, examples, or integration outputs

- `Docs/manual-matrix.md` lists every manual matrix row named in the
  primary-goal lock (M-HK, M-OV, M-DPI, M-WIN, M-FS, M-CB, M-ING, M-DEL, M-FOC,
  M-NET, M-PORT, M-PKG). Each tranche that touches a row's contract executes the
  row and records the result, the hardware, and the Windows build in its
  completion report.
- Benchmarks `bench_gallery` (L24) and the capture timing log (L25) run in the
  tranches that touch them, with results recorded.
- `README.md` describes build, test, and run steps from the Foundation tranche
  onward, and installation from the Release tranche onward.

### Migration and compatibility verification obligations

- From the first tranche that writes sidecars: a test that loads every sidecar
  fixture in `tests/fixtures/sidecars/` (one per schema version and one with
  unknown fields) and asserts that unknown fields survive a write.
- Before v1.0.0, format changes are allowed (D31) but must update the fixtures
  and the schema version.
- At v1.0.0, the Release tranche freezes the fixtures as the compatibility
  baseline for later PRDs.

### Tranche rules

- Every tranche begins from a green state and ends with every gate above green,
  the matrix rows it touches executed and recorded, and no unauthorized change
  to a settled decision.
- Deep internal changes are allowed within the authorized disruption boundary
  when they improve the design.
- External breaking changes after v1.0.0 require explicit user approval and the
  migration obligations above; this PRD authorizes none.
- A tranche that cannot keep every gate green from start to end must be split,
  or escalated to the user.
- A Foundation tranche is required first: build system, CI gates, governance
  documents, `DataLocation`, `Settings`, platform interface skeletons with
  fakes, and `SidecarCodec` schema version 1.

## Handoff packet

- **Active authorities:** the 10 governance documents listed under
  "Governance documents to read line by line downstream", read line by line;
  `STYLE-agent-language.md` is mandatory because this work uses ownership,
  contract, boundary, invariant, and verification language; `STYLE-vocabulary.md`
  (ratified); this PRD once its status is `Approved`.
- **Parent documents:** `Docs/eidetic-features.md` (user statement, reproduced
  verbatim above); this PRD.
- **Settled decisions and non-negotiables:** D01 to D36; derived decisions R01
  to R18 once the PRD is approved; the non-negotiable protections under
  "Authorized disruption boundary".
- **Authorization boundary:** greenfield; all internal design is free within
  the module map and settled decisions; forbidden items are listed under
  "Internal redesign forbidden"; no external contract exists before v1.0.0;
  formats freeze at v1.0.0.
- **Current-state diagnosis:** no code exists. Five specification gaps are
  resolved by D04, D05, D10, D11, and D24 (see "Current-state architecture").
  No C++ style authority exists.
- **Primary-goal lock:** L01 to L41, each with its own non-completion
  condition, red-state repro, closing entity, and verification artifact.
- **Direct red-state repros:** the red-state repro bullet of each lock item.
  The decisive ones are L04 (100%, 150% left, 200% above), L05 (invisible
  border strip), L13 (semi-transparent mosaic or non-uniform block), L14a to
  L14e (original emitted for an annotated capture), L16 (re-copy re-surfaces),
  and L26 (paste after capture misses the text editor).
- **Responsible entities, invariants, consumers, and forbidden duplicates:**
  - `CaptureStore` alone writes history files and capture fields. Consumers:
    `CaptureController`, `ClipboardIngestor`, `GalleryWindow`, `ViewerWindow`,
    `HistoryIndex::rebuild`. Forbidden: any other writer under the history
    folder. Artifact: L10 code check and file-hash test.
  - `Flattener::render` alone flattens. Consumers: `ClipboardPublisher`,
    `ExportService`, `ThumbnailCache`, Save redacted copy. Forbidden: painting
    shapes onto an image anywhere else, except `ViewerWindow`'s live
    `QGraphicsScene` display. Artifact: L13 and L14a to L14e.
  - `ClipboardPayload::build` alone builds clipboard data, and
    `ClipboardPublisher` alone calls `setMimeData`. Forbidden: any other
    `setMimeData` or `setImage` call. Artifact: L15, L16.
  - `ClipboardIngestor` alone decides ingest. Artifact: L16 to L18.
  - `DesktopGeometry` alone maps coordinates. Forbidden: scaling-factor
    arithmetic in `OverlayWindow`, `CaptureController`, or platform code.
    Artifact: L04.
  - `DataLocation::resolve` alone resolves the data root. Artifact: L31.
  - `Settings` alone reads and writes settings keys and holds defaults.
    Artifact: L17 defaults test.
  - `UpdateChecker` alone creates `QNetworkAccessManager`. Artifact: L30 build
    check.
  - `CaptureController::beginCapture` alone starts captures from all four
    trigger surfaces. Artifact: one test per surface.
- **Exact files or surfaces in scope:** everything under `src/`, `tests/`,
  `packaging/`, `site/`, `Docs/`, the root CMake files, `.github/workflows/`,
  `.clang-format`, `.clang-tidy`, `LICENSE`, `THIRD-PARTY-NOTICES.md`,
  `README.md`, and the root governance documents.
- **Exact files or surfaces out of scope:** `Docs/eidetic-features.md` (read
  only); `STYLE-vocabulary.md` (changes only with user approval); any macOS
  implementation under `src/platform/mac/`; Homebrew; the items under "Out of
  scope".
- **Required upstream primary sources:** the list under "Primary upstream
  references", read line by line by the first tranche that depends on each
  contract; uncertainties U1 to U7 resolved before the dependent tranche is
  tasked.
- **Green-state gates:** the list under "Required green checks at tranche start
  and end", plus the manual matrix rows and benchmarks each tranche touches.
- **Stop conditions:**
  - a settled decision appears wrong or conflicts with an upstream primary
    source
  - an uncertainty U1 to U7 resolves against the design (for example, GDI misses
    the 150 ms budget)
  - a responsibility would need to live in two modules
  - a gate cannot stay green within one tranche
  - a governance document conflicts with this PRD
  - a new domain term is needed
  - a paste target requires a file-reference clipboard format
  - any external-facing format change after v1.0.0
- **Regression expectations:** each lock item's verification artifact remains
  in the test suite or manual matrix permanently. No later tranche may delete or
  weaken one without user approval.

## Testing and verification decisions

- **What must stay green throughout:** the gates under "Tranche gates"; the
  full Qt Test suite; the platform-leak and macOS core checks.
- **What examples or integration artifacts must be checked:**
  - image-comparison tests for `Flattener`, with reference PNGs in
    `tests/fixtures/flatten/` and exact pixel comparison (no tolerance for
    pixelate blocks)
  - offscreen widget tests for `OverlayWindow`, `GalleryWindow`, `ViewerWindow`,
    `PreviewWindow`, and the dialogs
  - integration tests with helper processes in `tests/helpers/` for hotkey
    conflicts, clipboard ingest, single instance, and foreground restoration;
    these run on CI where the runner's desktop session allows, and locally
    otherwise, with the limitation recorded
  - benchmarks `bench_gallery` and the capture timing log
  - the manual matrix in `Docs/manual-matrix.md`, including the R18 paste
    targets and mixed-DPI hardware rows
- **Weak proxies that are not sufficient alone:** "the suite passes", "the
  overlay window exists", "the clipboard has data", "the file exists". Each lock
  item names the stronger artifact.
- **What migration verification is required:** the sidecar fixture tests under
  "Migration and compatibility verification obligations". No external breaking
  change is authorized, so no other migration verification applies.

## Out of scope

- OCR and text extraction (specification section 8).
- Scrolling-window capture (specification section 8).
- GIF and video capture (specification section 8).
- Cloud sync and share links (specification section 8).
- Paid tiers, licensing, and activation (specification section 8).
- Text annotation (D07); the shape schema keeps room for it.
- The macOS build, its screen recording permission handling, and Homebrew
  (D02); a later PRD.
- Automatic download and installation of updates (D14).
- MSI packages and enterprise deployment (D30).
- Translations (D27); strings are `tr()`-ready.
- Capturing a window's own content when it is overlapped (D20).
- Dragging captures out of the gallery into other applications: not in the
  specification; not built unless the user adds it.
- Accurate HDR capture: behavior on HDR monitors is documented, not engineered
  (U6), unless the user reopens it.

## Open questions

- **OQ1 C++ style authority.** No `STYLE-cpp.md` exists, and the governance
  depot has no C++ guide. Owner: project owner. Suggested resolution: before
  the Foundation tranche is tasked, ratify a short `STYLE-cpp.md` that adopts
  the Qt coding conventions with project rules (naming as in
  `STYLE-vocabulary.md`, error handling, ownership with `std::unique_ptr` and
  Qt parent ownership, no exceptions across Qt signal boundaries), enforced by
  `.clang-format` and `.clang-tidy`.
- **OQ2 Windows on ARM64.** Owner: project owner. Suggested resolution: x64
  only for v1.0.0 (x64 emulation covers ARM64 devices); revisit after release.
- **OQ3 Update check for package-manager installs.** Owner: project owner.
  Suggested resolution: keep the check on (specification default), and have the
  notification name the package manager command when the installation path
  matches a winget, Scoop, or Chocolatey layout.
- **OQ4 Reference hardware.** Owner: project owner. Suggested resolution: name
  the two-monitor 4K machine (L25) and the mid-range SSD laptop (L24) in
  `Docs/manual-matrix.md` before the Capture and Gallery tranches.
- **OQ5 Publisher identity.** Owner: project owner. Suggested resolution:
  choose the publisher name and package identifiers (for example the winget
  identifier) and the GitHub organization or account before the Release
  tranche; this PRD records no personal names.
- **OQ6 Website domain.** Owner: project owner. Suggested resolution: the
  GitHub Pages default domain for v1.0.0; a custom domain later.
- **OQ7 Upstream checkouts.** Owner: project owner. Suggested resolution: create
  `d:\Research\codebases-and-documentation\` with `qtbase` at the pinned LTS tag
  before the Foundation tranche is tasked, so that U1, U2, and R12 can be
  resolved from source.

## Further notes

- Prior commercial and open-source tools compete on capture; Eidetic competes
  on history and annotation (specification preamble). Tranche ordering should
  reach a usable capture-to-history-to-re-copy loop early, after the
  Foundation tranche, because that loop is the product's core.
- Specification sections 1 and 6 interact with D10: the global hotkey takes
  `Shift+F11` from every application, including the viewer's own key handling.
  The viewer's `F11` (fullscreen) is unaffected.
- Single delete to the Recycle Bin (D25) means a deleted capture's original,
  including unredacted content, remains recoverable from the Recycle Bin until
  emptied. The documentation states this beside the redaction note (D24).
- The `development-policies` skill states that mutating git operations remain
  the project owner's responsibility unless the user instructs otherwise.
  Downstream agents must not commit, branch, or push without that instruction.
