---
date-created: 2026-12-12T00:03:24
date-updated: 2026-12-13T20:12:46
---

# Controlled vocabulary

This file is the authoritative terminology reference for Eidetic.
All code, documentation, tests, tranche documents, issue reports, and pull
requests must use the canonical terms defined here. Proscribed terms must not
appear in any identifier, type name, function name, field name, settings key,
sidecar key, command-line flag, or user-visible string.

**This list is not exhaustive and is not final.** Any agent, contributor, or
automated tool that needs to coin a new term, or is uncertain whether an
existing term applies, must raise the question with the project owner before
implementing anything. If a decision is made, this file must be updated with
explicit approval. No amendment or exception may be made unilaterally.

All agents and contributors who read this file must also pass it forward.
If you generate downstream instructions, tranche documents, tasking documents,
review requests, audit scopes, or delegated task descriptions, you must restate
the applicable vocabulary constraints there as well. Governance obligations do
not stop at the current document boundary.

Workflow-process terms such as tranche, lock item, and handoff packet are
defined in `STYLE-workflow-vocabulary.md`, not here.

## Reader-facing prose versus code identifiers

Controlled vocabulary distinguishes reader-facing prose from exact code names.
Use the spaced English term in prose. Use the identifier form only when
referring to an exact type, function, field, settings key, sidecar key, or
command-line flag.

Examples:

- Write "last-captured time" in prose; write `lastCapturedAt` only for the
  exact sidecar key or C++ member.
- Write "content hash" in prose; write `contentHash` only for the exact sidecar
  key or C++ member.
- Do not wrap ordinary prose terms in code font. Code font marks exact syntax.

## Identifier forms

C++ identifiers follow the naming rules of the project's C++ style authority.
Until that authority is ratified, use these forms: types in `UpperCamelCase`
(`Capture`, `CaptureStore`), functions and members in `lowerCamelCase`
(`lastCapturedAt`), sidecar JSON keys in `lowerCamelCase`, and command-line
flags in lowercase with hyphens (`--capture`, `--hidden`).

## User-facing text

The word "screenshot" may appear in marketing copy, the website, and package
descriptions, because it is the word users search for. Inside the application
user interface and in all code, use "capture".

## Entries (alphabetical order)

### `annotation`

**Part of speech:** noun

**Definition:** The ordered set of shapes attached to one capture. The
annotation is stored in the capture's sidecar and is never written into the
original PNG.

**Usage notes:** A capture with an empty shape list has no annotation. Use
"shape" for one element of the annotation.

**Proscribed alternates:** `layer`, `markup`, `drawing`, `overlay` (overlay
means the selection surface; see `overlay`).

### `capture` (noun)

**Part of speech:** noun

**Definition:** One stored image in history: an original PNG file plus its
sidecar, identified by a capture ID.

**Usage notes:** A capture has an origin of `eidetic` or `clipboard`. Images
filed by ingest are captures too.

**Proscribed alternates:** `snip`, `shot`, `item`, `entry`, `record`,
`screenshot` (inside the application and in code).

### `capture` (verb)

**Part of speech:** verb

**Definition:** To take an image of the screen through the overlay, from any
trigger surface: hotkey, tray menu, gallery button, or the `--capture`
command-line flag.

**Proscribed alternates:** `snip`, `grab` (in user-visible text; `grab` may
describe the low-level screen read inside `ScreenGrabber`).

### `capture ID`

**Part of speech:** noun

**Definition:** The unique, sortable, file-name-safe identifier of a capture.
The PNG file, sidecar file, and thumbnail cache entry share the capture ID as
their base name.

**Proscribed alternates:** `uuid` (unless the format actually is a UUID),
`key`, `name`.

### `capture mode`

**Part of speech:** noun

**Definition:** One of `region`, `window`, or `fullscreen`. The capture mode
decides how a click or drag on the overlay selects pixels from the frozen
frame. `Tab` cycles the capture mode while the overlay is open.

**Proscribed alternates:** `snip mode`, `capture type`.

### `clear all`

**Part of speech:** noun (command name)

**Definition:** The confirmed command that permanently deletes every unpinned
capture and its files.

