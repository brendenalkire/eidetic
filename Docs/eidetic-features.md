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
