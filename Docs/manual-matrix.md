# Manual verification matrix

This document lists every manual verification row named in the primary-goal
lock of the PRD (`.workflow-docs/202612112308_eidetic-windows-v1/01_prd.md`).
Each row checks an operating-system integration that automated tests cannot
check on a CI runner. The executing tranche runs the row and records the result
here and in its completion report.

No row has been executed yet. Tranche 1 creates this document; the contracts
that the rows check do not exist until the executing tranches build them.

## Reference hardware

Not yet named; required before Tranches 6, 7, and 10 (PRD open question OQ4).

## How to record a result

1. Run the row on the hardware that the row's preconditions require. Use the
   reference hardware when the row names it.
2. Read the Windows build number with `winver` (for example `10.0.26100.4652`).
3. In the row's results table, replace the line "Not yet executed" with one
   line, or add one line for each further run:
   - Hardware: the machine name from "Reference hardware", or the processor,
     graphics adapter, and monitor layout of the machine used.
   - Windows build: the number from step 2.
   - Date: the date of the run, in the form `YYYY-MM-DD`.
   - Result: `Pass` or `Fail`, followed by the observed behavior when the
     result is `Fail`.
   - Tranche: the number of the executing tranche.
4. Copy the same lines into the tranche completion report.

A failed row keeps its line. A later run adds a new line below it.

## M-HK-1

- **Lock item:** L01 (hotkey enters region selection directly).
- **Executing tranche:** 8.
- **Preconditions:** Eidetic runs with the default hotkey `Shift+F11`
  registered. The gallery is closed to the tray. A text editor is open and
  focused.
- **Steps:**
  1. Confirm that no Eidetic window is visible and that the text editor has
     keyboard focus.
  2. Press `Shift+F11`.
  3. Observe every monitor.
  4. Press `Esc`.
- **Expected result:** only the overlay appears, on every monitor, in region
  capture mode. No gallery, tray menu, or other Eidetic window appears.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-HK-2

- **Lock item:** L02 (hotkey conflict is surfaced, not silent).
- **Executing tranche:** 8.
- **Preconditions:** Eidetic is not running. A separate process holds the
  hotkey `Shift+F11` through `RegisterHotKey`, for example the hotkey helper
  under `tests/helpers/` that Tranche 8 builds.
- **Steps:**
  1. Start the process that holds `Shift+F11`.
  2. Start Eidetic.
  3. Observe the messages that Eidetic shows.
  4. Follow the offered path to choose another hotkey.
- **Expected result:** Eidetic shows a visible message that `Shift+F11` is
  unavailable, with a path to rebind it. The rebind path opens the hotkey
  dialog, and the new hotkey works.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-OV-1

- **Lock item:** L03 (overlay shows a frozen frame).
- **Executing tranche:** 7.
- **Preconditions:** a window with continuous animation is visible, for example
  a playing video. A context menu that fades out when it closes is open. The
  capture is triggered from a trigger surface that does not close the menu.
- **Steps:**
  1. Start the animation and open the context menu.
  2. Trigger a capture.
  3. Drag a selection that covers the menu and part of the animation.
  4. Hold the selection for five seconds, then release it.
  5. Open the resulting PNG.
- **Expected result:** the overlay shows the frozen frame: the menu stays
  visible and the animation does not move under the selection. The PNG pixels
  equal what the overlay displayed inside the selection.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-DPI-1

- **Lock item:** L04 (mixed-DPI and negative-coordinate monitors map exactly).
- **Executing tranche:** 7.
- **Preconditions:** the primary monitor runs at 100% scaling. A test image with
  single-pixel markers at known physical-pixel positions is displayed at 1:1
  physical pixels on that monitor.
- **Steps:**
  1. Trigger a capture in region capture mode.
  2. Select a region of 200 by 100 physical pixels whose corners lie on the
     markers.
  3. Open the resulting PNG and read its dimensions and marker positions.
- **Expected result:** the PNG measures 200 by 100 pixels and holds exactly the
  selected physical pixels. It is not shifted, scaled, cropped, or partly black.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-DPI-2

- **Lock item:** L04 (mixed-DPI and negative-coordinate monitors map exactly).
- **Executing tranche:** 7.
- **Preconditions:** a second monitor runs at 150% scaling and is placed left of
  the primary monitor, so that its virtual-desktop X coordinates are negative.
  The marker test image from M-DPI-1 is displayed at 1:1 physical pixels on the
  second monitor.
- **Steps:**
  1. Trigger a capture in region capture mode.
  2. Select a region of 200 by 100 physical pixels on the second monitor whose
     corners lie on the markers.
  3. Open the resulting PNG and read its dimensions and marker positions.