**Proscribed alternates:** `reset`, `wipe`, `purge`.

### `content hash`

**Part of speech:** noun

**Definition:** The SHA-256 digest of a capture's decoded pixel data together
with its pixel dimensions. It identifies identical images regardless of PNG
encoding.

**Usage notes:** The content hash is computed only by `CaptureStore`. It is the
basis of de-duplication.

**Proscribed alternates:** `checksum`, `fingerprint`, `file hash`.

### `day group`

**Part of speech:** noun

**Definition:** A gallery section that holds the captures whose last-captured
time falls on one local calendar day, headed "Today", "Yesterday", or a date.

**Proscribed alternates:** `bucket`, `section`, `folder`.

### `edit mode`

**Part of speech:** noun

**Definition:** The viewer mode in which the user creates, selects, changes,
and deletes shapes. Zoom and pan remain available in edit mode.

**Proscribed alternates:** `editor`, `markup mode`, `annotate window`.

### `flatten` / `flattened image`

**Part of speech:** verb / noun

**Definition:** To render a capture's original image and its annotation into
one image. Pixelate shapes are resampled from the original pixels, not drawn
on top.

**Usage notes:** Only the `Flattener` module flattens. Every copy and export
surface emits the flattened image, except "Copy original".

**Proscribed alternates:** `burn`, `merge`, `composite`, `bake`.

### `frozen frame`

**Part of speech:** noun

**Definition:** The in-memory image of every monitor, read at the moment a
capture is triggered, together with the window list snapshotted at the same
moment. The overlay displays the frozen frame. Every capture mode crops its
result from the frozen frame.

**Proscribed alternates:** `snapshot`, `buffer`, `background image`.

### `gallery`

**Part of speech:** noun

**Definition:** The application window that browses history as a grid of tiles
grouped by day.

**Proscribed alternates:** `browser`, `library view`, `history window`.

### `history`

**Part of speech:** noun

**Definition:** The persistent set of all captures on the user's machine.

**Proscribed alternates:** `library`, `archive`, `collection`.

### `index`

**Part of speech:** noun

**Definition:** The disposable SQLite search cache built from the sidecars. The
index can be deleted at any time without data loss.

**Usage notes:** The index is never the authoritative record of any capture
field. Sidecars are.

**Proscribed alternates:** `database` (as if authoritative), `metadata store`,
`catalog`.

### `ingest`

**Part of speech:** verb / noun

**Definition:** To file an image that another application placed on the
clipboard into history as a capture with origin `clipboard`.

**Proscribed alternates:** `import`, `sniff`, `capture` (for this act).

### `last-captured time`

**Part of speech:** noun

**Definition:** The time a capture was most recently taken or re-surfaced. It
orders the gallery, assigns the day group, and orders pruning.

**Usage notes:** File modification times are never used for these purposes.
The creation time of a capture is a separate field and does not change on
re-surface.

**Proscribed alternates:** `modified time`, `mtime`, `updated time`.

### `note`

**Part of speech:** noun

**Definition:** An optional free-text description attached to one capture and
stored in its sidecar. Free-text search matches notes and tags.

**Proscribed alternates:** `comment`, `caption`, `description`.

### `origin`

**Part of speech:** noun

**Definition:** How a capture entered history: `eidetic` for captures taken
through the overlay, `clipboard` for ingested images.

**Proscribed alternates:** `source` (reserved by `STYLE-agent-language.md`).

### `original` / `original PNG`

**Part of speech:** noun

**Definition:** The PNG file written when a capture is created. Eidetic never
modifies or rewrites the original PNG after it is written.

**Proscribed alternates:** `raw`, `base image`, `master`.

### `overlay`

**Part of speech:** noun

**Definition:** The full-screen, dimmed selection surface that displays the
frozen frame across all monitors while the user selects a region, window, or
monitor.

**Proscribed alternates:** `snipper`, `picker`, `selector`.

### `pin` / `pinned`

**Part of speech:** verb / adjective

**Definition:** To mark a capture so that pruning and clear all never delete
it.

