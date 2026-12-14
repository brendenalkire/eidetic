---
date-created: 2026-12-13T17:39:15
workflow-instrument: Tasking plan
workflow-status: Approved
workflow-agent-thread-id: claude-code/f7c9dca5-947f-4213-951c-f455d3dc0e97
workflow-location: d:\Research\Eidetic
workflow-production-id: amber-lattice-recall
workflow-prd: .workflow-docs/202612112308_eidetic-windows-v1/01_prd.md
workflow-tranche: .workflow-docs/202612112308_eidetic-windows-v1/02_tranches.md
---

# Tasks for Tranche 2: Core domain types and persistence contracts

## Summary of the pre-tranche and post-tranche states

### Before the tranche

Branch `main` of `brendenalkire/eidetic` holds one commit, `a03374c` ("Add
repository skeleton, governance documents, and CI gates"). CI run
`49187371794` on that commit passed all eight required checks, G1 to G8,
including `G6 core-macos` on the `macos-15` arm64 runner. Branch protection on
`main` requires those eight checks. Pull request 2 (`docs/tranche-01-report`)
records the Tranche 1 completion results and is open with green checks.

The core library `eidetic_core` contains one function,
`eidetic::core::buildVersion()`. The target `eidetic_platform` is an
`INTERFACE` CMake library with no header. No domain type exists: there is no
capture ID, no capture field set, no shape, no annotation, no hotkey binding,
no resolver of the data folder, no settings store, no sidecar reader or
writer, and no platform interface or fake. The ownership check
`tools/checks/ownership_check.py` already allows `QSettings` only in
`src/core/Settings.h` and `src/core/Settings.cpp`, and `QStandardPaths` only in
`src/core/DataLocation.h` and `src/core/DataLocation.cpp`, but neither file
exists yet.

### After the tranche

`eidetic_core` defines the value types that every later tranche passes
between modules, and three modules that each hold one persistence rule alone:

- `CaptureId` generates, parses, and orders capture IDs in the R02 form
  `20261212T000324Z-7f3a9c`.
- `Origin`, `CaptureMode`, the four shape types (arrow, rectangle outline,
  translucent highlight, pixelate), `UnsupportedShape`, `Annotation`, and
  `CaptureRecord` hold every sidecar field of schema version 1.
- `HotkeyBinding` parses and writes a single key combination in the Qt
  portable text form, for example `Shift+F11`.
- `DataLocation::resolve` is the only code that decides where Eidetic keeps its
  data. It returns `<executable directory>/data` when a regular file
  `eidetic.portable` sits beside the executable, and
  `%LOCALAPPDATA%\Eidetic` otherwise. It never falls back to the roaming
  folder or the working directory. Its result, a `DataRoot`, names the R03
  top-level paths, and only `DataLocation` can construct one.
- `Settings` is the only code that reads or writes `settings.ini`. One table in
  `src/core/Settings.cpp` declares the 10 settings keys and their defaults.
  Ingest is off on a fresh data folder, and also when the stored value is
  unreadable.
- `SidecarCodec` is the only code that reads or writes sidecar JSON. It parses
  and writes schema version 1. It keeps every field and shape type that it
  does not know, it never lowers the schema number of a sidecar written by a
  newer build, and it reports malformed input as a parse error.

The platform interfaces `HotkeyService`, `ScreenGrabber`, `WindowEnumerator`,
`ClipboardWatcher`, and `ShellServices` exist in `src/platform/` with Qt types
only. Fakes for tests exist in `src/platform/fake/`. Both build and pass their
tests on the macOS runner. `eidetic_platform` becomes a `STATIC` library,
because two of the interfaces declare Qt signals, and the code that the Qt
meta-object compiler generates must be compiled into one target.

Sidecar fixture files in `tests/fixtures/sidecars/` start the compatibility
baseline that the PRD requires. G1 to G8 are green at the end of the tranche.
Nothing writes history files yet; that begins in Tranche 3.

## Settled user decisions and environment baseline

### Decisions settled by the project owner in this tasking session (2026-12-13)

- **S01 Tranche selection.** Tranche 2 is tasked next, after Tranche 1 reached
  green G1 to G8 on `main` at `a03374c`. The owner's acceptance of the Tranche 1
  completion report (pull request 2) does not block tasking. Execution begins
  only after this file is `Approved`.
- **S02 Settings keys and vocabulary.** The owner approved the six settings keys
  that the PRD does not name: `settings/version`, `history/cap`,
  `startAtLogin/enabled`, `updateCheck/enabled`, `updateCheck/lastCheckedAt`,
  and `gallery/firstCloseNoticeShown`. Following the tranche plan's common
  vocabulary rule, Task 1 adds a section "Settings keys" to
  `STYLE-vocabulary.md` that lists all 10 keys and their meaning. The owner
  approved that edit. The section names keys and meanings only; it states no
  default value (see K03).
- **S03 Shape fields of schema version 1.** Each shape type stores the fields
  its rendering uses:
  - arrow: `color`, `strokeWidth`, `from`, `to`
  - rectangle outline: `color`, `strokeWidth`, `rect`
  - translucent highlight: `color` and `rect`; it is a filled rectangle, and
    the alpha channel of `color` sets its translucency
  - pixelate: `rect` and `blockSize`

  This matches the R04 example. The sentence "each shape carries its own color
  and stroke width" in `STYLE-vocabulary.md` applies to the types that use them;
  that entry is not edited.
- **S04 Platform target.** `eidetic_platform` becomes a `STATIC` library. Each
  interface has a header and a source file, and `AUTOMOC` compiles the
  meta-object code of the two interfaces that declare signals into that
  library. Its link set stays `Qt6::Core` and `Qt6::Gui`. The owner approved
  one wording change in `STYLE-cpp.md`, section "Platform confinement": "the
  header-only target `eidetic_platform`" becomes "the target
  `eidetic_platform`". Task 1 makes that change.
- **S05 Upstream source reading.** The precondition "`qtbase` cloned at the
  pinned tag under `d:\Research\codebases-and-documentation\qtbase`" is met for
  Tranche 2 by reading the files from GitHub at tag `v6.12.1` (tag object
  `7ab0efbe11ba1c3cb6fb28d22742042d71b7c728`). The implementing agent reads the
  same files at the same tag with `gh api` (read-only). The project owner
  creates the local clone later.

### Settled decisions inherited from the PRD and tranche plan

- D04: each capture is `<capture ID>.png` plus `<capture ID>.json`; the SQLite
  index is a disposable cache.
- D06: ingest is off by default.
- D07: the shape schema carries a `type` discriminator and a schema version,
  so that a text shape can be added later.
- D09: the portable build is marked by `eidetic.portable` beside the executable
  and keeps its data in a `data` folder beside the executable.
- D10: the default hotkey is `Shift+F11`.
- D12: the preview is on by default.
- D22: the history cap defaults to 1,000 captures.
- D23: the installed build keeps data in `%LOCALAPPDATA%\Eidetic`.
- D31: the sidecar schema, the data-folder layout, and the settings keys carry
  version fields from the first tranche.
- D34: the pixelate block size defaults to 16 and has a floor of 10. The floor
  is enforced by `Flattener` (TD05, Tranche 4), not by `SidecarCodec`.
- R02 (capture ID form), R03 (data-folder layout), R04 (sidecar schema version
  1), R17 (first gallery close notice).
- TD07: `SidecarCodec` never lowers the `schema` value of a sidecar written by a
  newer build.
- The PRD non-negotiable protections: no account, telemetry, cloud storage, or
  network request other than the update check; the original PNG is never
  modified; the index is never the only record of any capture field; MIT
  licensing with no GPL code and Qt linked dynamically; no focus theft after
  capture.

### Tasking-level decisions recorded here

Each decision below resolves a point that the tranche leaves to tasking. The
project owner ratifies all of them by setting this file's `workflow-status` to
`Approved`, unless the owner amends one first. "Recorded interface change"
marks a difference from an interface written in the PRD; the PRD's
authorization boundary permits it when the tasking document records the
change and the reason.

#### K01 `DataLocation`

- Files `src/core/DataLocation.h` and `src/core/DataLocation.cpp`. The class
  `DataLocation` has a deleted default constructor and one member function:
  `[[nodiscard]] static std::optional<DataRoot> resolve(const QString &executableDir)`.
- Recorded interface change: the PRD writes `DataRoot DataLocation::resolve(...)`.
  The return type becomes `std::optional<DataRoot>`, because resolution can
  fail (a relative or empty argument, or an empty standard location), and
  `STYLE-cpp.md` "Error handling" requires `std::optional<T>` for an expected
  failure whose reason the caller does not need. `std::nullopt` leaves no
  fallback root that a caller could use by mistake.
- `resolve` performs these steps, in order (steps 1 and 2 are amended by A05):
  1. If `executableDir` is empty, or `QDir::isRelativePath(executableDir)` is
     true, it logs a critical message through `lcDataLocation` and returns
     `std::nullopt`. It never resolves a relative path against the working
     directory.
  2. It sets `dir` to `QDir::cleanPath(QDir::fromNativeSeparators(executableDir))`.
  3. If `QFileInfo(dir + u"/eidetic.portable"_s).isFile()` is true, it returns
     a portable `DataRoot` at `dir + u"/data"_s`. A directory named
     `eidetic.portable` is not a marker.
  4. Otherwise it reads
     `QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)`. If
     the result is empty, it logs a critical message and returns
     `std::nullopt`. Otherwise it returns an installed `DataRoot` at
     `QDir::cleanPath(location + u"/Eidetic"_s)`.
- `resolve` creates, opens, and writes no file or directory. It reads no
  environment variable, no other `QStandardPaths` location, and not
  `QCoreApplication::applicationDirPath()`. The caller passes the executable
  directory. In Tranche 7 and later, that caller is the composition root.

#### K02 `DataRoot`

- Files `src/core/DataRoot.h` and `src/core/DataRoot.cpp`. The header also
  declares `enum class DataLocationKind { Installed, Portable }`.
- `DataRoot` has no public constructor. Its only constructor is private,
  `DataRoot(QString path, DataLocationKind kind)`, and `DataLocation` is its
  only friend. It is copyable and has a defaulted `operator==`. A test cannot
  construct a `DataRoot` for a temporary folder directly. Instead, it writes
  `eidetic.portable` into a temporary directory and calls
  `DataLocation::resolve` on that directory (K11).
- Accessors, each returning an absolute, cleaned path with `/` separators and
  no trailing separator: `path()` (the data root), `kind()`, `isPortable()`,
  `settingsFilePath()` (`<root>/settings.ini`), `capturesPath()`
  (`<root>/captures`), `indexFilePath()` (`<root>/index/index.sqlite`),
  `thumbnailsPath()` (`<root>/cache/thumbnails`), `tempPath()`
  (`<root>/temp`), `logsPath()` (`<root>/logs`), and `layoutVersionFilePath()`
  (`<root>/layout-version`).
- These accessors are the single authoritative implementation of the R03
  top-level paths. `Settings` (this tranche), `CaptureStore` and
  `HistoryIndex` (Tranche 3), `ThumbnailCache` (Tranche 10), `ExportService`
  (Tranche 11), and the log sink (Tranche 7) call them, and they do not append
  an R03 folder or file name to `path()` themselves. Paths inside
  `captures/<YYYY-MM>/` belong to `CaptureStore` (Tranche 3).
- `DataRoot` does not create folders. Folder creation and the
  `layout-version` file belong to `CaptureStore` (TD04, Tranche 3).

#### K03 `Settings`

- Files `src/core/Settings.h` and `src/core/Settings.cpp`. `Settings` is not a
  `QObject`, has no signals, and holds one member, the settings file path,
  copied from `DataRoot::settingsFilePath()` by the constructor
  `explicit Settings(const DataRoot &root)`.
- Key table. An anonymous-namespace array in `src/core/Settings.cpp` is the only
  declaration of settings keys and default values in the repository. Each row
  holds the key and its default in stored text form:

  | Key | Stored text form | Default text | Decision |
  | --- | --- | --- | --- |
  | `settings/version` | decimal integer | `1` | D31 |
  | `hotkey/binding` | `HotkeyBinding::toString()` | `Shift+F11` | D10 |
  | `ingest/enabled` | `true` or `false` | `false` | D06, L17 |
  | `preview/enabled` | `true` or `false` | `true` | D12 |
  | `history/cap` | decimal integer, at least 1 | `1000` | D22 |
  | `startAtLogin/enabled` | `true` or `false` | `false` | story 68, R13 |
  | `updateCheck/enabled` | `true` or `false` | `true` | specification section 7, D14, OQ3 default |
  | `updateCheck/lastCheckedAt` | UTC timestamp (K05a), or empty for "never" | empty | D14 |
  | `firstRun/completed` | `true` or `false` | `false` | L36 |
  | `gallery/firstCloseNoticeShown` | `true` or `false` | `false` | R17 |

- Public interface. `static QStringList declaredKeys()` returns the 10 keys in
  table order. `static constexpr int currentVersion = 1`. Typed getters and
  setters, and no other accessor:
  - `HotkeyBinding hotkeyBinding() const`, `[[nodiscard]] bool setHotkeyBinding(const HotkeyBinding &binding)`
  - `bool isIngestEnabled() const`, `[[nodiscard]] bool setIngestEnabled(bool enabled)`
  - `bool isPreviewEnabled() const`, `[[nodiscard]] bool setPreviewEnabled(bool enabled)`
  - `int historyCap() const`, `[[nodiscard]] bool setHistoryCap(int cap)`
  - `bool isStartAtLoginEnabled() const`, `[[nodiscard]] bool setStartAtLoginEnabled(bool enabled)`
  - `bool isUpdateCheckEnabled() const`, `[[nodiscard]] bool setUpdateCheckEnabled(bool enabled)`
  - `std::optional<QDateTime> lastUpdateCheckAt() const`, `[[nodiscard]] bool setLastUpdateCheckAt(const QDateTime &time)`
  - `bool isFirstRunCompleted() const`, `[[nodiscard]] bool setFirstRunCompleted(bool completed)`
  - `bool hasShownGalleryFirstCloseNotice() const`, `[[nodiscard]] bool setGalleryFirstCloseNoticeShown(bool shown)`
- Reading (first sentence amended by A01). Each getter constructs a local
  `QSettings settings(m_settingsFilePath, QSettings::IniFormat)` and reads the
  key's value as a `QString` through one private helper. The helper is the
  only call of `QSettings::value` in the file. An absent key yields the table
  default text. The getter then parses the text with the key's parser:
  - booleans: exactly `true` or `false`, compared case-insensitively. Any
    other text is unreadable. The getter never calls `QVariant::toBool`,
    because Qt converts every string other than an empty string, `0`, and
    `false` to `true` (`qmetatype.cpp`, `convertToBool`, at `v6.12.1`). Under
    that conversion, `ingest/enabled=garbage` would turn ingest on.
  - `history/cap`: `QString::toInt` in base 10, accepted only when the
    conversion succeeds and the value is at least 1
  - `hotkey/binding`: `HotkeyBinding::parse`
  - `updateCheck/lastCheckedAt`: empty text means "never" (`std::nullopt`);
    any other text goes to `parseUtcTimestamp` (K05a)
  - `settings/version`: `QString::toInt` in base 10, accepted when at least 1
- Unreadable-value policy. This is the documented policy of `Settings` and
  not an anti-fix. When stored text is unreadable, the getter logs a warning
  through `lcSettings` that names the key and the stored text, and returns
  the parsed table default. It does not rewrite the file. Parsing the default
  text must succeed; a failure is a programmer error and is checked with
  `Q_ASSERT`.
- Writing (amended by A01). Each setter constructs a local `QSettings` on the same file and
  calls `setValue` with the stored text form of the new value. It also calls
  `setValue("settings/version", <version text>)`. The version text is the
  stored `settings/version` when that value is readable and greater than
  `currentVersion`; otherwise it is `1`. The version is therefore never
  lowered. The setter then calls `sync()` and returns
  `status() != QSettings::AccessError`. `setHistoryCap` with a value below 1,
  and `setLastUpdateCheckAt` with an invalid `QDateTime`, log a warning and
  return `false` without writing. `setLastUpdateCheckAt` stores
  `formatUtcTimestamp(time)`.
- Why a local `QSettings` per operation (amended by A01): Qt's `QSettings` status is sticky.
  `QSettingsPrivate::setStatus` keeps the first error, and no code path resets
  it. A long-lived object would report a write failure forever after one
  transient error, and an `INI` file that failed to parse would make every
  later write look failed. A local object per call gives each call its own
  status.
- `Settings` keeps keys that it does not declare: `QSettings` merges the file's
  existing keys when it writes. It also keeps a newer `settings/version`.
- Logging category `lcSettings`, named `eidetic.core.settings`, is defined in
  `src/core/Settings.cpp`.
- No other file in `src/` names a settings key string, constructs `QSettings`,
  or holds a settings default. G8 (`ownership-check`, rule `settings`) already
  rejects `QSettings` outside the two `Settings` files.

#### K04 `HotkeyBinding`

- Files `src/core/HotkeyBinding.h` and `src/core/HotkeyBinding.cpp`. The class
  holds one `QKeyCombination`. It has no public constructor; it is created
  only through:
  - `[[nodiscard]] static std::optional<HotkeyBinding> parse(const QString &text)`
  - `[[nodiscard]] static std::optional<HotkeyBinding> fromCombination(QKeyCombination combination)`,
    for `HotkeyDialog` in Tranche 8, which records a key event
- Accessors: `QKeyCombination combination() const`,
  `Qt::KeyboardModifiers modifiers() const`, `Qt::Key key() const`, and
  `QString toString() const`. The type has a defaulted `operator==`.
- `parse` calls `QKeySequence::fromString(text, QKeySequence::PortableText)`.
  It accepts the result only when `count() == 1`, and then returns
  `fromCombination(sequence[0])`.
- `fromCombination` accepts a combination only when all three hold (A03 adds
  a fourth rule):
  - its modifiers are a subset of `Qt::ShiftModifier`, `Qt::ControlModifier`,
    `Qt::AltModifier`, and `Qt::MetaModifier`, so `Qt::KeypadModifier` and
    `Qt::GroupSwitchModifier` are rejected
  - its key is not `Qt::Key_unknown`
  - its key is not one of the modifier keys `Qt::Key_Shift`,
    `Qt::Key_Control`, `Qt::Key_Meta`, `Qt::Key_Alt`, `Qt::Key_AltGr`,
    `Qt::Key_Super_L`, `Qt::Key_Super_R`, `Qt::Key_Hyper_L`, or
    `Qt::Key_Hyper_R`
- A binding without a modifier, such as `Print`, is valid. `HotkeyService`
  (Tranche 8) reports a key that Windows cannot register as `Invalid`.
- `toString` returns `QKeySequence(m_combination).toString(QKeySequence::PortableText)`.
  The modifier order is therefore `Meta`, `Ctrl`, `Alt`, `Shift` on every
  platform (`qkeysequence.cpp`, `encodeString`). The text is the canonical
  stored form; `parse` accepts lowercase and spaces, but `toString` always
  writes the canonical form.
- `HotkeyBinding` holds no default binding. The default `Shift+F11` exists only
  in the `Settings` table.

#### K05 `CaptureId`

- Files `src/core/CaptureId.h` and `src/core/CaptureId.cpp`.
- Form: `yyyyMMdd'T'HHmmss'Z'` of the UTC creation time, then `-`, then six
  lowercase hexadecimal digits. The result is 23 characters, for example
  `20261212T000324Z-7f3a9c`. Every character is in `[0-9A-Za-z-]`, so the ID is
  a file name on Windows and macOS. In a `QDateTime::toString` format string,
  the letters `T` and `Z` must be quoted.
- Interface:
  - The default constructor creates a null ID; `isNull()` tests it. `parse`
    and `generate` never return a null ID.
  - `[[nodiscard]] static CaptureId generate(const QDateTime &createdAt, QRandomGenerator &random)`:
    converts `createdAt` to UTC and formats it. The suffix is
    `random.bounded(quint32(1) << 24)`, formatted with six digits. An invalid
    `createdAt` is a programmer error, checked with `Q_ASSERT`.
  - `[[nodiscard]] static std::optional<CaptureId> parse(QStringView text)`:
    accepts only the exact form, with a valid calendar date and a valid time
    (a month of 13, February 30, an hour of 24, and a second of 60 are
    rejected). It rejects uppercase hexadecimal digits, so that each ID has
    one spelling on a case-insensitive file system.
  - `QString toString() const`.
  - `QDateTime creationTime() const`: the UTC time encoded in the ID, to the
    second. R06 recovery in Tranche 3 uses it.
  - A defaulted three-way comparison and equality on the text. Lexicographic
    order equals chronological order at one-second resolution. IDs created in
    the same second are ordered by their suffix.
  - `size_t qHash(const CaptureId &id, size_t seed = 0) noexcept`.
- Recorded interface change: the tranche says "generation with an injected
  clock". `generate` receives the creation instant itself, not a clock object.
  `CaptureStore` (Tranche 3) reads its clock once and passes the same instant
  to `generate` and to the sidecar's `createdAt`. A second clock read inside
  `generate` could cross a second boundary and make the ID disagree with
  `createdAt`. The random generator is injected as a `QRandomGenerator &`, so
  that tests can pass a seeded generator.
- Uniqueness: the form allows 2^24 suffixes per second. `CaptureId` does not
  read the file system. `CaptureStore` (Tranche 3) generates a new ID when a
  file with the generated name already exists.

#### K05a UTC timestamps

- Files `src/core/UtcTimestamp.h` and `src/core/UtcTimestamp.cpp`, with two
  free functions:
  - `QString formatUtcTimestamp(const QDateTime &time)` returns
    `time.toUTC().toString(Qt::ISODateWithMs)`, for example
    `2026-12-12T00:03:24.512Z`.
  - `std::optional<QDateTime> parseUtcTimestamp(QStringView text)` accepts only
    text that matches `^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}\.\d{3}Z$` and that
    `QDateTime::fromString(text, Qt::ISODateWithMs)` turns into a valid UTC
    date-time (A04 adds the condition `formatUtcTimestamp(time) == text`).
- These two functions are the single authoritative implementation of the
  timestamp text that `SidecarCodec` (`createdAt`, `lastCapturedAt`) and
  `Settings` (`updateCheck/lastCheckedAt`) store. The strict pattern exists
  because `QDateTime::fromString` with `Qt::ISODate` also accepts a space
  separator, a lowercase `z`, a numeric offset, and no zone at all (local
  time) (`qdatetime.cpp`, `fromString`). Eidetic writes one form only.

#### K06 Origins, capture modes, shapes, and annotations

- `src/core/Origin.h`: `enum class Origin { Eidetic, Clipboard }`.
  `src/core/CaptureMode.h`: `enum class CaptureMode { Region, Window, Fullscreen }`.
  Both headers contain only the enumeration. The sidecar text of each value
  (`eidetic`, `clipboard`, `region`, `window`, `fullscreen`) is mapped only
  inside `SidecarCodec.cpp`.
- `src/core/Shape.h` contains only aggregate types, each with a defaulted
  `operator==`:
  - `ArrowShape { QString id; QColor color; qreal strokeWidth = 0; QPointF from; QPointF to; QJsonObject unknownFields; }`
  - `RectangleShape { QString id; QColor color; qreal strokeWidth = 0; QRectF rect; QJsonObject unknownFields; }`
  - `HighlightShape { QString id; QColor color; QRectF rect; QJsonObject unknownFields; }`
  - `PixelateShape { QString id; QRectF rect; int blockSize = 0; QJsonObject unknownFields; }`
  - `UnsupportedShape { QJsonObject json; }`: a shape whose `type` this build
    does not know, kept whole
  - `using Shape = std::variant<ArrowShape, RectangleShape, HighlightShape, PixelateShape, UnsupportedShape>;`
- `unknownFields` on a known shape holds the members of the sidecar's shape
  object that the type does not define, so that a field added to a known shape
  type by a newer build survives a rewrite by this build. This follows from
  R04's stated purpose ("so that a sidecar written by a newer version is not
  damaged by an older one").
- Geometry is in the original's physical pixel coordinates (R04). The member
  initializers above only give the members a defined value. No shape type
  holds a domain default such as a default color or the default block size 16
  (D34); those defaults belong to edit mode (Tranche 14). No shape type
  enforces the block-size floor; `Flattener` enforces it (TD05, Tranche 4).
- `src/core/Annotation.h` and `src/core/Annotation.cpp`:
  `struct Annotation { QList<Shape> shapes; [[nodiscard]] bool hasUnsupportedShapes() const; }`
  with a defaulted `operator==`. Shape order is drawing order. An
  `UnsupportedShape` keeps its position in the list.
- Sidecar shape objects (S03). The `type` values are `arrow`, `rectangle`,
  `highlight`, and `pixelate`. The member names are `id`, `color`,
  `strokeWidth`, `from`, `to`, `rect`, and `blockSize`. `from` and `to` are
  `[x, y]`; `rect` is `[x, y, width, height]`; `color` is `#RRGGBBAA`.

#### K07 `CaptureRecord`

- `src/core/CaptureRecord.h` contains one aggregate with a defaulted
  `operator==`:
  `CaptureId id; QDateTime createdAt; QDateTime lastCapturedAt; int width = 0; int height = 0; QByteArray contentHash; Origin origin = Origin::Eidetic; std::optional<CaptureMode> captureMode; bool recovered = false; QStringList tags; bool pinned = false; QString note; Annotation annotation;`
- `contentHash` holds the 32 raw bytes of the SHA-256 digest. `SidecarCodec`
  writes it as `sha256:` followed by 64 lowercase hexadecimal digits.
  `CaptureStore` (Tranche 3) computes it (R01); this tranche defines only its
  storage.
- Recorded resolution of a wording conflict in the tranche: the tranche bullet
  describes `CaptureRecord` as holding "preserved unknown top-level fields",
  and the same tranche and the PRD define
  `serialize(const CaptureRecord&, const PreservedFields&)`. This file follows
  the two-argument interface. Unknown top-level fields and the schema value
  live in `PreservedFields` (K08), not in `CaptureRecord`. Reason:
  `CaptureRecord` flows to `HistoryIndex`, `HistoryModel`, and the viewer,
  none of which may hold opaque sidecar JSON. Unknown shapes stay inside
  `Annotation`, because `Flattener` (TD06) and the viewer must know where they
  are in drawing order.

#### K08 `SidecarCodec`

- Files `src/core/SidecarCodec.h` and `src/core/SidecarCodec.cpp`. The header
  declares:
  - `enum class SidecarParseError { None, NotJson, NotObject, MissingField, InvalidField, UnsupportedSchema }`
  - `class SidecarCodec`, with a deleted default constructor,
    `static constexpr int currentSchema = 1`,
    `[[nodiscard]] static ParseResult parse(const QByteArray &json)`, and
    `[[nodiscard]] static QByteArray serialize(const CaptureRecord &record, const PreservedFields &preserved)`
    (amended by A02: returns `SerializeResult`).
    The header declares `SidecarCodec` first and forward-declares the
    structures below, so that `PreservedFields::schema` can default to
    `SidecarCodec::currentSchema`.
  - `struct PreservedFields { int schema = SidecarCodec::currentSchema; QJsonObject unknownFields; }`
    with a defaulted `operator==`. A default-constructed `PreservedFields` is
    the correct argument for a newly created capture (Tranche 3).
  - `struct ParsedSidecar { CaptureRecord record; PreservedFields preserved; }`
  - `struct ParseResult { SidecarParseError error = SidecarParseError::None; QString errorField; QString errorDetail; std::optional<ParsedSidecar> sidecar; [[nodiscard]] bool isOk() const; }`.
    `sidecar` has a value if and only if `error` is `None`.
- `parse` steps:
  1. It calls `QJsonDocument::fromJson`. A parse error, including empty input,
     returns `NotJson`; `errorDetail` holds `QJsonParseError::errorString()`
     and the offset.
  2. A document that is not an object returns `NotObject`.
  3. `schema` must be present (otherwise `MissingField`, field `schema`), and
     must be a JSON number with an integral value of at least 1 that fits in
     an `int` (otherwise `UnsupportedSchema`, field `schema`).
  4. It runs the forward-migration dispatch, a private function in
     `SidecarCodec.cpp` that switches on the schema value. It holds exactly
     one case: schema 1, which leaves the object unchanged. A schema greater
     than `currentSchema` takes no migration step; its known fields are read by
     the schema 1 rules, and the value is kept in `PreservedFields::schema`
     (TD07). No case exists for 0 or for any version that no build has
     written.
  5. It reads the known keys in this order: `id`, `createdAt`,
     `lastCapturedAt`, `width`, `height`, `contentHash`, `origin`,
     `captureMode`, `recovered`, `tags`, `pinned`, `note`, `shapes`. A
     missing key returns `MissingField`, and an invalid value returns
     `InvalidField`. `errorField` names the key or the path, for example
     `shapes[2].color`.
  6. Every top-level key other than the 14 known keys (the 13 above plus
     `schema`) is copied into `PreservedFields::unknownFields` with its parsed
     `QJsonValue`.
- Validation of known keys:

  | Key | Valid value |
  | --- | --- |
  | `id` | string accepted by `CaptureId::parse` |
  | `createdAt`, `lastCapturedAt` | string accepted by `parseUtcTimestamp` |
  | `width`, `height` | JSON number with an integral value from 1 to `INT_MAX` |
  | `contentHash` | string `sha256:` followed by 64 hexadecimal digits, either case |
  | `origin` | `eidetic` or `clipboard` |
  | `captureMode` | `null`, `region`, `window`, or `fullscreen`; must be `null` when `origin` is `clipboard` |
  | `recovered`, `pinned` | JSON `true` or `false` |
  | `tags` | array whose every element is a string (`tags[i]` names a bad element); kept as written, in order |
  | `note` | string |
  | `shapes` | array; each element as below |

- Validation of each element of `shapes`:
  - The element must be an object (otherwise `InvalidField`, `shapes[i]`).
  - It must have a member `type` (otherwise `MissingField`, `shapes[i].type`)
    that is a string (otherwise `InvalidField`).
  - If `type` is not exactly `arrow`, `rectangle`, `highlight`, or
    `pixelate`, the whole object becomes an `UnsupportedShape`, with no other
    check.
  - For a known type, the members in S03 are required. `id` is a non-empty
    string and is unique among the known shapes of the sidecar (a duplicate
    returns `InvalidField`, `shapes[i].id`). `color` matches
    `^#[0-9A-Fa-f]{8}$` and is read as red, green, blue, alpha, in that
    order. `strokeWidth` is a finite number greater than 0. `from` and `to`
    are arrays of exactly two finite numbers. `rect` is an array of exactly
    four finite numbers whose width and height are greater than 0.
    `blockSize` is a JSON number with an integral value from 1 to `INT_MAX`,
    so a stored value of 8, below the floor of 10, is accepted and kept
    (TD05). Every other member goes into the shape's `unknownFields`.
- Color channel order. `SidecarCodec` reads and writes the eight digits itself.
  It never uses `QColor::fromString` or `QColor::name(QColor::HexArgb)` for
  this text, because Qt reads and writes eight-digit color text as
  `#AARRGGBB` (`qcolor.cpp`, `HexArgb`). Under Qt's reading, `#E53935FF` would
  become alpha `0xE5` and blue `0xFF`.
- `serialize` steps:
  1. It starts from a copy of `preserved.unknownFields` and inserts every known
     key. A known key replaces an unknown entry of the same name.
  2. It writes `schema` as `std::max(preserved.schema, currentSchema)`.
  3. It writes each shape in list order. A known shape starts from its
     `unknownFields` and adds `type` and its S03 members; an `UnsupportedShape`
     is written as its stored `json` object, unchanged.
  4. It writes `width`, `height`, and `blockSize` as JSON integers;
     `strokeWidth` and coordinates as JSON numbers; `color` as `#RRGGBBAA` with
     uppercase digits; `contentHash` with lowercase digits; timestamps with
     `formatUtcTimestamp`; and `captureMode` as `null` when it is
     `std::nullopt`.
  5. It returns `QJsonDocument(object).toJson(QJsonDocument::Indented)`.
  
  A null `id`, an invalid timestamp, a `contentHash` that is not 32 bytes, or a
  width or height below 1 is a programmer error, checked with `Q_ASSERT`.
  (Deleted by A02: `serialize` refuses such a record in every build type.)
- `SidecarCodec` performs no file input or output and no logging. Its callers
  log parse errors and newer schema values (story 79, Tranche 3).
  `SidecarCodec` does not normalize tags (that is `CaptureStore::setTags`,
  Tranche 3), does not compute the content hash, does not enforce the
  block-size floor, and does not decide `recovered`.

#### K09 Platform interfaces and fakes

All declarations are in namespace `eidetic::platform` and use Qt and standard
library types only. Each class has a header and a source file. The source file
defines the destructor, and for a `QObject` class also the constructor. Every
interface header starts with a comment that states the interface's single
responsibility in the words of the PRD module map.

- `src/platform/HotkeyService.h` and `.cpp`:
  - `enum class HotkeyRegistrationStatus { Registered, Conflict, Invalid }`
  - `struct HotkeyRegistrationResult { HotkeyRegistrationStatus status = HotkeyRegistrationStatus::Invalid; QString reason; }`
  - `class HotkeyService : public QObject` with `Q_OBJECT`, constructor
    `explicit HotkeyService(QObject *parent = nullptr)`, and
    `[[nodiscard]] virtual HotkeyRegistrationResult registerBinding(const eidetic::core::HotkeyBinding &binding) = 0`,
    `virtual void unregister() = 0`, and signal `void triggered()`.
  - The header comment states the rule for every implementation: when
    `registerBinding` fails, the previously registered binding stays
    registered.
  - The header includes `core/HotkeyBinding.h`. A header in `src/platform/`
    may include only the value-type headers of `src/core/` (`HotkeyBinding.h`
    in this tranche), never a header of a `src/core/` module that has
    behavior or state, such as `Settings.h`.
- `src/platform/ScreenGrabber.h` and `.cpp`:
  - `struct ScreenInfo { QString screenName; QRect physicalGeometry; qreal scaleFactor = 1.0; }`
    with a defaulted `operator==`. `screenName` equals `QScreen::name()` of
    the same monitor; `physicalGeometry` is in physical virtual-desktop
    pixels.
  - `struct FrozenFrame { QList<ScreenInfo> screens; QList<QImage> images; }`.
    `images[i]` holds the pixels of `screens[i]`, and its size equals
    `screens[i].physicalGeometry.size()`. The window list that D20 snapshots
    with the frozen frame comes from `WindowEnumerator`; `CaptureController`
    (Tranche 7) holds both.
  - `class ScreenGrabber` with a public virtual destructor, a protected
    default constructor, deleted copy operations, and
    `[[nodiscard]] virtual std::optional<FrozenFrame> grabFrozenFrame() = 0`.
    Tranche 6 may refine `ScreenInfo` when it resolves U1, recording the
    change.
- `src/platform/WindowEnumerator.h` and `.cpp`:
  - `struct WindowDescription { quintptr windowId = 0; QRect frameBounds; bool isVisible = false; bool isMinimized = false; bool isCloaked = false; qint64 processId = 0; }`
    with a defaulted `operator==`. `windowId` is an opaque native window
    value used for identity only; `frameBounds` is in physical virtual-desktop
    pixels.
  - `class WindowEnumerator`, shaped like `ScreenGrabber`, with
    `[[nodiscard]] virtual QList<WindowDescription> snapshotWindows() = 0`.
    It returns top-level windows in z-order, topmost first, unfiltered. The
    platform-neutral filtering function belongs to Tranche 9.
- `src/platform/ClipboardWatcher.h` and `.cpp`:
  - `struct ClipboardChange { bool excludedFromMonitoring = false; bool excludedFromHistory = false; }`
    with a defaulted `operator==`. The first field reports the
    `ExcludeClipboardContentFromMonitorProcessing` format; the second reports
    `CanIncludeInClipboardHistory` with value zero (R08; Tranche 16 verifies
    the names).
  - `class ClipboardWatcher : public QObject` with `Q_OBJECT`,
    `virtual void setWatching(bool watching) = 0`,
    `[[nodiscard]] virtual bool isWatching() const = 0`, and signal
    `void changed(const eidetic::platform::ClipboardChange &change)`. The type
    in the signal signature is fully qualified, because queued connections
    match it by its normalized text.
  - The header comment states the rule for every implementation: `changed` is
    emitted only while watching is on, and watching starts off. How
    `ClipboardIngestor` reads the image of a change is decided in Tranche 16.
    That tranche may extend `ClipboardChange` and must record the change,
    because the G8 rule `clipboard-access` blocks `clipboard()` outside the
    `ClipboardPublisher` files.
- `src/platform/ShellServices.h` and `.cpp`: `class ShellServices`, shaped like
  `ScreenGrabber`, with these pure virtual functions, each `[[nodiscard]]`:
  - `bool moveToRecycleBin(const QStringList &paths)`
  - `bool revealInFileManager(const QString &path)`
  - `bool openWithDefaultApplication(const QString &path)`
  - `bool setStartAtLogin(bool enabled, const QString &executablePath, const QStringList &arguments)`
  - `bool isStartAtLoginEnabled() const`
  - `quintptr foregroundWindow() const`
  - `bool restoreForegroundWindow(quintptr windowId)`
  - `bool makeNonActivating(QWindow &window)`, with `QWindow` forward-declared
- Fakes in `src/platform/fake/`, class names `Fake<Interface>`, files
  `Fake<Interface>.h` and `.cpp`, all in namespace `eidetic::platform`:
  - `FakeHotkeyService` keeps the next result (`setNextResult`, default
    `Registered`), every attempted binding in order (`registrationAttempts()`),
    and the current binding (`registeredBinding()`, a
    `std::optional<HotkeyBinding>`). On a non-`Registered` result it keeps the
    previous binding. `unregister` clears the current binding, and
    `emitTriggered()` emits `triggered`.
  - `FakeScreenGrabber` returns the frame given to `setFrame` and counts calls
    (`grabCount()`).
  - `FakeWindowEnumerator` returns the list given to `setWindows` and counts
    calls (`snapshotCount()`).
  - `FakeClipboardWatcher` stores the watching state. Its `emitChange` emits
    `changed` only while watching is on.
  - `FakeShellServices` records every call in order (recycled path lists,
    revealed paths, opened paths, start-at-login arguments, restored window
    values, and non-activating windows as `QPointer<QWindow>`). It returns a
    settable foreground value. `setFailing(true)` makes every `bool` function
    return `false` while still recording the call.
- A fake contains no Win32 code and holds no domain default.

#### K10 Targets and CMake

- `src/core/CMakeLists.txt` adds to `eidetic_core` the new source and header
  files of K01 to K08, including the header-only files `Origin.h`,
  `CaptureMode.h`, `Shape.h`, and `CaptureRecord.h`. Its link line stays
  `PUBLIC Qt6::Core Qt6::Gui Qt6::Sql`. `eidetic_core` does not link
  `eidetic_platform` in this tranche, because no core module consumes a
  platform interface yet; Tranche 3 adds that link for `CaptureStore`.
- `src/platform/CMakeLists.txt` defines
  `add_library(eidetic_platform STATIC ...)` with the 10 interface files,
  `target_include_directories(eidetic_platform PUBLIC ${PROJECT_SOURCE_DIR}/src)`,
  `target_link_libraries(eidetic_platform PUBLIC Qt6::Core Qt6::Gui)`, and
  `eidetic_apply_project_options(eidetic_platform)`. Its comment says it is
  the static library of the platform interfaces and names S04. The platform
  library does not link `eidetic_core`: the interface sources reference no
  `HotkeyBinding` symbol, and the link policy allows only `Qt6::Core` and
  `Qt6::Gui` for `eidetic_platform`.
- New file `src/platform/fake/CMakeLists.txt` defines
  `add_library(eidetic_platform_fake STATIC ...)` with the 10 fake files,
  `target_link_libraries(eidetic_platform_fake PUBLIC eidetic_platform eidetic_core)`,
  and `eidetic_apply_project_options(eidetic_platform_fake)`.
- `src/CMakeLists.txt` adds `add_subdirectory(platform/fake)` after
  `add_subdirectory(platform)`, outside the `if(WIN32 AND NOT EIDETIC_CORE_ONLY)`
  block, so that `macos-core` builds it. `src/platform/win/CMakeLists.txt`
  stays unchanged.
- The root `CMakeLists.txt` changes only its comment on `EIDETIC_CORE_ONLY`,
  which then names `eidetic_platform_fake` and the platform tests.
- `tests/CMakeLists.txt` adds `add_subdirectory(platform)` for every
  configuration. `tests/core/CMakeLists.txt` registers `tst_CaptureId`,
  `tst_UtcTimestamp`, `tst_HotkeyBinding`, `tst_DataLocation`, `tst_Settings`,
  `tst_Annotation`, and `tst_SidecarCodec` through `eidetic_add_qt_test` with
  `LIBRARIES eidetic_core`. `tst_SidecarCodec` gets the compile definition
  `EIDETIC_TEST_SIDECAR_FIXTURES_DIR="${PROJECT_SOURCE_DIR}/tests/fixtures/sidecars"`,
  following the pattern of `EIDETIC_TEST_EXPECTED_VERSION` in the same file.
  The new `tests/platform/CMakeLists.txt` registers `tst_FakeHotkeyService`,
  `tst_FakeScreenGrabber`, `tst_FakeWindowEnumerator`,
  `tst_FakeClipboardWatcher`, and `tst_FakeShellServices` with
  `LIBRARIES eidetic_platform_fake`.
- New link-policy fixture `tests/checks/fixtures/cmake-link/rejects-platform-private-widgets/`
  (`CMakeLists.txt`, `stub.cpp`), copied in shape from `rejects-platform-widgets`.
  It defines `eidetic_platform` as a `STATIC` library with
  `target_link_libraries(eidetic_platform PUBLIC Qt6::Core Qt6::Gui PRIVATE Qt6::Widgets)`.
  `tests/checks/CMakeLists.txt` registers it as
  `core_link_policy_rejects_platform_private_widgets` with the message
  `eidetic_platform links a forbidden library: Qt6::Widgets`. A `STATIC`
  library can hold a private link that its interface does not show, so this
  fixture proves that `eidetic_assert_core_link_set` reads `LINK_LIBRARIES`
  as well as `INTERFACE_LINK_LIBRARIES`. `cmake/EideticLinkPolicy.cmake`
  stays unchanged.

#### K11 Test rules

- Each expected value in a test is a literal taken from the cited decision, not
  a value read from the code under test. For example, `tst_Settings` lists the
  10 keys and their defaults literally and does not call `declaredKeys()` to
  build its expectations.
- A test that needs a data root creates a `QTemporaryDir`, writes an empty file
  `eidetic.portable` into it, and calls `DataLocation::resolve` on it. No test
  writes under `%LOCALAPPDATA%\Eidetic` or the macOS equivalent.
- `tst_DataLocation` chooses its installed-path oracle with
  `QSysInfo::kernelType()`. On `winnt` the expected path is
  `QDir::fromNativeSeparators(qEnvironmentVariable("LOCALAPPDATA")) + "/Eidetic"`.
  On `darwin` it is `QDir::homePath() + "/Library/Application Support/Eidetic"`.
  On any other kernel, that one test function calls `QSKIP`. Tests do not use
  `Q_OS_WIN`, because `STYLE-cpp.md` allows `Q_OS_WIN` outside the Win32
  directories only to choose between platform interface calls.
- Tests of `eidetic_core` use `QTEST_GUILESS_MAIN`. `tst_FakeShellServices`
  uses `QTEST_MAIN`, because it constructs a `QWindow`; CTest runs it on the
  offscreen platform.
- Capture ID uniqueness is not tested statistically, because 1,000 IDs from one
  second collide with a probability near 3 percent. The format, the suffix
  range, and the seeded determinism are tested instead.
- A test that expects a warning uses `QTest::ignoreMessage(QtWarningMsg, ...)`
  with a `QRegularExpression` naming the key. Qt Test fails a test on an
  unexpected warning only when the warning is configured as fatal, so the
  `ignoreMessage` call is an assertion: Qt Test reports a failure when the
  expected message does not occur.

#### K12 Logging categories

`lcSettings` (`eidetic.core.settings`) in `src/core/Settings.cpp` and
`lcDataLocation` (`eidetic.core.datalocation`) in `src/core/DataLocation.cpp`.
No other code logs in this tranche.

#### K13 Qt JSON number and key handling (acknowledged boundary)

At `v6.12.1`, Qt JSON:

- keeps an integer literal exactly when it fits in `qint64`
- reads any other number as a `double`, and writes a `double` in shortest
  round-trip form
- normalizes number text (`1.0` is written back as `1`, and `1e2` as `100`)
- keeps the last value of a duplicate key
- writes object keys in sorted order (`qjsonparser.cpp`, `parseNumber` and
  `customAssigningUniqueLast`; `qjsonwriter.cpp`, `valueToJson`;
  `qjsonobject.cpp`, `indexOf`)

The preservation guarantee of `SidecarCodec` is therefore this: the compact
JSON text of each preserved value after a rewrite equals the compact JSON text
of the value that Qt parsed. Every value that an Eidetic build writes comes
from Qt JSON and round-trips byte for byte. An integer outside the `qint64`
range written by another tool loses precision when Qt parses it, before the
codec sees it. This is not a stop condition, because no Eidetic build writes
such a value; the project owner acknowledges the boundary by approving this
file.

`QJsonValue::operator==` compares an integer with a double as two doubles
(`qjsonvalue.cpp`, `comparesEqual`). It therefore reports
`9007199254740993` (integer) equal to `9007199254740992.0` (double).
Preservation tests compare compact JSON bytes, never `QJsonValue` equality.

### Amendments ratified during execution (2026-12-14)

A code review of the Task 1 to 11 working tree found defects that the
decisions in this file either caused or did not prevent. The project owner
authorized their repair, and ratified A01 to A05 after the repair by
approving the completion report
`03-02_tranche-02--completion-report-1.md`, whose section "Post-review
revision (2026-12-14)" records the findings R1 to R8, the probes P13 to P17
that fail the Task 1 to 11 code, and the open decisions O1 and O2. O1 and O2
are not amendments; they belong in the Tranche 3 tasking. Each amendment
supersedes the named text in this file; every other decision stands. The
passages it supersedes carry a pointer to it. In this file, a bare A01 to A05
names these Tranche 2 amendments; the Tranche 1 amendments are always written
"Tranche 1 amendment A01" and so on.

- **A01 amends K03 (`Settings` reading and writing).** It replaces the K03
  bullets "Reading" (first sentence), "Writing", and "Why a local `QSettings`
  per operation" with:
  - `Settings` constructs `QSettings` only on a private copy of the settings
    file, written into a new `QTemporaryDir` under `QDir::tempPath()`. It never
    constructs `QSettings` on `DataRoot::settingsFilePath()`. Reason: Qt keeps
    one `QConfFile` per absolute path for the life of the process
    (`qsettings.cpp`, `QConfFile::fromName`, lines 148 to 167, at `v6.12.1`).
    A failed sync returns before it clears `addedKeys` (lines 1343 to 1346 and
    1465 to 1467). When the file was not empty, `~QConfFileSettingsPrivate`
    moves the entry into the unused cache with those keys (lines 1142 to
    1151). Every new `QSettings` object syncs at construction (`initAccess`,
    line 919), and `get` reads `addedKeys` first (lines 1217 to 1220). Under
    the original K03, `setIngestEnabled(true)` could return `false` and
    `isIngestEnabled()` then return `true`.
  - A getter reads the settings file with `QFile`. An absent or empty file
    yields the table default without a copy. A file that cannot be read, or a
    copy that cannot be written, yields a warning through `lcSettings` and the
    table default. Otherwise the getter reads the key from a private copy
    through the one helper that calls `QSettings::value`.
  - A setter creates the folder of the settings file when it does not exist,
    as `QConfFile::isWritable` did (lines 134 to 139); see open decision O1 in
    the completion report. It takes `QLockFile` on `settings.ini.lock`, the
    lock file name that `QSettings` uses. It writes the current file text into
    a staged copy, sets the key and `settings/version` there through
    `QSettings`, and syncs. It confirms the result on a second copy: both
    values must read back as the written text. It then replaces the settings
    file with `QSaveFile` and returns the result of `QSaveFile::commit`. It
    returns `false`, after a warning through `lcSettings` that names the key,
    the file, and the failed step, when any step fails. No `QSettings` status
    decides the result, because `QSettingsPrivate::setStatus` keeps the first
    error, so a `FormatError` from a malformed file can hide a later
    `AccessError`.
  - The version rule, and the rule that keys `Settings` does not declare are
    kept, do not change.
  - Verification artifacts: `tst_Settings` functions
    `failedWriteLeavesNoPendingValue`,
    `writeToMalformedReadOnlyFileReturnsFalse`,
    `writeRepairsMalformedWritableFile`, and `storesHotkeyBindingWithComma`;
    `writeFailureReturnsFalse` and `writeSucceedsAfterEarlierFailure` also
    expect the warning. Task 11 inspection 4 is unchanged (one `.value(`
    call). Task 11 inspection 5 also lists `QFile` and `QSaveFile` lines in
    `src/core/Settings.cpp`: LK-13 concerns sidecar JSON, and A01 adds
    `src/core/Settings.cpp` to the expected result of that inspection.
- **A02 amends K08 (`SidecarCodec::serialize` and `ParseResult`).** The
  declaration of `serialize` becomes
  `[[nodiscard]] static SerializeResult serialize(const CaptureRecord &record, const PreservedFields &preserved)`,
  and the header adds
  `struct SerializeResult { SidecarParseError error = SidecarParseError::None; QString errorField; std::optional<QByteArray> json; [[nodiscard]] bool isOk() const; }`,
  where `json` has a value if and only if `error` is `None`. `serialize`
  builds the JSON as K08 serialize steps 1 to 5 state, then calls `parse` on
  it. When `parse` fails, `serialize` returns `parse`'s `error` and
  `errorField` and no JSON. Before it builds the JSON, `serialize` refuses a
  shape whose color is not valid with `InvalidField` and the path
  `shapes[i].color`. The K08 sentence "A null `id`, an invalid timestamp, a
  `contentHash` that is not 32 bytes, or a width or height below 1 is a
  programmer error, checked with `Q_ASSERT`" is deleted: `STYLE-cpp.md`
  "Error handling" limits `Q_ASSERT` to programmer errors, and Release builds
  remove it, so the codec must refuse such a record in every build type.
  `ParseResult::isOk` returns `sidecar.has_value()`. Consumer obligation for
  Tranche 3: `CaptureStore` treats a `SerializeResult` without JSON as a write
  failure, writes no file, and emits `writeFailed` with `errorField`.
  Verification artifacts: `tst_SidecarCodec::refusesRecordThatParseRejects`
  (14 cases, each with its expected `error` and `errorField`) and
  `writtenSidecarParsesForEveryAcceptedRecord` (a color in the HSV model and a
  `createdAt` with an offset are written and parse).
- **A03 amends K04 (`HotkeyBinding::fromCombination`).** It adds a fourth
  acceptance rule: `QKeySequence::fromString` with
  `QKeySequence::PortableText` reads the combination's portable text as
  exactly the same combination (the function `hasStableText` in
  `HotkeyBinding.cpp`). Without it, `fromCombination` accepted the lowercase
  key values 0x61 to 0x7A and values between the named keys, which Qt writes
  as `??`; `Settings` would have stored such a binding and read back the
  default `Shift+F11`. `parse` keeps calling `fromCombination`, so the rule
  covers both entry points. Verification artifacts:
  `tst_HotkeyBinding::everyAcceptedCombinationRoundTrips` (every key value
  from `Qt::Key_Space` to `Qt::Key_AsciiTilde` and from `Qt::Key_Escape` to
  `Qt::Key_Escape + 0x120`, each with the 16 subsets of Shift, Ctrl, Alt, and
  Meta) and `acceptsPunctuationKeys` (`Ctrl+,`, `Ctrl++`, `Shift+,`,
  `Ctrl+Space`, `Alt+-` are accepted).
- **A04 amends K05a (`parseUtcTimestamp`).** It adds the condition
  `formatUtcTimestamp(time) == text`, so that `2026-12-12T24:00:00.000Z` is
  not accepted as a second spelling of midnight of the next day. Verification
  artifact: `tst_UtcTimestamp::rejectsOtherIsoForms` row `hour 24`.
- **A05 amends K01 (`DataLocation::resolve` steps 1 and 2).** Steps 1 and 2
  become: `resolve` sets `dir` to
  `QDir::cleanPath(QDir::fromNativeSeparators(executableDir))`; if `dir` is
  empty, `QDir::isRelativePath(dir)` is true, or
  `QFileInfo(dir).absoluteFilePath()` differs from `dir` when case is ignored,
  `resolve` logs the existing critical message and returns `std::nullopt`.
  Reason: on Windows, `QFileSystemEntry::isRelative` is false for the
  drive-relative path `C:bin` and the rooted path `/bin` (`qfilesystementry.cpp`,
  lines 218 to 224, at `v6.12.1`), and `QFileSystemEngine::absoluteName`
  resolves both against a working directory, which LK-02 forbids, and writes
  the drive letter in uppercase (`qfilesystemengine_win.cpp`, lines 980 to
  1008). Verification artifact:
  `tst_DataLocation::rejectsDriveRelativeExecutableDir` (rows `C:bin` and
  `C:bin/` on every kernel; the rooted path, with `/` and with `\`
  separators, on `winnt`). The test uses no `QSKIP`.

### Environment baseline

- Qt 6.12.1 on every job: `win64_msvc2022_64` on `windows-2022`, `clang_64` on
  `macos-15`, installed with the aqtinstall pin in `tools/requirements.txt`
  (Tranche 1 amendment A01). Locally, Qt is at `C:\Qt\6.12.1\msvc2022_64` and is
  found only through `CMAKE_PREFIX_PATH`.
- Local compiler: Visual Studio 2026 (Tranche 1 amendment A02); CI: Visual
  Studio 2022.
- No new third-party dependency, package manifest, submodule, or vendored
  code. JSON uses Qt's JSON classes; settings use `QSettings` in INI format.
- `.gitattributes` rule `* text=auto eol=lf` gives the JSON fixtures LF line
  endings in every clone.
- No test or development step writes under `%LOCALAPPDATA%\Eidetic`.

## Governance

Read each document below line by line, at the repository root, before starting
any task, and comply with it in every file and report this tranche produces.
The root copies are the authority.

1. `STYLE-architecture.md`: one invariant has one named responsible entity;
   anti-fixes are prohibited, and a masking policy is acceptable only when it
   is the documented and verified policy of the named entity (the K03
   unreadable-value policy is such a policy); every tranche begins and ends
   green.
2. `STYLE-verification.md`: verification must fail the forbidden shape; "the
   suite passes" is not proof; responsible-entity and multi-surface
   verification.
3. `STYLE-workflow-docs.md`: required sections, handoff packet, primary-goal
   lock, revalidation.
4. `STYLE-workflow-vocabulary.md`: tranche, task, lock item, red-state repro,
   handoff packet, stop condition, verification artifact.
5. `STYLE-upstream-contracts.md`: read upstream primary sources; distinguish
   verified fact from inference; record divergences.
6. `STYLE-agent-handoffs.md`: sender and receiver obligations.
7. `STYLE-agent-language.md`: mandatory, because this file and every task
   assign responsibilities. Every sentence in a code comment, report, or
   document that says a class, function, file, or target "owns", "decides", or
   "is the only" anything must name the exact entity, the exact rule, the
   consumers, the duplicate paths that must not exist, and the verification
   artifact. Do not use unexpanded "owner", "wrapper", "layer", "boundary",
   "contract", "invariant", "source", "safe", "clean", "real", "correct",
   "appropriate", or "as needed".
8. `STYLE-writing.md`: prose rules, including the numeral rule (spell out zero
   to nine; digits for 10 and above).
9. `STYLE-docs.md`: sentence-case headings, no `---` separators, parallel
   lists. This file uses headings only between tasks.
10. `STYLE-git.md`: commit messages and the OneFlow model; the feature branch is
    the project owner's.
11. `STYLE-vocabulary.md`: ratified domain vocabulary, edited in this tranche
    only by the S02 section.
12. `STYLE-cpp.md`: the C++ style authority, edited in this tranche only by the
    S04 wording. The rules that apply to this tranche's scope:
    - naming forms, including `m_` members and `is` or `has` boolean getters
    - one header and one source per primary class, with `#pragma once`
    - `// SPDX-License-Identifier: MIT` as each C++ file's first line
    - include groups in the order own header, project headers, Qt headers in
      class form, standard library headers
    - no exceptions, and `std::optional` or a named result type with
      `[[nodiscard]]` for expected failures
    - `Q_ASSERT` only for programmer errors, never for file contents
    - `Q_OBJECT` in every `QObject` subclass, and function-pointer `connect`
    - `u"..."_s` string literals
    - `std::unique_ptr` or Qt parent ownership, and no `delete` expression
    - tests named `tst_<EntityName>.cpp` with class `Test<EntityName>`,
      registered through `eidetic_add_qt_test`
    - `QTEST_GUILESS_MAIN` for core tests
    - suppressions only with a named check and a reason

`STYLE-julia.md`, `STYLE-julia--instructional-interactive-repl.md`, and
`STYLE-makie.md` do not apply, because Eidetic contains no Julia or Makie code.

### Controlled vocabulary for this tranche

- Sidecar keys are exactly the R04 keys: `schema`, `id`, `createdAt`,
  `lastCapturedAt`, `width`, `height`, `contentHash`, `origin`,
  `captureMode`, `recovered`, `tags`, `pinned`, `note`, `shapes`. Shape
  members are those of S03, and shape `type` values are `arrow`, `rectangle`,
  `highlight`, and `pixelate`. Origin values are `eidetic` and `clipboard`.
  Capture mode values are `region`, `window`, and `fullscreen`.
- Settings keys are exactly the 10 keys of K03, approved in S02 and listed in
  `STYLE-vocabulary.md` by Task 1.
- Type names in this tranche use canonical terms: `CaptureId`, `CaptureRecord`,
  `CaptureMode`, `Origin`, `Annotation`, shape type names, `UnsupportedShape`,
  `HotkeyBinding`, `DataLocation`, `DataRoot`, `Settings`, `SidecarCodec`,
  `FrozenFrame`, `ScreenInfo`, `WindowDescription`, and `ClipboardChange`.
  `CaptureRecord` is the PRD's type name. In prose, a capture is never called a
  record, item, or entry.
- Prose uses the spaced term (last-captured time, content hash, capture ID);
  code font marks exact identifiers only.
- Any other new domain term, settings key, sidecar key, or shape type value is
  a stop condition.

## Upstream primary-source conclusions

The tasking agent read these files at tag `v6.12.1` of `qt/qtbase` on
2026-12-13. The implementing agent rereads them at the same tag (S05) before
the task that depends on them, and the completion report confirms or corrects
each conclusion.

- `src/corelib/io/qstandardpaths_win.cpp` (Task 4):
  - `writableLocation(GenericDataLocation)` returns the known folder
    `FOLDERID_LocalAppData` for medium- and high-integrity processes, which is
    `%LOCALAPPDATA%`, with `/` separators.
  - Generic locations append no organization or application name, so
    `DataLocation` appends `Eidetic` itself.
  - A low-integrity process gets `FOLDERID_LocalAppDataLow`. Eidetic runs at
    medium integrity, so this is recorded and not engineered.
  - Test mode (`QStandardPaths::setTestModeEnabled`) appends `/qttest`.
    `tst_DataLocation` does not enable test mode, because its installed-path
    test reads and never writes.
- `src/corelib/io/qsettings.cpp` and `qsettings_p.h` (Task 5):
  - The file-path constructor with `IniFormat` uses no fallback files.
  - INI keys are case-insensitive in the default build
    (`IniCaseSensitivity`). The first `/` in a key becomes a section, and
    letters, digits, `_`, `-`, and `.` are written unescaped.
  - `bool` and `int` values are written with `QVariant::toString`; a
    `QDateTime` would be written as a binary `@DateTime(...)` value, which is
    why `updateCheck/lastCheckedAt` is stored as text.
  - `sync` writes through `QSaveFile` and holds a lock file
    `settings.ini.lock` while it writes. Reading a missing file creates
    nothing; writing creates missing parent folders.
  - The status is sticky.
  - Keys that the program does not set are kept when the file is rewritten.
- `src/corelib/kernel/qmetatype.cpp`, `convertToBool` (Task 5): a string
  converts to `false` only when it is empty, `0`, or `false`
  (case-insensitive).
- `src/corelib/serialization/qjsonparser.cpp`, `qjsonwriter.cpp`,
  `qjsonobject.cpp`, `qjsonvalue.cpp`, and `qjsondocument.cpp` (Tasks 7 and
  8): the facts in K13; the parser removes a UTF-8 byte order mark and limits
  nesting to 1,024 levels.
- `src/gui/kernel/qkeysequence.cpp` (Task 3): `PortableText` parsing
  lowercases the text, splits chords at commas, and returns `Qt::Key_unknown`
  for an unknown name. Writing orders modifiers `Meta`, `Ctrl`, `Alt`,
  `Shift`. On Apple platforms the decoder removes modifier names by substring
  search before the `+` loop. The K04 rules reject the inputs where that
  difference could change a result.
- `src/gui/painting/qcolor.cpp` (Task 7): eight-digit color text is `#AARRGGBB`.
- `src/corelib/time/qdatetime.cpp` (Task 2): `toString(Qt::ISODateWithMs)` of a
  UTC value ends in `Z`; `fromString(..., Qt::ISODateWithMs)` also accepts
  other forms (K05a).

## Primary-goal lock

Each lock item is separate, because each one could survive while the others
are fixed.

### LK-01 Portable and installed data roots resolve as decided (L31 establishes)

- **The work is not complete if** `DataLocation::resolve` returns anything
  other than `<executable dir>/data` when a regular file `eidetic.portable`
  exists in the executable directory, or anything other than
  `%LOCALAPPDATA%\Eidetic` (Windows) or
  `~/Library/Application Support/Eidetic` (macOS) when it does not.
- **Red-state repro:** put `eidetic.portable` beside a test executable directory
  and call `resolve`; a path under `%LOCALAPPDATA%` comes back. Or use
  `AppDataLocation`, and get a path under the roaming folder `%APPDATA%`.
- **Closed by:** Task 4.
- **Verification artifact:** `tst_DataLocation` functions
  `resolvesPortableDataFolderBesideMarker` and
  `resolvesInstalledDataFolderWithoutMarker` (K11 oracle).

### LK-02 Resolution has no fallback and touches no folder (L31 establishes)

- **The work is not complete if** `resolve` accepts a relative or empty
  executable directory, treats a directory named `eidetic.portable` as a
  marker, falls back to the roaming folder or the working directory, or
  creates any file or directory.
- **Red-state repro:** with the working directory set to a folder that holds
  `eidetic.portable`, call `resolve(u"."_s)`; a portable root at
  `<working directory>/data` comes back. Separately, an implementation that
  tests `QFileInfo::exists` accepts a marker directory.
- **Closed by:** Task 4.
- **Verification artifact:** `tst_DataLocation` functions
  `rejectsRelativeExecutableDir`, `rejectsEmptyExecutableDir`,
  `ignoresMarkerDirectory`, and `resolveCreatesNoFolder` (the portable `data`
  folder does not exist after `resolve`).

### LK-03 Only `DataLocation` makes a `DataRoot`, and R03 paths are named once (L31; tranche legacy-prevention list)

- **The work is not complete if** any code can construct a `DataRoot` other
  than `DataLocation`, or if an R03 top-level folder or file name is built
  outside `DataRoot`.
- **Red-state repro:** a public `DataRoot(QString)` constructor lets a test
  helper or a later module invent a data root; `Settings` builds its file path
  as `root.path() + "/settings.ini"`.
- **Closed by:** Tasks 4 and 5.
- **Verification artifact:** in `tst_DataLocation`,
  `static_assert(!std::is_default_constructible_v<DataRoot>)` and
  `static_assert(!std::is_constructible_v<DataRoot, QString, DataLocationKind>)`;
  `dataRootNamesLayoutPaths` asserts each R03 accessor against a literal
  suffix; Task 11 inspection
  `git grep -n -E "settings\.ini|index\.sqlite|layout-version|cache/thumbnails" -- src`
  lists only `src/core/DataRoot.cpp`.

### LK-04 Ingest is off on a fresh profile and on an unreadable value (L17 default part)

- **The work is not complete if** `Settings::isIngestEnabled()` returns `true`
  on a missing data root, on an empty data root, or when `ingest/enabled`
  holds any text other than `true` (case-insensitive).
- **Red-state repro:** write `[ingest]` and `enabled=garbage` to
  `settings.ini`; a getter built on `QVariant::toBool` returns `true`.
- **Closed by:** Task 5.
- **Verification artifact:** `tst_Settings` functions
  `ingestIsOffOnMissingDataRoot`, `ingestIsOffOnEmptyDataRoot`, and
  `unreadableIngestValueReadsAsOff` (data rows `garbage`, `yes`, `1`, `on`,
  empty text).

### LK-05 One table declares the settings keys and defaults (tranche owner statement for `Settings`; S02)

- **The work is not complete if** a settings key or default value is declared
  outside the table in `src/core/Settings.cpp`, if the declared keys differ
  from the 10 keys of K03, if `Settings` exposes an untyped accessor, or if
  `QSettings` appears outside the `Settings` files.
- **Red-state repro:** `isPreviewEnabled()` reads `value("preview/enabled", true)`
  with its own default; a later edit of the table does not change the getter's
  behavior. Or a key `ui/theme` is added without approval.
- **Closed by:** Task 5 (code), Task 1 (vocabulary section).
- **Verification artifact:** `tst_Settings::declaresExactlyTheApprovedKeys`
  (literal list of 10 keys in table order);
  `tst_Settings::everyKeyReadsItsDecidedDefault` (literal default per key);
  the Task 11 inspection that `src/core/Settings.cpp` contains exactly one call
  of `.value(`, inside the private read helper; G8 rule `settings`.

### LK-06 Settings applies its unreadable-value, version, and write-failure policies (K03)

- **The work is not complete if** an unreadable stored value is not reported
  through a warning, a getter rewrites the file, a write drops a key that
  `Settings` does not declare, a write lowers a newer `settings/version`, or a
  failed write reports success.
- **Red-state repro:** a long-lived `QSettings` member reports
  `AccessError` for every write after one failure; or `setIngestEnabled`
  returns `true` when `settings.ini` is a directory.
- **Closed by:** Task 5.
- **Verification artifact:** `tst_Settings` functions
  `unreadableValueWarnsAndUsesDefault` (one data row per value kind),
  `getterDoesNotWriteFile`, `writeKeepsUndeclaredKeys`,
  `writeKeepsNewerSettingsVersion`, `writeRecordsCurrentVersion`,
  `writeFailureReturnsFalse` (a directory named `settings.ini`), and
  `writeSucceedsAfterEarlierFailure`.

### LK-07 Every shape type round-trips through the codec intact (L11 codec part)

- **The work is not complete if** any of the four shape types fails a
  `SidecarCodec` round trip with its type, id, geometry, color, stroke width
  (arrow, rectangle), and block size (pixelate) exactly equal, or if a stored
  block size below 10 is changed.
- **Red-state repro:** coordinates written with `QString::number(x)` (six
  significant digits) turn `200.125` into `200.125` but `123.456789012345`
  into `123.457`. The fuzzy `QPointF::operator==` hides that loss.
- **Closed by:** Task 7.
- **Verification artifact:** `tst_SidecarCodec::roundTripsEachShapeType` (data
  rows for the four per-type fixtures). It compares each coordinate with
  `double` equality, not `QPointF` equality, and requires
  `serialize(parse(serialize(x))) == serialize(x)` byte for byte.
  `tst_SidecarCodec::keepsBlockSizeBelowFloor` (stored 8 stays 8).

### LK-08 Colors keep the `#RRGGBBAA` channel order (R04; K08)

- **The work is not complete if** a parsed color's red, green, blue, or alpha
  channel differs from the R04 order, or if serialization writes a different
  order or lowercase digits.
- **Red-state repro:** `QColor::fromString(u"#11223344")` yields alpha `0x11`
  and blue `0x44`.
- **Closed by:** Task 7.
- **Verification artifact:** `tst_SidecarCodec::readsColorAsRedGreenBlueAlpha`
  (`#11223344` gives red `0x11`, green `0x22`, blue `0x33`, alpha `0x44`; the
  written text is `#11223344`; lowercase input `#e53935ff` is written as
  `#E53935FF`).

### LK-09 Unknown top-level fields survive a rewrite byte for byte (L09 codec part)

- **The work is not complete if** any top-level key that `SidecarCodec` does
  not know is missing after `serialize`, or if its compact JSON text differs
  from the parsed value's compact JSON text.
- **Red-state repro:** serialize a sidecar parsed from the unknown-fields
  fixture; `futureNested` is missing (a typed-struct-only codec). Or
  `futureInteger` (9007199254740993) comes back as 9007199254740992 after a
  `toDouble()` copy, while a `QJsonValue ==` test still passes.
- **Closed by:** Tasks 7 and 8.
- **Verification artifact:** `tst_SidecarCodec::preservesUnknownTopLevelFields`,
  which compares `QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact)`
  before and after for every unknown key of `schema1-unknown-fields.json`.

### LK-10 Unsupported shapes and unknown shape members survive in place (L09 codec part)

- **The work is not complete if** a shape with an unknown `type` is dropped,
  moved in the shape list, or changed, or if an unknown member of a known shape
  is dropped.
- **Red-state repro:** parse skips the `callout` shape; after a rewrite, the
  shape list holds two shapes instead of three, and a newer build's redaction
  of a new type would be gone.
- **Closed by:** Tasks 7 and 8.
- **Verification artifact:** `tst_SidecarCodec::keepsUnsupportedShapeInPlace`
  (index 1 stays the `callout` object, with byte-equal compact JSON);
  `keepsUnknownMembersOfKnownShape` (`futureHeadStyle` on the arrow);
  `tst_Annotation::reportsUnsupportedShapes`.

### LK-11 A newer schema is read and never lowered (TD07; story 79)

- **The work is not complete if** a sidecar with `schema` 2 fails to parse, or
  if `serialize` writes a `schema` lower than the one parsed.
- **Red-state repro:** `serialize` always writes `currentSchema`; a sidecar from
  a newer build is downgraded to schema 1 while its newer fields stay, so the
  newer build later misreads it.
- **Closed by:** Tasks 7 and 8.
- **Verification artifact:** `tst_SidecarCodec::readsNewerSchemaAndKeepsIt`
  (`schema2-newer.json` parses as OK, `preserved.schema == 2`, and the
  rewritten text has `"schema": 2`); `writesCurrentSchemaForNewCapture`
  (default `PreservedFields` writes 1).

### LK-12 Malformed input is a parse error, and no speculative schema step exists (story 79; tranche forbidden regression)

- **The work is not complete if** any malformed input produces a
  `ParsedSidecar`, crashes, or asserts; if a schema value below 1 is accepted;
  or if the migration dispatch holds a case other than schema 1.
- **Red-state repro:** `"width": "1920"` parses as width 0; or `schema` 0 is
  "migrated" by a step that no build needs.
- **Closed by:** Task 7.
- **Verification artifact:** `tst_SidecarCodec` functions
  `rejectsNonJsonInput` (`malformed/empty.json`, `malformed/truncated.json`),
  `rejectsNonObjectInput` (`malformed/not-an-object.json`),
  `reportsEachMissingKey` (one data row per known key, removed from
  `schema1-arrow.json`, expecting `MissingField` and the key), and
  `reportsEachInvalidValue` (the data rows of Task 7, expecting
  `InvalidField` or `UnsupportedSchema` and the exact `errorField`). Every
  error row also asserts that `sidecar` has no value. Task 11 inspection:
  the dispatch function's `switch` has the single label `case 1:`.

### LK-13 `SidecarCodec` alone reads and writes sidecar JSON, and only the schema (tranche responsible-entity statement)

- **The work is not complete if** a file in `src/` other than
  `src/core/SidecarCodec.cpp` uses `QJsonDocument`, or if `SidecarCodec`
  normalizes tags, enforces the block-size floor, or performs file input or
  output.
- **Red-state repro:** the codec trims and de-duplicates tags while reading, so
  that `CaptureStore::setTags` (Tranche 3) is no longer the single normalization
  point (PRD supported surface matrix, tag normalization).
- **Closed by:** Task 7.
- **Verification artifact:** `tst_SidecarCodec::keepsTagsAsWritten` (tags
  `[" a ", "A", ""]` survive unchanged); Task 11 inspection
  `git grep -n -E "QJsonDocument|QFile|QSaveFile" -- src` lists only
  `QJsonDocument` lines in `src/core/SidecarCodec.cpp` (after A01, also
  `QFile` and `QSaveFile` lines in `src/core/Settings.cpp`). This inspection is a
  tranche-end check, not a permanent gate, because `UpdateChecker`
  (Tranche 18) will parse release JSON. Tranche 3 adds the G8 history-write
  rule.

### LK-14 The fixture-load test covers every sidecar fixture (PRD migration and compatibility obligation)

- **The work is not complete if** a sidecar fixture in
  `tests/fixtures/sidecars/` can be added, or exist, without being parsed,
  rewritten, and checked for preserved unknown fields by the suite, or if the
  fixture set lacks one fixture per shape type, the unknown-fields fixture,
  the newer-schema fixture, or the malformed inputs.
- **Red-state repro:** the test lists fixture names literally; a new
  `schema2-*.json` fixture added in a later tranche is never loaded.
- **Closed by:** Task 8.
- **Verification artifact:** `tst_SidecarCodec::everyFixtureSurvivesRewrite`,
  which enumerates every `*.json` file in the fixture directory itself (not
  `malformed/`), requires at least eight files, and for each requires a
  successful parse, a rewrite, a second successful parse, an equal
  `CaptureRecord`, and byte-equal compact JSON for every unknown key.

### LK-15 Capture IDs follow R02 (R02; K05)

- **The work is not complete if** `CaptureId::generate` produces anything other
  than the 23-character UTC form, if `parse` accepts a non-canonical or
  impossible ID, or if ordering does not follow creation time at one-second
  resolution.
- **Red-state repro:** an ID formatted from local time (`20261211T160324Z-...`
  for 00:03:24 UTC in UTC-8), or `QDateTime::toString(u"yyyyMMddTHHmmssZ")`
  without quotes, which treats `Z` as a format letter (this rendering was not
  checked against Qt; the test catches it either way).
- **Closed by:** Task 2.
- **Verification artifact:** `tst_CaptureId` functions
  `generatesUtcFormWithSixHexDigits` (input `2026-12-11T16:03:24.512-08:00`
  gives the prefix `20261212T000324Z-`), `generatesSameIdFromSameSeed`,
  `parsesCanonicalId`, `rejectsNonCanonicalIds` (data rows: uppercase digit,
  22 and 24 characters, month 13, February 30, hour 24, second 60, missing
  `Z`, space), `ordersByCreationTime`, and `reportsCreationTime`.

### LK-16 Hotkey bindings parse and write one canonical combination (D10; K04)

- **The work is not complete if** `HotkeyBinding::parse` accepts an empty text,
  more than one chord, a modifier key alone, a keypad modifier, or an unknown
  key name, or if `toString` does not write the canonical portable text.
- **Red-state repro:** `parse(u"Ctrl+Alt"_s)` returns a binding whose key is
  `Qt::Key_Alt`, which `RegisterHotKey` cannot use; or `parse(u"Shift+F11, Ctrl+A"_s)`
  silently keeps the first chord.
- **Closed by:** Task 3.
- **Verification artifact:** `tst_HotkeyBinding` functions
  `parsesShiftF11` (modifiers `Qt::ShiftModifier`, key `Qt::Key_F11`, text
  `Shift+F11`), `writesCanonicalText` (data rows: `ctrl+alt+s` gives
  `Ctrl+Alt+S`; `shift+ctrl+meta+alt+a` gives `Meta+Ctrl+Alt+Shift+A`;
  `print` gives `Print`), and `rejectsInvalidText` (data rows: empty,
  spaces, `Shift+`, `Ctrl+Alt`, `Shift`, `Shift+F11, Ctrl+A`, `Num+5`,
  `Nonsense+Q`, `F36`). These run on G6 as well.

### LK-17 Platform interfaces use Qt types only and build on macOS (L32 preserves; S04)

- **The work is not complete if** a header in `src/platform/` includes a Win32
  header or names a Win32 type, if `eidetic_platform` links anything other than
  `Qt6::Core` and `Qt6::Gui`, or if `eidetic_platform`, `eidetic_platform_fake`,
  and the five fake tests do not build and pass on `core-macos`.
- **Red-state repro:** `ShellServices::restoreForegroundWindow(HWND)`; the
  Windows build works through a transitive include, and the macOS build fails.
  Or `eidetic_platform` gains a private link to `Qt6::Widgets`, which an
  interface-only check would not see.
- **Closed by:** Task 9 (interfaces and target), Task 12 (CI).
- **Verification artifact:** the G6 log on the Task 12 pull request, listing
  the five `tst_Fake*` tests and the seven new core tests as passed on
  `macos-15`; G5; CTest
  `core_link_policy_rejects_platform_private_widgets`; the existing
  `core_link_policy_rejects_platform_widgets`.

### LK-18 Fakes honor the interface rules that later tranches rely on (K09)

- **The work is not complete if** `FakeHotkeyService` drops the previous
  binding when a registration fails, if `FakeClipboardWatcher` emits while
  watching is off, or if `FakeShellServices` cannot simulate failure.
- **Red-state repro:** Tranche 8's "a rebind keeps the old binding when the new
  one fails" test passes against a fake that never had that rule, because the
  fake always replaces the binding.
- **Closed by:** Task 10.
- **Verification artifact:** `tst_FakeHotkeyService::keepsPreviousBindingOnConflict`,
  `tst_FakeClipboardWatcher::emitsOnlyWhileWatching`,
  `tst_FakeShellServices::failingModeReturnsFalseAndRecords`, and one call of
  every interface function through an interface reference in each
  `tst_Fake*` test.

### LK-19 Only the approved governance edits occur (S02, S04; tranche forbidden regressions)

- **The work is not complete if** any root governance document,
  `Docs/eidetic-features.md`, or `.clang-tidy` differs from its start state,
  except the S02 section in `STYLE-vocabulary.md` and the S04 wording in
  `STYLE-cpp.md`, each with its `date-updated` front-matter value.
- **Red-state repro:** an agent "tidies" a heading in `STYLE-vocabulary.md`
  while adding the section, or adds a default-value column to it.
- **Closed by:** Task 1; verified in Task 11.
- **Verification artifact:** SHA-256 of the 10 copied governance documents and
  `Docs/eidetic-features.md` equal the start values under "Required
  revalidation before implementation"; `git diff a03374c -- STYLE-vocabulary.md STYLE-cpp.md`
  shows only the Task 1 hunks.

### LK-20 The tranche starts and ends green, and earlier artifacts stay (common gates)

- **The work is not complete if** any of G1 to G8 fails at tranche end, or if a
  Tranche 1 verification artifact (`tst_BuildVersion`, the link-policy fixture
  tests, `eidetic_placeholder_exits_zero`, the check self-tests) is removed or
  weakened.
- **Red-state repro:** the platform test directory is added only inside the
  Windows block, so `core-macos` still passes without running the fakes.
- **Closed by:** every task; Task 12 on CI.
- **Verification artifact:** the CI run on the Task 12 pull request: eight
  green required checks; `ctest -N` in Task 11 lists every Tranche 1 test plus
  the 12 new Qt Test executables and the new link-policy test.

### LK-21 No agent mutates git or GitHub state (tranche forbidden regression)

- **The work is not complete if** an agent ran any commit, branch, merge,
  push, tag, or pull-request command, or any `gh api` call with a method other
  than `GET`.
- **Red-state repro:** an agent commits the green tree "to save progress".
- **Closed by:** every task; Task 12 is the project owner's.
- **Verification artifact:** the completion report's command log.

## Forbidden passing implementation table

| Lock item | Required behavior | Current code state | Resolved implementation instruction | Forbidden passing implementation | Failing verification artifact |
| --- | --- | --- | --- | --- | --- |
| LK-01 | `resolve(dir)` returns `<dir>/data` (portable) when `<dir>/eidetic.portable` is a regular file, else `GenericDataLocation` plus `/Eidetic` (installed). | `src/core/DataLocation.*` does not exist; G8 already reserves `QStandardPaths` for those files. | Task 4: K01 steps 1 to 4 in `DataLocation::resolve`. | `QStandardPaths::writableLocation(AppDataLocation)` (roaming folder, with organization and application names appended); or a marker check against `QCoreApplication::applicationDirPath()` instead of the argument. | `tst_DataLocation::resolvesInstalledDataFolderWithoutMarker` (LOCALAPPDATA oracle) fails for the roaming folder; `resolvesPortableDataFolderBesideMarker` fails when the argument is ignored, because the temporary directory is not the test executable's directory. |
| LK-02 | Relative or empty input returns `std::nullopt`; a marker directory is not a marker; nothing is created. | No resolver exists. | Task 4: K01 steps 1 and 3; no `mkpath` call in `DataLocation.cpp`. | `QFileInfo(dir, "eidetic.portable").exists()`; `QDir(dir).absolutePath()` on a relative argument (resolves against the working directory); `QDir().mkpath(root)` "for convenience". | `ignoresMarkerDirectory`, `rejectsRelativeExecutableDir` (working directory set to a folder that holds the marker), `rejectsEmptyExecutableDir`, `resolveCreatesNoFolder`. |
| LK-03 | `DataRoot` is built only by `DataLocation`; R03 top-level names exist only in `DataRoot.cpp`. | No type exists. | Task 4: private constructor and `friend class DataLocation` (K02); Task 5: `Settings` uses `settingsFilePath()`. | A public constructor kept "for tests"; `Settings` appending `/settings.ini` itself. | The two `static_assert` lines in `tst_DataLocation` stop compilation; Task 11 `git grep` lists any R03 name outside `DataRoot.cpp`. |
| LK-04 | `isIngestEnabled()` is `false` unless the stored text is `true`, case-insensitive. | No `Settings` exists. | Task 5: boolean parser of K03; no `toBool`. | `settings.value(key, false).toBool()`, which reads `garbage` as `true`. | `unreadableIngestValueReadsAsOff` rows `garbage`, `yes`, `on`, and `1`. |
| LK-05 | 10 keys, one table, typed accessors, one `.value(` call. | No `Settings` exists. | Task 5: K03 table and helper. | A getter with its own default literal (`value("preview/enabled", true)`), which behaves identically today and drifts later; a `value(QString key)` accessor. | `declaresExactlyTheApprovedKeys` and `everyKeyReadsItsDecidedDefault` (literal lists); the Task 11 inspection of `.value(` call sites; G8 `settings`. |
| LK-06 | Unreadable text warns and reads as default without a rewrite; writes keep undeclared keys and a newer version; failed writes return `false`; a later write can succeed. | No `Settings` exists. | Task 5: local `QSettings` per call; `status() != AccessError`; version rule of K03 (the first two amended by A01). | A `std::unique_ptr<QSettings>` member reused for every call (sticky `AccessError`); `setValue` of a whole rebuilt file; writing `settings/version=1` unconditionally. | `writeSucceedsAfterEarlierFailure` (the directory is removed between two writes), `writeKeepsNewerSettingsVersion` (7 stays 7), `writeKeepsUndeclaredKeys`, `getterDoesNotWriteFile` (file bytes and modification time unchanged), `unreadableValueWarnsAndUsesDefault` with `QTest::ignoreMessage`. |
| LK-07 | Each shape type round-trips exactly, including block size 8. | No codec or shape types exist. | Task 6: K06 types; Task 7: K08 rules, numbers written as `QJsonValue(double)`. | Coordinates through `QString::number`, or tests that compare `QPointF` with fuzzy `==`; a codec that clamps `blockSize` to 10. | `roundTripsEachShapeType` (`double` equality and byte idempotence); `keepsBlockSizeBelowFloor`. |
| LK-08 | `#RRGGBBAA` read and written in R04 order, uppercase on write. | No codec exists. | Task 7: manual hexadecimal parse in `SidecarCodec.cpp`. | `QColor::fromString(text)` with `QColor::name(QColor::HexArgb)`, which reads and writes `#AARRGGBB`. | `readsColorAsRedGreenBlueAlpha`. |
| LK-09 | Every unknown top-level value keeps its compact JSON bytes. | No codec exists. | Task 7: copy unknown keys as `QJsonValue` into `PreservedFields`; Task 8: fixture and byte test. | A typed-struct-only codec; or copying via `QJsonValue(v.toDouble())`, which `QJsonValue ==` would accept. | `preservesUnknownTopLevelFields` with `futureInteger` 9007199254740993 and `futureMaxInteger` 9223372036854775807, compared as compact bytes. |
| LK-10 | Unknown `type` objects stay whole and in position; unknown members of known shapes stay. | No codec exists. | Task 6: `UnsupportedShape` alternative and `unknownFields`; Task 7: K08 shape rules. | Skipping unknown shapes; appending them at the end of the list; keeping only R04 members of a known shape. | `keepsUnsupportedShapeInPlace` (index 1), `keepsUnknownMembersOfKnownShape`. |
| LK-11 | Schema 2 parses; `serialize` writes `max(parsed, 1)`. | No codec exists. | Task 7: K08 step 3 and serialize step 2. | `serialize` writing `currentSchema`; `parse` returning `UnsupportedSchema` for 2. | `readsNewerSchemaAndKeepsIt`, `writesCurrentSchemaForNewCapture`. |
| LK-12 | Every malformed input returns an error with no `ParsedSidecar`; schema below 1 is `UnsupportedSchema`; the dispatch has only `case 1:`. | No codec exists. | Task 7: K08 validation tables. | Lenient reads (`toInt()` of a string gives 0, accepted as width 0); a `case 0:` migration step. | `reportsEachMissingKey`, `reportsEachInvalidValue`, `rejectsNonJsonInput`, `rejectsNonObjectInput`; Task 11 dispatch inspection. |
| LK-13 | Only `SidecarCodec.cpp` uses `QJsonDocument` in `src/`; tags are kept as written. | No JSON code exists. | Task 7: codec reads tags verbatim. | Trimming and de-duplicating tags in `parse` "to be helpful". | `keepsTagsAsWritten`; Task 11 `git grep` inspection. |
| LK-14 | The suite parses and rewrites every fixture file it finds. | `tests/fixtures/` does not exist. | Task 8: directory enumeration with `QDir::entryList({u"*.json"_s}, QDir::Files)`. | A literal list of fixture names in the test. | `everyFixtureSurvivesRewrite` fails when its count check (at least eight) fails; Task 11 probe P9 adds a temporary ninth fixture with a planted unknown field and confirms the test loads it. |
| LK-15 | 23-character UTC ID, strict parse, chronological order. | No type exists. | Task 2: K05. | Formatting local time; accepting uppercase digits; ordering by suffix first. | `generatesUtcFormWithSixHexDigits` (UTC-8 input), `rejectsNonCanonicalIds`, `ordersByCreationTime`. |
| LK-16 | One chord, allowed modifiers only, a non-modifier key, canonical text. | No type exists. | Task 3: K04. | Returning `QKeySequence::fromString(...)[0]` without checks; storing the user's text verbatim. | `rejectsInvalidText` rows `Ctrl+Alt`, `Shift+F11, Ctrl+A`, `Num+5`; `writesCanonicalText`. |
| LK-17 | Platform headers compile on macOS with Qt types only; `eidetic_platform` links `Qt6::Core` and `Qt6::Gui` only. | `eidetic_platform` is `INTERFACE` with no header. | Task 9: K09 interfaces and K10 `STATIC` target; new fixture test. | `HWND` or `UINT` parameters; adding the platform test directory only on Windows; a `PRIVATE Qt6::Widgets` link. | G6 log on the Task 12 pull request; `core_link_policy_rejects_platform_private_widgets`; G5. |
| LK-18 | Fakes keep the previous binding on failure, emit only while watching, and simulate failure. | No fakes exist. | Task 10: K09 fake rules. | Fakes that ignore the rules, so later tranche tests prove nothing. | `keepsPreviousBindingOnConflict`, `emitsOnlyWhileWatching`, `failingModeReturnsFalseAndRecords`. |
| LK-19 | Only the S02 and S04 hunks change governance files. | Hashes under "Required revalidation". | Task 1: exact edits. | Reflowing paragraphs or adding defaults to the vocabulary section. | Task 11 hashes and `git diff a03374c` on the two edited files. |
| LK-20 | G1 to G8 green on CI; Tranche 1 artifacts kept. | Green on `a03374c`. | Every task ends at its checkpoint; Task 12 runs CI. | Moving `add_subdirectory(platform)` under `if(WIN32)`; deleting a link-policy fixture to make configure pass. | CI run on the Task 12 pull request; Task 11 `ctest -N` list. |
| LK-21 | No agent git or GitHub mutation. | Owner-only history. | Tasks 1 to 11 and 13 use read-only commands; Task 12 is the owner's. | An agent creating the feature branch or the pull request. | Completion report command log. |

## Handoff packet

- **Active authorities:** the 12 root governance documents under "Governance",
  read line by line (`STYLE-agent-language.md` mandatory); the PRD
  `01_prd.md` (Approved); the tranche plan `02_tranches.md` (Approved),
  sections "Common execution controls", "Proposed tranche-level decisions"
  (TD07), and "Tranche 2"; this tasking file once `Approved`.
- **Parent documents:** `01_prd.md`; `02_tranches.md`; the Tranche 1 tasking
  `03-01_tranche-01--tasking-1.md` and completion report
  `03-01_tranche-01--completion-report-1.md` (the version on pull request 2).
- **Settled decisions and non-negotiables:** S01 to S05; D04, D06, D07, D09,
  D10, D12, D22, D23, D31, D34; R02, R03, R04, R17; TD05 (codec keeps block
  sizes below 10), TD07; K01 to K13; the PRD non-negotiable protections.
- **Authorization boundary:** greenfield modules; internal design is fixed by
  K01 to K13; the recorded interface changes are `DataLocation::resolve`
  returning `std::optional<DataRoot>`, `CaptureId::generate` taking the
  creation instant, and `eidetic_platform` becoming `STATIC`. Before v1.0.0,
  sidecar schema, settings keys, and data-folder layout may change only with
  their version fields and fixtures (D31); this tranche defines version 1 of
  each.
  - Forbidden: any governance edit beyond S02 and S04; any Win32 header or
    type outside `src/platform/win/`; any link of `eidetic_core` or
    `eidetic_platform` outside the policy; any history-file write; any
    settings default or key outside the `Settings` table; any sidecar JSON
    outside `SidecarCodec`; agent git or GitHub mutation.
- **Current-state diagnosis:** see "Before the tranche". No responsible entity
  for data location, settings, or sidecars exists; this tranche creates them.
- **Primary-goal lock:** LK-01 to LK-21.
- **Direct red-state repros:**
  - `eidetic.portable` beside the executable still yields `%LOCALAPPDATA%`
    (LK-01).
  - `resolve(".")` uses the working directory (LK-02).
  - `ingest/enabled=garbage` reads as on (LK-04).
  - The unknown-fields fixture loses `futureNested`, or `futureInteger` changes
    after a `toDouble()` copy (LK-09).
  - `#11223344` is read as `#AARRGGBB` (LK-08).
  - A schema 2 sidecar is rewritten as schema 1 (LK-11).
- **Responsible entities, rules, consumers, and forbidden duplicates:**
  - `DataLocation::resolve` is the single authoritative resolver of the data
    root (K01). Consumers: `Settings` now; `CaptureStore`, `HistoryIndex`,
    `ThumbnailCache`, `ExportService`, and the log sink later, all through
    `DataRoot`. Forbidden: any other `QStandardPaths` call, any public
    `DataRoot` constructor, any R03 name outside `DataRoot.cpp`. Artifacts:
    LK-01 to LK-03; G8 `standard-paths`.
  - `Settings` is the only code that reads or writes settings keys, and its
    table is the only declaration of keys and defaults (K03). Consumers in
    later tranches: the composition root, `HotkeyDialog`, `SettingsDialog`,
    `FirstRunDialog`, `UpdateChecker`, and `GalleryWindow`, each through typed
    accessors. Forbidden: `QSettings` elsewhere, default literals in callers
    or test helpers, untyped accessors. Artifacts: LK-04 to LK-06; G8
    `settings`.
  - `SidecarCodec` is the only code that parses or writes sidecar JSON (K08).
    Consumers: `CaptureStore` (Tranche 3), which reads, changes one field, and
    rewrites with the same `PreservedFields`; `HistoryIndex::rebuild` through
    `CaptureStore`. Forbidden: a second JSON reader of sidecars, tag
    normalization in the codec, block-size clamping in the codec. Artifacts:
    LK-07 to LK-14.
  - `formatUtcTimestamp` and `parseUtcTimestamp` are the single authoritative
    implementation of the stored timestamp text. Consumers: `SidecarCodec`
    and `Settings`. Artifact: `tst_UtcTimestamp`.
  - `HotkeyBinding::parse`, `fromCombination`, and `toString` are the single
    authoritative implementation of the binding text. Consumers: `Settings`
    now; `HotkeyService`, `HotkeyDialog`, `SettingsDialog`, and
    `FirstRunDialog` later. Artifact: LK-16.
  - `CaptureId` is the single authoritative implementation of the capture ID
    form. Consumers: `SidecarCodec` now; `CaptureStore`, `HistoryIndex`, and
    every module that names a capture later. Artifact: LK-15.
- **Exact files or surfaces in scope:**
  - governance: `STYLE-vocabulary.md` (S02 section only) and `STYLE-cpp.md`
    (S04 wording only)
  - core: `src/core/` files of K01 to K08 and `src/core/CMakeLists.txt`
  - platform: `src/platform/` files of K09 and `src/platform/CMakeLists.txt`;
    `src/platform/fake/` (all files)
  - build: `src/CMakeLists.txt`; the root `CMakeLists.txt` (comment only)
  - tests: `tests/CMakeLists.txt`, `tests/core/` (new tests and
    `CMakeLists.txt`), `tests/platform/` (all files),
    `tests/fixtures/sidecars/` (all files)
  - link policy: `tests/checks/CMakeLists.txt` (one test) and
    `tests/checks/fixtures/cmake-link/rejects-platform-private-widgets/`
  - documentation: `README.md` (the description paragraph only)
  - workflow: the completion report
    `03-02_tranche-02--completion-report-1.md`
- **Exact files or surfaces out of scope:**
  - modules of later tranches: `CaptureStore`, `HistoryIndex`, `Flattener`,
    `ClipboardPayload`, `ClipboardPublisher`, `ClipboardIngestor`,
    `ExportService`, `DesktopGeometry`, `ThumbnailCache`, `CaptureController`
  - any file write under a data root other than `settings.ini`
  - `src/platform/win/` (unchanged, still an `INTERFACE` target), `src/app/`,
    `src/ui/`, `src/main.cpp`
  - check code and gate definitions: `tools/`, `cmake/`, `.github/`,
    `.clang-format`, `.clang-tidy`
  - `Docs/` (no manual matrix row is touched in this tranche); `packaging/`;
    `site/`
  - the other 10 governance documents; the PRD; the tranche plan; the
    Tranche 1 documents
- **Required upstream primary sources:** the files listed under "Upstream
  primary-source conclusions", at tag `v6.12.1`.
- **Green-state gates:** G1 to G8 at start (`a03374c`) and at end (Task 12
  pull request); the task checkpoints under "Tranche execution rule".
- **Stop conditions:** the common stop conditions of the tranche plan; plus:
  - `qstandardpaths_win.cpp` at `v6.12.1` does not map `GenericDataLocation`
    to `FOLDERID_LocalAppData`
  - Qt JSON loses content of a value that an Eidetic build writes (K13)
  - `QKeySequence` `PortableText` parsing differs between Windows and macOS
    for any `tst_HotkeyBinding` row
  - the S02 or S04 edit cannot be made without changing other text
  - a needed settings key, sidecar key, shape type value, or type name is not
    in this file
  - `AUTOMOC` cannot build `eidetic_platform` as specified in K10
  - any task cannot end at its checkpoint

## Required revalidation before implementation

- Read the tranche plan section "Tranche 2", the "Common execution controls",
  and TD05, TD06, TD07, and TD15. Read these PRD sections in full: "Primary-goal
  lock" (L09, L11, L17, L31, L32), "Implementation decisions" (D04 to D12,
  D22, D23, D31, D34, R01 to R06, R17), "Target architecture", "Module design"
  (`SidecarCodec`, `DataLocation` and `Settings`, the platform interfaces),
  "Tranche gates", and "Handoff packet".
- Re-run these checks, and stop if a result differs from this file:
  - `git log --oneline -1 main` is `a03374c`, or a later commit that changes
    only `.workflow-docs/` (pull request 2); record which
  - `gh run list --repo brendenalkire/eidetic --branch main --limit 1`
    (read-only) shows success
  - no file named in "Exact files or surfaces in scope" as new exists yet
  - SHA-256 values:
    - `STYLE-architecture.md`: `73c8f24df04b421033ec8ea5da0c880eefe391a0ffcf966be0f3d6dd11908042`
    - `STYLE-verification.md`: `eb38f0c3dda5f041b929f7b4d359765e60e72d2e5b1f95f0547524b70d219354`
    - `STYLE-workflow-docs.md`: `627cde58cfc981c7a249298423475b014a8b24c61559ca32b52e6f83c39ee307`
    - `STYLE-workflow-vocabulary.md`: `e271d37cd6032a8c5b921bfa08140884d3ec221c49b7f9621cd8d24ef5169a61`
    - `STYLE-upstream-contracts.md`: `7b1b29915a326abf9ea61e016ec75832f155a5409d7cd1c446162f581e378393`
    - `STYLE-agent-handoffs.md`: `3e33b580ab608eb1e8a65016451424c615b952bcc576ae904f757b23598028b9`
    - `STYLE-agent-language.md`: `9906fa05da7728855f783b0d1e57936666304ed07ec7e3f7bd80e7a5618f68e7`
    - `STYLE-writing.md`: `63afce1cce6c4fa48e849b3e02510c6e96073c3711f3b265abaa520f7e19b90a`
    - `STYLE-docs.md`: `fc4efee3ce7bc7258822628969ad7446e13746092c3e4ffd15bc3c0789697424`
    - `STYLE-git.md`: `abded604a70f554698ecd8f31678db21ea15d60880eafd2df2e2ddc21c996f05`
    - `STYLE-vocabulary.md` (before Task 1): `6e90a0a480ef73408123b2208379f91ff5ef53ebc4ad0e22e35352fd26c33949`
    - `STYLE-cpp.md` (before Task 1): `79dcf0e2c725b91c1ce12cfd0f7126f3e2142445dad09e17d9c02670c5425fed`
    - `Docs/eidetic-features.md`: `42b2363e12af5b75687d7cad59443693f6aa4c5725bb4e2f702f7cc78152cc03`
- Reread the upstream files under "Upstream primary-source conclusions" with
  `gh api -H "Accept: application/vnd.github.raw" "repos/qt/qtbase/contents/<path>?ref=v6.12.1"`
  into the agent's scratchpad, before the task named beside each.
- Re-check the authorization boundary before any change. If the diagnosis no
  longer matches the repository, stop and raise it with the project owner.

## Tranche execution rule

The tranche starts green on `main` at `a03374c`. The project owner creates the
feature branch `feature/tranche-02-core-domain-types` from `main` before Task 1
(OneFlow, `STYLE-git.md`); the agent works in that checkout and does not
commit.

Every task ends at the local task checkpoint TC, run in the session that the
`README.md` section "Build and test" prepares:

1. `cmake --preset windows-msvc-x64-debug`, `cmake --build --preset windows-msvc-x64-debug`,
   and `ctest --preset windows-msvc-x64-debug`
2. the same three commands for `windows-msvc-x64-release`
3. the six commands of the `README.md` section "Run the checks locally"

TC covers G1 to G5, G7, and G8 locally. G6 cannot run on the Windows machine;
Task 12 runs it on CI. Task 1 changes only documents, and its checkpoint is
commands 3 and the LK-19 diff.

This tranche removes no code, because no earlier implementation of these
responsibilities exists. It prevents these from forming: a second resolver of
the data root, a public `DataRoot` constructor, an R03 name outside
`DataRoot.cpp`, `QSettings` or a settings default outside `Settings`, a second
sidecar JSON reader or writer, a second timestamp format, and a Win32 type in a
platform header.

Docs adapt to the API: `README.md` changes only its description paragraph, to
state what the build now contains. No API changes to satisfy a document.

## Non-negotiable execution rules

- Do not edit any governance document except the S02 section and the S04
  wording, and do not edit `Docs/eidetic-features.md`.
- Do not put a settings key string, a settings default, or `QSettings`
  anywhere but `src/core/Settings.cpp` and `src/core/Settings.h`. Tests may use
  `QSettings` and raw file text to inspect `settings.ini`.
- Do not call `QStandardPaths` outside `src/core/DataLocation.cpp`, and do not
  give `DataRoot` a public constructor.
- Do not parse or write sidecar JSON outside `SidecarCodec.cpp`. Do not use
  `QColor::fromString` or `QColor::name` for sidecar colors.
- Do not use `QVariant::toBool`, `QVariant::toInt`, or `QJsonValue::toInt`
  default fallbacks to read stored text; each reader validates as K03 and K08
  state.
- Do not compare preserved JSON with `QJsonValue::operator==`; compare compact
  bytes.
- Do not add a migration step, a schema 0 case, a settings migration, or a
  layout version constant.
- Do not add a Win32 header, a Win32 type, or `Q_OS_WIN` to `src/platform/`,
  `src/platform/fake/`, `src/core/`, or `tests/`.
- Do not link `eidetic_core` to `eidetic_platform` in this tranche, and do not
  link `eidetic_platform` to anything but `Qt6::Core` and `Qt6::Gui`.
- Do not write any file under `%LOCALAPPDATA%\Eidetic` or the macOS
  equivalent, in a test or by hand.
- Do not edit `tools/`, `cmake/`, `.github/`, `.clang-format`, or `.clang-tidy`.
  Do not add a `NOLINT` without a named check and reason, or a clang-format
  `off` comment.
- Do not copy or adapt code from Flameshot, ShareX, Greenshot, or any GPL
  project.
- Do not commit, branch, merge, push, tag, or open or change pull requests.

## Concrete anti-patterns or removal targets

- A "temporary" public `DataRoot` constructor for tests; tests use the
  portable marker (K11).
- `Settings` getters that pass their own default to `QSettings::value`.
- A `std::unique_ptr<QSettings>` member in `Settings`.
- A codec built from a typed struct only, or one that keeps unknown keys only
  at the top level and drops them inside known shapes.
- Unknown shapes moved to the end of the list, or held in a separate list
  outside `Annotation::shapes`.
- Tag trimming, de-duplication, or case folding in `SidecarCodec`.
- Block-size clamping in `SidecarCodec` or in a shape type.
- A shared "JSON helper" used by more than `SidecarCodec`.
- A `CaptureId` that reads the system clock.
- A `HotkeyBinding` that stores the user's text instead of the canonical
  text, or that holds the default `Shift+F11`.
- A platform interface with a Win32 type, an `HWND`-sized `void *`, or a
  method that exists only for one fake.
- Fakes that hold domain defaults or that skip the K09 rules.
- A fixture-load test with a literal fixture list.
- Partial surface migration: `Settings` on the new `DataRoot` accessors while a
  test helper or another module builds `settings.ini` paths itself.

## Failure-oriented verification

Each red-state probe below is a temporary change made in Task 11. The agent
runs the named test, records that it fails, restores the file, checks the
file's SHA-256 against the value before the probe, and records that the test
passes again:

- P1: in `Settings.cpp`, read booleans with `QVariant::toBool`;
  `unreadableIngestValueReadsAsOff` fails.
- P2: in `SidecarCodec.cpp`, start `serialize` from an empty object instead of
  `preserved.unknownFields`; `preservesUnknownTopLevelFields` fails.
- P3: copy each unknown value as `QJsonValue(value.toDouble())` when that value
  is a number; `preservesUnknownTopLevelFields` fails on `futureInteger`.
- P4: write `currentSchema` in `serialize`; `readsNewerSchemaAndKeepsIt` fails.
- P5: read colors with `QColor::fromString`; `readsColorAsRedGreenBlueAlpha`
  fails.
- P6: in `DataLocation.cpp`, test the marker with `QFileInfo::exists`;
  `ignoresMarkerDirectory` fails.
- P7: use `QStandardPaths::AppDataLocation`;
  `resolvesInstalledDataFolderWithoutMarker` fails.
- P8: make `parse` return `UnsupportedSchema` for schemas above 1;
  `readsNewerSchemaAndKeepsIt` and `everyFixtureSurvivesRewrite` fail.
- P9: add a temporary fixture `schema1-probe.json` with an unknown key
  `probeField` and make `serialize` drop exactly that key;
  `everyFixtureSurvivesRewrite` fails, which shows that the test enumerates
  the directory.
- P10: in `HotkeyBinding.cpp`, remove the modifier-key rejection;
  `rejectsInvalidText` row `Ctrl+Alt` fails.
- P11: in `FakeHotkeyService.cpp`, replace the binding on every result;
  `keepsPreviousBindingOnConflict` fails.

CI checks that must fail a bad shape:

- `core_link_policy_rejects_platform_private_widgets` passes only with the exact
  rejection message.
- G6 on the Task 12 pull request runs the platform and core tests on
  `macos-15`.

Positive checks that the result is usable:

- `tst_Settings::writeThenReadEveryKey` writes a non-default value to every
  key through its setter and reads it back through a new `Settings` object.
  The file text then shows `[ingest]` with `enabled=true` and `[settings]`
  with `version=1`, readable by a person.
- `tst_SidecarCodec::writesReadableSidecar` checks that the written text is
  indented JSON with LF line endings, contains `"schema": 1`, and parses with
  `QJsonDocument` to the R04 key set.
- `ctest -N` lists 12 new Qt Test executables, and the core ones run on
  `macos-15`.

## Tasks

### 1. Apply the two approved governance edits

**Type**: CONFIG
**Output**: `STYLE-vocabulary.md` with a new final section "Settings keys"; `STYLE-cpp.md` with the S04 wording
**Depends on**: none
**Positive contract**: `STYLE-vocabulary.md` ends with a level-two section `## Settings keys` that lists the 10 K03 keys in table order, each with its value form and a one-sentence meaning, and names `src/core/Settings.cpp` as the only declaration of defaults. Its front matter `date-updated` is the edit date. In `STYLE-cpp.md`, section "Platform confinement", the text "and the header-only target `eidetic_platform` only" reads "and the target `eidetic_platform` only", and `date-updated` is the edit date. No other byte changes in either file, and line wrapping of untouched lines is unchanged.
**Negative contract**: the vocabulary section states no default value; no existing entry, heading, or paragraph changes; no other governance document changes.
**Files**: `STYLE-vocabulary.md`, `STYLE-cpp.md`.
**Out of scope**: the vocabulary entry for "shape" (S03 leaves it unchanged); any sidecar key or shape type value (R04 and K08 define them); the other 10 governance documents.
**Verification**: `git diff -- STYLE-vocabulary.md STYLE-cpp.md` shows exactly the new section, the one wording change, and the two `date-updated` lines; `python tools/checks/governance_check.py --root .` exits 0; the proscribed-term search of Tranche 1 Task 9 over the new section finds no proscribed term.

Edit both files with exact text replacement; do not reflow or reformat. For the
vocabulary section, write one introductory paragraph: each key is a key in
`settings.ini` (R03); the table in `src/core/Settings.cpp` is the only
declaration of each key's default; changing a key requires the project owner's
approval and an update here. Follow it with a list in K03 table order. Each
list line names the key in code font, its value form (decimal integer, `true`
or `false`, hotkey binding text, UTC timestamp or empty), and what it controls,
in canonical terms (for example, "`history/cap`: decimal integer; the number of
captures history holds before pruning removes the oldest unpinned captures").
Use spaced prose terms, follow `STYLE-writing.md` and `STYLE-docs.md`, and use
none of the proscribed terms.

### 2. Write the capture ID, the UTC timestamp functions, and their tests

**Type**: WRITE
**Output**: `CaptureId`, `formatUtcTimestamp`, `parseUtcTimestamp`, `Origin`, `CaptureMode`; `tst_CaptureId`, `tst_UtcTimestamp`
**Depends on**: 1
**Positive contract**: `CaptureId` and the timestamp functions behave exactly as K05 and K05a state; `Origin.h` and `CaptureMode.h` hold only their enumerations; the two tests pass in Debug and Release.
**Negative contract**: `CaptureId` reads no clock and no file system; no second timestamp formatter or parser exists; no sidecar string mapping exists in `Origin.h` or `CaptureMode.h`.
**Files**: `src/core/CaptureId.h`, `src/core/CaptureId.cpp`, `src/core/UtcTimestamp.h`, `src/core/UtcTimestamp.cpp`, `src/core/Origin.h`, `src/core/CaptureMode.h`, `src/core/CMakeLists.txt`, `tests/core/tst_CaptureId.cpp`, `tests/core/tst_UtcTimestamp.cpp`, `tests/core/CMakeLists.txt`.
**Out of scope**: collision handling (Tranche 3); any `Clock` type; `CaptureRecord` (Task 6).
**Verification**: the LK-15 test functions; `tst_UtcTimestamp` functions `formatsUtcWithMilliseconds` (a UTC-8 input is written in UTC with `Z`), `parsesWrittenForm`, and `rejectsOtherIsoForms` (rows: no milliseconds, lowercase `z`, `+00:00`, space separator, no zone, empty); TC.

Reread `qdatetime.cpp` (`toString` and `fromString` for `Qt::ISODateWithMs`)
first. Implement K05a, then K05. Generate the time part with
`createdAt.toUTC().toString(u"yyyyMMdd'T'HHmmss'Z'"_s)`. In `parse`, check the
length (23), the separators at positions 8, 15, and 16, the digit and
lowercase-hexadecimal character classes, then `QDate` and `QTime` validity.
`creationTime` rebuilds the UTC `QDateTime` from the parsed fields.
`tst_CaptureId` uses `QRandomGenerator(42)` twice for
`generatesSameIdFromSameSeed`, and asserts the suffix pattern and range for
several seeds. `ordersByCreationTime` generates IDs for instants one second
apart and checks `<` both on the IDs and on `toString()`. Register both tests
with `eidetic_add_qt_test`.

### 3. Write the hotkey binding and its test

**Type**: WRITE
**Output**: `HotkeyBinding`; `tst_HotkeyBinding`
**Depends on**: 1
**Positive contract**: `parse`, `fromCombination`, `toString`, and the accessors behave as K04 states; every LK-16 row passes.
**Negative contract**: no default binding in the type; no stored user text; no public constructor; no platform key mapping.
**Files**: `src/core/HotkeyBinding.h`, `src/core/HotkeyBinding.cpp`, `src/core/CMakeLists.txt`, `tests/core/tst_HotkeyBinding.cpp`, `tests/core/CMakeLists.txt`.
**Out of scope**: Win32 virtual-key mapping and `Invalid` results for unregistrable keys (Tranche 8); `HotkeyDialog` (Tranche 8).
**Verification**: the LK-16 test functions, plus `fromCombinationRejectsKeypadModifier` and `roundTripsEveryAcceptedRow` (`parse(toString())` equals the binding for every accepted row); TC.

Reread `qkeysequence.cpp` (`assign`, `decodeString`, `encodeString`, and the
Apple-specific branch) first. Implement K04 with `QKeySequence` and
`QKeyCombination` only. Write the test rows of LK-16 literally. If any row's
result on Windows depends on the Apple-only decoder branch, the K04 rules must
reject that input on both platforms; if one cannot, stop (handoff stop
condition).

### 4. Write the data root and data location, and their test

**Type**: WRITE
**Output**: `DataRoot`, `DataLocationKind`, `DataLocation`; `tst_DataLocation`
**Depends on**: 1
**Positive contract**: K01 and K02 hold; every LK-01, LK-02, and LK-03 test function in `tst_DataLocation` passes in Debug and Release; `ownership_check.py` passes with `QStandardPaths` only in `src/core/DataLocation.cpp`.
**Negative contract**: no public or default constructor of `DataRoot`; no `mkpath`, file open, or environment read in `DataLocation.cpp`; no fallback root.
**Files**: `src/core/DataRoot.h`, `src/core/DataRoot.cpp`, `src/core/DataLocation.h`, `src/core/DataLocation.cpp`, `src/core/CMakeLists.txt`, `tests/core/tst_DataLocation.cpp`, `tests/core/CMakeLists.txt`.
**Out of scope**: folder creation and `layout-version` (Tranche 3); the composition root's call of `resolve` (Tranche 7); M-PORT-1 (Tranche 19).
**Verification**: the LK-01 to LK-03 artifacts, plus `dataRootNamesLayoutPaths` (each accessor equals `path()` plus its literal R03 suffix) and `normalizesSeparatorsAndTrailingSlash` (an input with backslashes and a trailing separator gives a cleaned `/` path); TC.

Reread `qstandardpaths_win.cpp` first; if `GenericDataLocation` does not map to
`FOLDERID_LocalAppData`, stop. Implement K02, then K01, with `lcDataLocation`
(K12). In the test, create a `QTemporaryDir` per function. For
`rejectsRelativeExecutableDir`, write the marker into the temporary directory,
set it as the working directory with `QDir::setCurrent`, call
`resolve(u"."_s)` and `resolve(u"bin"_s)`, require `std::nullopt` for both, and
restore the previous working directory in all paths. For
`ignoresMarkerDirectory`, create a directory named `eidetic.portable` and
require the installed result. For `resolveCreatesNoFolder`, require that
`<temp>/data` does not exist after a portable resolve. Use the K11 oracle for
the installed path, and expect `QTest::ignoreMessage` for the critical message
of each rejected input.

### 5. Write the settings store and its test

**Type**: WRITE
**Output**: `Settings`; `tst_Settings`
**Depends on**: 2, 3, 4
**Positive contract**: K03 holds; every LK-04, LK-05, and LK-06 test function and `writeThenReadEveryKey` pass in Debug and Release; `ownership_check.py` passes.
**Negative contract**: no `QSettings` member, no `toBool` or `toInt` on `QVariant`, no default outside the table, no untyped accessor, no write in any getter, no settings path built outside `DataRoot`.
**Files**: `src/core/Settings.h`, `src/core/Settings.cpp`, `src/core/CMakeLists.txt`, `tests/core/tst_Settings.cpp`, `tests/core/CMakeLists.txt`.
**Out of scope**: any caller of `Settings` (Tranches 7, 8, 16, 17, 18); change notification; settings migration.
**Verification**: the LK-04 to LK-06 artifacts and `writeThenReadEveryKey`; TC.

Reread `qsettings.cpp` (`QConfFile::isWritable`,
`QConfFileSettingsPrivate::syncConfFile`, `QSettingsPrivate::setStatus`,
`variantToString`, `iniEscapedKey`) and `qmetatype.cpp` (`convertToBool`)
first. Implement K03 exactly: the table, one read helper that is the only
`.value(` call, one write helper that sets the key and the version and syncs,
and typed accessors that call the helpers. In the test, build each data root
through `DataLocation::resolve` and the portable marker (K11). Write
unreadable stored values by writing raw `settings.ini` text with `QFile` in the
test.
- `unreadableValueWarnsAndUsesDefault` has one row per value kind: `garbage`
  for a boolean, `0` and `abc` for `history/cap`, `Ctrl+Alt` for
  `hotkey/binding`, and `yesterday` for `updateCheck/lastCheckedAt`.
- `writeFailureReturnsFalse` creates a directory at `settingsFilePath()`.
- `writeSucceedsAfterEarlierFailure` removes that directory, calls a setter
  again on the same `Settings` object, and requires `true`.
- `getterDoesNotWriteFile` compares the file's bytes and its last
  modification time before and after calling every getter.

### 6. Write the shape types, annotation, and capture record, and the annotation test

**Type**: WRITE
**Output**: `Shape.h`, `Annotation`, `CaptureRecord.h`; `tst_Annotation`
**Depends on**: 2
**Positive contract**: the types are exactly K06 and K07; `Annotation::hasUnsupportedShapes` returns `true` only when the list holds an `UnsupportedShape`; `tst_Annotation` passes.
**Negative contract**: no domain default (color, block size, stroke width) and no block-size floor in any type; no `PreservedFields` or opaque top-level JSON in `CaptureRecord`; no rendering code.
**Files**: `src/core/Shape.h`, `src/core/Annotation.h`, `src/core/Annotation.cpp`, `src/core/CaptureRecord.h`, `src/core/CMakeLists.txt`, `tests/core/tst_Annotation.cpp`, `tests/core/CMakeLists.txt`.
**Out of scope**: `Flattener` behavior for unsupported shapes (TD06, Tranche 4); viewer items (Tranche 14).
**Verification**: `tst_Annotation` functions `reportsUnsupportedShapes` (an `UnsupportedShape` at index 0, 1, or last gives `true`), `reportsNoUnsupportedShapesForKnownTypes`, and `comparesShapesByValue` (two equal annotations compare equal; changing one `unknownFields` member makes them differ); TC.

Write the aggregates as K06 and K07 list them, with defaulted `operator==`,
and include only the Qt headers they need (`QColor`, `QJsonObject`, `QPointF`,
`QRectF`, `QList`, `QString`, `QStringList`, `QDateTime`, `QByteArray`) and
`<optional>` and `<variant>`. Every class or struct named in the PRD module
map starts its header with the responsibility comment that `STYLE-cpp.md`
"Comments" requires.

### 7. Write the sidecar codec with per-shape fixtures and its validation tests

**Type**: WRITE
**Output**: `SidecarCodec`; fixtures `schema1-arrow.json`, `schema1-rectangle.json`, `schema1-highlight.json`, `schema1-pixelate.json`, `schema1-clipboard.json`, `schema1-recovered.json`, `malformed/empty.json`, `malformed/truncated.json`, `malformed/not-an-object.json`; `tst_SidecarCodec` (first part)
**Depends on**: 2, 6
**Positive contract**: K08 holds in full, including preservation code; the LK-07, LK-08, LK-11, LK-12, and LK-13 test functions, `writesReadableSidecar`, and `keepsBlockSizeBelowFloor` pass in Debug and Release.
**Negative contract**: no file input or output and no logging in the codec; no tag normalization or block-size clamping; no `QColor` text conversion; no migration case other than schema 1; no `QJsonDocument` elsewhere in `src/`.
**Files**: `src/core/SidecarCodec.h`, `src/core/SidecarCodec.cpp`, `src/core/CMakeLists.txt`, `tests/core/tst_SidecarCodec.cpp`, `tests/core/CMakeLists.txt`, the nine fixture files named under Output.
**Out of scope**: `CaptureStore` reading and writing sidecar files (Tranche 3); logging of parse errors (Tranche 3); the unknown-fields and newer-schema fixtures (Task 8).
**Verification**: the artifacts named; TC.

Reread `qjsonparser.cpp`, `qjsonwriter.cpp`, `qjsonobject.cpp`,
`qjsonvalue.cpp`, `qjsondocument.cpp`, and `qcolor.cpp` first. Implement K08,
including unknown-key and unsupported-shape preservation, because the codec
must never exist in a dropping form. Write each fixture by hand as indented
JSON with all 14 keys, a valid capture ID, `contentHash` of 64 hexadecimal
digits, and:
- `schema1-arrow.json`: origin `eidetic`, capture mode `region`, one arrow
  `s1`, color `#E53935FF`, stroke width 4, from `[10.25, 20.5]`, to
  `[123.456789012345, 120.0625]`
- `schema1-rectangle.json`: capture mode `window`, one rectangle, color
  `#1E88E5CC`, stroke width 2.5, rect `[12.5, 8.0, 300.75, 150.25]`
- `schema1-highlight.json`: capture mode `fullscreen`, one highlight, color
  `#FFEB3B66`, rect `[0.0, 0.0, 640.0, 48.5]`
- `schema1-pixelate.json`: two pixelate shapes, `s1` with block size 16 and
  `s2` with block size 8
- `schema1-clipboard.json`: origin `clipboard`, capture mode `null`, tags
  `["Invoice", "日本"]`, note `Rechnung für März ✓`, no shapes
- `schema1-recovered.json`: origin `eidetic`, capture mode `null`, `recovered`
  true, empty tags, note, and shapes
- `malformed/truncated.json`: `schema1-arrow.json` cut inside the `shapes`
  array; `malformed/not-an-object.json` holds `[]`; `malformed/empty.json`
  holds zero bytes

In `tst_SidecarCodec`, read fixtures from `EIDETIC_TEST_SIDECAR_FIXTURES_DIR`.
`reportsEachMissingKey` removes each of the 14 keys from the parsed
`schema1-arrow.json` object in turn. `reportsEachInvalidValue` replaces one
value per row:
- `id`: uppercase digit
- `createdAt`: no `Z`
- `width`: 0, and the string `"1920"`
- `height`: 2.5
- `contentHash`: the prefix `md5:`, and 63 digits
- `origin`: `camera`
- `captureMode`: `scroll`, and `region` with origin `clipboard`
- `recovered`: `"no"`
- `tags`: not an array, and an array holding 5
- `pinned`: 1
- `note`: 5
- `shapes`: not an array, an element that is not an object, and an element
  without `type`
- arrow: without `to`, and `from` with three numbers
- `color`: `#FFF`, and `#GG0000FF`
- `strokeWidth`: 0, and -1
- `rect`: width -5
- `blockSize`: 16.5, and 0
- shape ids: two shapes with id `s1`
- `schema`: the string `"1"`, 0, and -1

Each row states the expected error and `errorField` literally.

### 8. Add the preservation fixtures and the fixture-load test

**Type**: TEST
**Output**: fixtures `schema1-unknown-fields.json` and `schema2-newer.json`; the rest of `tst_SidecarCodec`
**Depends on**: 7
**Positive contract**: the LK-09, LK-10, LK-11 (newer fixture), and LK-14 test functions pass in Debug and Release; `everyFixtureSurvivesRewrite` finds at least eight fixtures and checks each.
**Negative contract**: no literal fixture list in the fixture-load test; no `QJsonValue ==` comparison of preserved values; no codec change unless a test exposes a defect in Task 7's code, in which case the fix is recorded in the completion report.
**Files**: `tests/fixtures/sidecars/schema1-unknown-fields.json`, `tests/fixtures/sidecars/schema2-newer.json`, `tests/core/tst_SidecarCodec.cpp`; `src/core/SidecarCodec.cpp` only for a recorded defect fix.
**Out of scope**: fixtures for schema versions that do not exist; Tranche 3's store tests.
**Verification**: the artifacts named; TC.

Write `schema1-unknown-fields.json` as a valid schema 1 sidecar with these
unknown top-level keys:
- `futureString`: `naïve "quoted" \ text`, with the quotes and backslash escaped
- `futureInteger`: 9007199254740993
- `futureMaxInteger`: 9223372036854775807
- `futureNegative`: -42
- `futureDouble`: 0.1
- `futureBool`: true
- `futureNull`: null
- `futureEmptyObject`: `{}`
- `futureEmptyArray`: `[]`
- `futureNested`: `{"a": [1, {"b": "c"}], "d": 2.5}`

Its shape list holds, in order: an arrow `s1` with the extra member
`futureHeadStyle: "open"`; an unsupported shape
`{"type": "callout", "id": "s2", "anchor": [5, 5], "text": "later"}`; and a
pixelate shape `s3`. Write `schema2-newer.json` with `schema` 2, all
version 1 keys, an unknown key `futureField: {"x": 1}`, and an unsupported
shape type. The preservation tests parse the fixture bytes with
`QJsonDocument` as the "before" object, serialize through the codec, parse the
output as the "after" object, and compare compact bytes per key (K13). In
`everyFixtureSurvivesRewrite`, the test's comment states that the test
enumerates the directory so that fixtures added by later tranches are covered
without a test change.

### 9. Write the platform interfaces and convert the platform target

**Type**: WRITE
**Output**: the five interfaces of K09; `eidetic_platform` as a `STATIC` library; the new link-policy fixture and test
**Depends on**: 3
**Positive contract**: K09 interface declarations and K10 target rules hold; the root project configures with the link policy unchanged; `core_link_policy_rejects_platform_private_widgets` and every existing link-policy test pass; TC passes.
**Negative contract**: no Win32 header or type; no `eidetic_platform` link beyond `Qt6::Core` and `Qt6::Gui`; no link from `eidetic_platform` to `eidetic_core`; no include of a `src/core/` module header other than `HotkeyBinding.h`; `src/platform/win/` unchanged.
**Files**: `src/platform/HotkeyService.h`, `src/platform/HotkeyService.cpp`, `src/platform/ScreenGrabber.h`, `src/platform/ScreenGrabber.cpp`, `src/platform/WindowEnumerator.h`, `src/platform/WindowEnumerator.cpp`, `src/platform/ClipboardWatcher.h`, `src/platform/ClipboardWatcher.cpp`, `src/platform/ShellServices.h`, `src/platform/ShellServices.cpp`, `src/platform/CMakeLists.txt`, `CMakeLists.txt` (comment only), `tests/checks/CMakeLists.txt`, `tests/checks/fixtures/cmake-link/rejects-platform-private-widgets/CMakeLists.txt`, `tests/checks/fixtures/cmake-link/rejects-platform-private-widgets/stub.cpp`.
**Out of scope**: Win32 implementations (Tranches 6, 8, 9, 11, 16, 17); `cmake/EideticLinkPolicy.cmake`; `DesktopGeometry` (Tranche 6); window filtering (Tranche 9).
**Verification**: `ctest --preset windows-msvc-x64-debug -R link_policy` passes all eight link-policy tests; `platform_leak_check.py --root .` exits 0; G6 on CI in Task 12; TC.

Write each interface exactly as K09 declares it, with the responsibility
comment in each header in the PRD module map's words. Convert
`src/platform/CMakeLists.txt` as K10 states. Copy the fixture
`rejects-platform-widgets` to the new directory, change `eidetic_platform` to
`STATIC stub.cpp` with `PUBLIC Qt6::Core Qt6::Gui PRIVATE Qt6::Widgets`, and
register the test in `tests/checks/CMakeLists.txt` with the exact message.
Update the root comment on `EIDETIC_CORE_ONLY`.

### 10. Write the platform fakes and their smoke tests

**Type**: WRITE
**Output**: `eidetic_platform_fake` with the five fakes; `tests/platform/` with five tests
**Depends on**: 9
**Positive contract**: every fake follows K09; each `tst_Fake*` test calls every interface function through an interface reference and checks the recorded result; the LK-18 functions pass; the platform tests are registered for every configuration, including `EIDETIC_CORE_ONLY`.
**Negative contract**: no Win32 code, no domain default, and no behavior beyond K09 in a fake; no platform test registered only on Windows.
**Files**: `src/platform/fake/CMakeLists.txt`, `src/platform/fake/FakeHotkeyService.h`, `src/platform/fake/FakeHotkeyService.cpp`, `src/platform/fake/FakeScreenGrabber.h`, `src/platform/fake/FakeScreenGrabber.cpp`, `src/platform/fake/FakeWindowEnumerator.h`, `src/platform/fake/FakeWindowEnumerator.cpp`, `src/platform/fake/FakeClipboardWatcher.h`, `src/platform/fake/FakeClipboardWatcher.cpp`, `src/platform/fake/FakeShellServices.h`, `src/platform/fake/FakeShellServices.cpp`, `src/CMakeLists.txt`, `tests/CMakeLists.txt`, `tests/platform/CMakeLists.txt`, `tests/platform/tst_FakeHotkeyService.cpp`, `tests/platform/tst_FakeScreenGrabber.cpp`, `tests/platform/tst_FakeWindowEnumerator.cpp`, `tests/platform/tst_FakeClipboardWatcher.cpp`, `tests/platform/tst_FakeShellServices.cpp`.
**Out of scope**: consumers of the fakes (Tranche 3 and later).
**Verification**: the LK-18 artifacts; `tst_FakeHotkeyService::emitsTriggeredThroughInterface` (a `QSignalSpy` on the interface's signal), `tst_FakeClipboardWatcher::deliversChangeFields` (a `QSignalSpy` receives both flags), and `tst_FakeScreenGrabber::returnsConfiguredFrame` (screen and image sizes equal); `ctest -N` lists the five tests; TC.

Write each fake as K09 states; connect signals with the function-pointer form.
`tst_FakeShellServices` uses `QTEST_MAIN` and constructs a `QWindow` for
`makeNonActivating` (K11); the other four use `QTEST_GUILESS_MAIN`. Add
`add_subdirectory(platform/fake)` to `src/CMakeLists.txt` and
`add_subdirectory(platform)` to `tests/CMakeLists.txt` outside every platform
condition.

### 11. Verify the tranche locally and run the red-state probes

**Type**: TEST
**Output**: the local evidence for the completion report; the `README.md` description paragraph updated
**Depends on**: 1 to 10
**Positive contract**: TC passes in a fresh copy of the working tree (excluding `build`, `.venv`, and `.git`), built in a new PowerShell session that follows `README.md`; probes P1 to P11 each fail their named test and pass after restoration; the inspections below return the stated results; `README.md` says what the build now contains.
**Negative contract**: no probe change survives (each restored file's SHA-256 equals its value before the probe); no gate is weakened; no README text beyond the description paragraph changes.
**Files**: `README.md` (description paragraph only); temporary probe edits, all restored.
**Out of scope**: CI (Task 12); any design change (stop and report instead).
**Verification**: the records listed below, written to the completion report.

Run and record:
1. TC in the fresh copy, and its `ctest -N` list (LK-20).
2. P1 to P11 from "Failure-oriented verification", each with the failing
   output line and the restored SHA-256.
3. `git grep -n -E "settings\.ini|index\.sqlite|layout-version|cache/thumbnails" -- src`:
   only `src/core/DataRoot.cpp` (LK-03).
4. `git grep -n -F ".value(" -- src/core/Settings.cpp`: exactly one line, in
   the read helper (LK-05).
5. `git grep -n -E "QJsonDocument|QFile|QSaveFile" -- src`: only
   `QJsonDocument` lines in `src/core/SidecarCodec.cpp` (LK-13), and, after
   A01, `QFile` and `QSaveFile` lines in `src/core/Settings.cpp`.
6. The migration dispatch's `switch` in `SidecarCodec.cpp`: the single label
   `case 1:` (LK-12).
7. `git grep -n -E "HWND|UINT|DWORD|windows\.h|Q_OS_WIN" -- src/core src/platform tests/core tests/platform`:
   no match (LK-17).
8. The SHA-256 values and `git diff a03374c -- STYLE-vocabulary.md STYLE-cpp.md`
   (LK-19).

Replace the `README.md` sentence "This version contains the build system, the
continuous-integration (CI) gates, the core target `eidetic_core` with one
function, and a placeholder executable." with one that names the build system,
the CI gates, the core target `eidetic_core` with the domain types, data
location, settings, and sidecar codec, the platform interfaces with test
fakes, and the placeholder executable. Keep the next sentence ("It has no
user-facing feature yet.").

### 12. Run CI on the feature branch (project owner)

**Type**: CONFIG
**Output**: a pull request from `feature/tranche-02-core-domain-types` to `main` with eight green required checks
**Depends on**: 11
**Positive contract**: the project owner commits the tranche with a `STYLE-git.md` message, pushes the branch, and opens the pull request; the CI run shows G1 to G8 green; the `G6 core-macos` log lists the seven new core tests and the five platform tests as passed on `macos-15`.
**Negative contract**: no agent runs a mutating git or `gh` command; no check is made non-required; no gate change is pushed to make CI pass.
**Files**: none for the agent.
**Out of scope**: merging (the owner merges after accepting the completion report).
**Verification**: the agent runs read-only `gh pr checks <number> --repo brendenalkire/eidetic`, `gh run view <run-id> --repo brendenalkire/eidetic`, and `gh run view <run-id> --repo brendenalkire/eidetic --log --job <core-macos-job-id>`, and records the run identifier and the G6 test lines.

The agent gives the owner the exact commands: `git add -A`, a commit message
such as "Add core domain types, settings, data location, and sidecar codec",
`git push -u origin feature/tranche-02-core-domain-types`, and
`gh pr create --base main --head feature/tranche-02-core-domain-types`. If a
job fails, the agent diagnoses it from the logs, changes only files in this
tranche's scope in the working tree, reruns TC, and gives the owner the change
to commit. A failure that needs a change outside scope is a stop condition.

### 13. Write the tranche completion report

**Type**: WRITE
**Output**: `.workflow-docs/202612112308_eidetic-windows-v1/03-02_tranche-02--completion-report-1.md`
**Depends on**: 12
**Positive contract**: the report follows the Tranche 1 completion report's structure. It gives the result and artifact of each of LK-01 to LK-21, the conclusion of each upstream primary source (confirming or correcting this file), the probe and inspection records of Task 11, the CI run of Task 12, every addition or deviation beyond this file with its reason, residual risks, and the command log. It also lists the identifiers this tranche added (types, functions, logging category names, fixture names) for the project owner's review.
**Negative contract**: no claim without its artifact; no lock item marked closed whose artifact is pending; no edit to this tasking file, the PRD, or the tranche plan.
**Files**: the completion report and its command-log file beside it.
**Out of scope**: Tranche 3 tasking.
**Verification**: a reviewer can trace each lock item to a test name, command output, or CI log line in the report.

Write the report with `workflow-status: Proposed`, the same front-matter
fields as this file plus `workflow-tasking`, and the agent's own thread
identifier. State that no manual matrix row was executed, because Tranche 2
touches none (M-PORT-1 belongs to Tranche 19).