- **Expected result:** the PNG measures 200 by 100 pixels and holds exactly the
  selected physical pixels. It is not shifted, scaled, cropped, or partly black.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-DPI-3

- **Lock item:** L04 (mixed-DPI and negative-coordinate monitors map exactly).
- **Executing tranche:** 7.
- **Preconditions:** a third monitor runs at 200% scaling and is placed above
  the primary monitor, so that its virtual-desktop Y coordinates are negative.
  The marker test image from M-DPI-1 is displayed at 1:1 physical pixels on the
  third monitor.
- **Steps:**
  1. Trigger a capture in region capture mode.
  2. Select a region of 200 by 100 physical pixels on the third monitor whose
     corners lie on the markers.
  3. Open the resulting PNG and read its dimensions and marker positions.
- **Expected result:** the PNG measures 200 by 100 pixels and holds exactly the
  selected physical pixels. It is not shifted, scaled, cropped, or partly black.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-WIN-1

- **Lock item:** L05 (window mode uses visible frame bounds).
- **Executing tranche:** 9.
- **Preconditions:** a standard Windows 11 application window, for example File
  Explorer, is open in front of a desktop background of one uniform color that
  contrasts with the window frame.
- **Steps:**
  1. Set the monitor scaling to 100%.
  2. Trigger a capture in window capture mode and click the application window.
  3. Open the resulting PNG and inspect its left, right, and bottom edges.
  4. Set the monitor scaling to 150% and repeat steps 2 and 3.
- **Expected result:** at both scaling factors, the PNG ends at the visible
  window frame. No strip of the desktop background appears on the left, right,
  or bottom edge.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-FS-1

- **Lock item:** L06 (fullscreen mode captures the monitor under the cursor).
- **Executing tranche:** 7.
- **Preconditions:** at least two monitors are connected, with different
  resolutions or contents.
- **Steps:**
  1. Move the cursor to a secondary monitor.
  2. Trigger a capture in fullscreen capture mode and click.
  3. Open the resulting PNG and compare it with the secondary monitor.
- **Expected result:** the PNG is the secondary monitor only, at that monitor's
  physical resolution. It is neither the primary monitor nor the whole virtual
  desktop.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-1

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** the clipboard holds a capture published by
  `ClipboardPublisher`. The capture shows opaque blocks of pure red, green,
  blue, white, and black, so that a black, transparent, or wrongly colored
  paste is visible. Chrome is open on a page with a field that accepts pasted
  images.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the field in Chrome and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-2

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Edge open on a page with a field that
  accepts pasted images.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the field in Edge and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-3

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Firefox open on a page with a field
  that accepts pasted images.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the field in Firefox and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-4

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with the Slack desktop application open on
  a message field.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the Slack message field and press `Ctrl+V`.
  3. Compare the attached image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-5

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Teams open on a chat message field.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the Teams message field and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-6

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Discord open on a message field.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the Discord message field and press `Ctrl+V`.
  3. Compare the attached image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-7

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with an empty Word document open.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the Word document and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-8

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with a new Outlook mail message open.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the message body in Outlook and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-9

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with an empty PowerPoint slide open.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the PowerPoint slide and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-10

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Paint open on a new image.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. Click the Paint canvas and press `Ctrl+V`.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-11

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with Paint.NET open.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. In Paint.NET, choose "Paste into new image" (`Ctrl+Alt+V`).
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-CB-12

- **Lock item:** L15 (clipboard payload pastes correctly across common
  applications).
- **Executing tranche:** 5.
- **Preconditions:** as in M-CB-1, with GIMP open.
- **Steps:**
  1. Publish the capture to the clipboard.
  2. In GIMP, choose Edit, Paste as, New Image.
  3. Compare the pasted image with the capture.
- **Expected result:** the pasted image matches the capture in size and
  colors. It is not black, transparent, or wrongly colored.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-ING-1