**Proscribed alternates:** `star`, `favorite`, `lock`, `keep`.

### `preview`

**Part of speech:** noun

**Definition:** The small, non-activating thumbnail window shown in a screen
corner for a few seconds after a capture completes. Clicking the preview opens
the viewer in edit mode.

**Proscribed alternates:** `toast`, `popup`, `notification`.

### `prune`

**Part of speech:** verb

**Definition:** To permanently delete the oldest unpinned captures, ordered by
last-captured time, when history exceeds the history cap.

**Proscribed alternates:** `trim`, `evict`, `rotate`, `clean up`.

### `re-copy`

**Part of speech:** verb

**Definition:** To place an existing capture's flattened image back on the
clipboard, as a single left-click on a tile does.

**Usage notes:** A re-copy does not change the last-captured time and is never
ingested.

**Proscribed alternates:** `restore`, `recopy`, `paste back`.

### `redaction`

**Part of speech:** noun

**Definition:** A pixelate shape. On flattening, each block of a redaction
becomes the uniform mean of the original pixels beneath it.

**Proscribed alternates:** `blur`, `censor`, `mask`, `obfuscation`.

### `redacted copy`

**Part of speech:** noun

**Definition:** A new capture created from the flattened image of an existing
capture by "Save redacted copy". The existing capture is unchanged.

**Proscribed alternates:** `burned copy`, `sanitized copy`.

### `re-surface`

**Part of speech:** verb

**Definition:** To move an existing capture to the top of history by updating
its last-captured time, because a new image with the same content hash was
captured or ingested.

**Proscribed alternates:** `bump`, `refresh`, `touch`.

### `shape`

**Part of speech:** noun

**Definition:** One element of an annotation: an arrow, rectangle outline,
translucent highlight, or pixelate shape. Each shape carries its own color and
stroke width, and pixelate shapes carry a block size.

**Proscribed alternates:** `markup`, `drawing`, `object`, `item`.

### `sidecar`

**Part of speech:** noun

**Definition:** The per-capture JSON file `<capture ID>.json` stored beside the
original PNG. The sidecar is the authoritative record of every capture field
other than pixels.

**Proscribed alternates:** `metadata file`, `manifest`, `descriptor`.

### `tile`

**Part of speech:** noun

**Definition:** One thumbnail cell in the gallery, showing a capture with its
last-captured time and pixel dimensions.

**Proscribed alternates:** `card`, `cell`, `item`, `thumbnail` (for the cell
itself; "thumbnail" names the small image inside the tile).

### `viewer`

**Part of speech:** noun

**Definition:** The window that displays one capture at readable size, with
zoom, pan, previous and next navigation, fullscreen mode, and edit mode.

**Proscribed alternates:** `preview window`, `image window`, `lightbox`.

## Settings keys

Each settings key below is a key in the file `settings.ini` in the data root
(PRD decision R03). The table in `src/core/Settings.cpp` is the only
declaration of each settings key's default value. A change to a settings key
requires the project owner's approval and an update to this list.

- `settings/version`: decimal integer; the version of the settings key set
  that the file follows.
- `hotkey/binding`: hotkey binding text; the key combination of the global
  hotkey that starts a capture.
- `ingest/enabled`: `true` or `false`; whether ingest files images that other
  applications place on the clipboard.
- `preview/enabled`: `true` or `false`; whether the preview appears after a
  capture completes.
- `history/cap`: decimal integer; the number of captures history holds before
  pruning removes the oldest unpinned captures.
- `startAtLogin/enabled`: `true` or `false`; whether Eidetic starts when the
  user signs in to Windows.
- `updateCheck/enabled`: `true` or `false`; whether Eidetic queries the latest
  release at most once per 24 hours.
- `updateCheck/lastCheckedAt`: UTC timestamp or empty; the time of the most
  recent update check, or no time when no update check has run.
- `firstRun/completed`: `true` or `false`; whether the user has completed the
  first-run choices for ingest and the hotkey.
- `gallery/firstCloseNoticeShown`: `true` or `false`; whether Eidetic has
  shown the tray message, on the first close of the gallery, that Eidetic
  still runs in the tray.