- **Lock item:** L18 (ingest files other applications' images when enabled).
- **Executing tranche:** 16.
- **Preconditions:** Eidetic runs with ingest enabled. The gallery is open.
- **Steps:**
  1. Press `Win+Shift+S` to open Snipping Tool and select a region.
  2. Observe the gallery.
  3. In a web browser, right-click an image and choose "Copy image".
  4. Observe the gallery.
  5. Open the sidecar of each new capture.
- **Expected result:** after step 1 and after step 3, a new capture appears at
  the top of the gallery. The sidecar of each new capture holds the origin
  `clipboard`.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-DEL-1

- **Lock item:** L23 (single delete goes to the Recycle Bin).
- **Executing tranche:** 11.
- **Preconditions:** history holds at least one unpinned capture. The gallery
  is open.
- **Steps:**
  1. Note the capture ID of one capture.
  2. Delete that capture from the gallery.
  3. Open the Recycle Bin.
- **Expected result:** Eidetic asks for no confirmation. The capture's PNG and
  sidecar, named with its capture ID, are in the Recycle Bin, and the capture
  no longer appears in the gallery.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-FOC-1

- **Lock items:** L26 (no focus theft after capture) and L37 (post-capture
  preview opens edit mode).
- **Executing tranche:** 15.
- **Preconditions:** Eidetic runs with the preview enabled. A text editor is
  open and focused.
- **Steps:**
  1. Trigger a capture and complete a selection.
  2. Press `Ctrl+V` immediately, while the preview is visible.
  3. Observe the text editor and the preview.
- **Expected result:** the capture is pasted into the text editor, which kept
  keyboard focus. The preview appears without becoming the active window.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-NET-1

- **Lock item:** L30 (the update check is the only network request).
- **Executing tranche:** 18.
- **Preconditions:** a network monitor that records every connection of the
  Eidetic process, for example Wireshark or a per-process firewall log, is
  running.
- **Steps:**
  1. Turn the update check on and run Eidetic for 24 hours while capturing,
     browsing history, and using the viewer.
  2. List every network request that the Eidetic process made.
  3. Turn the update check off and run Eidetic for another 24 hours.
  4. List every network request that the Eidetic process made in that period.
- **Expected result:** with the update check on, the only requests go to the
  GitHub Releases API "latest release" endpoint, at most once per 24 hours.
  With the update check off, no request occurs.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-PORT-1

- **Lock item:** L31 (data location is honored for installed and portable
  builds).
- **Executing tranche:** 19.
- **Preconditions:** the portable build, with the marker file
  `eidetic.portable`, is unpacked on a removable drive. A file-system monitor,
  for example Process Monitor, records file writes by the Eidetic process.
- **Steps:**
  1. Start the file-system monitor.
  2. Start the portable build from the removable drive.
  3. Take a capture, change a setting, and quit.
  4. List every file the Eidetic process created or wrote.
- **Expected result:** every settings and history file is written under the
  `data` directory beside the executable. No file is written to
  `%LOCALAPPDATA%\Eidetic` or `%APPDATA%`.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-PKG-1

- **Lock item:** L34 (distribution artifacts and channels exist).
- **Executing tranche:** 19.
- **Preconditions:** the Inno Setup installer of the release candidate. A
  standard Windows user account without administrator rights.
- **Steps:**
  1. Run the installer from the standard user account.
  2. Start Eidetic and take a capture.
  3. Uninstall Eidetic without selecting the data-removal option.
  4. Install again, then uninstall with the data-removal option selected.
- **Expected result:** installation completes per user without an
  administrator prompt, and Eidetic starts. After step 3, the data root
  `%LOCALAPPDATA%\Eidetic` and its captures remain (R15). After step 4, the
  data root is removed.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-PKG-2

- **Lock item:** L34 (distribution artifacts and channels exist).
- **Executing tranche:** 21.
- **Preconditions:** the Eidetic winget manifest is published.
- **Steps:**
  1. Run `winget install` with the Eidetic package identifier.
  2. Start Eidetic.
  3. Run `winget uninstall` with the same identifier.
- **Expected result:** winget finds, installs, and uninstalls the package.
  Eidetic starts after installation.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-PKG-3

- **Lock item:** L34 (distribution artifacts and channels exist).
- **Executing tranche:** 21.
- **Preconditions:** the Eidetic Scoop manifest is published, and Scoop is
  installed.
- **Steps:**
  1. Run `scoop install` with the Eidetic manifest name.
  2. Start Eidetic.
  3. Run `scoop uninstall` with the same name.
- **Expected result:** Scoop finds, installs, and uninstalls the package.
  Eidetic starts after installation.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |

## M-PKG-4

- **Lock item:** L34 (distribution artifacts and channels exist).
- **Executing tranche:** 21.
- **Preconditions:** the Eidetic Chocolatey package is published, and
  Chocolatey is installed.
- **Steps:**
  1. Run `choco install` with the Eidetic package identifier.
  2. Start Eidetic.
  3. Run `choco uninstall` with the same identifier.
- **Expected result:** Chocolatey finds, installs, and uninstalls the package.
  Eidetic starts after installation.

| Hardware | Windows build | Date | Result | Tranche |
| --- | --- | --- | --- | --- |
| Not yet executed | | | | |
