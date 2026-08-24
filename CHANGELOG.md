# Changelog

This file documents user-visible changes included in GCMM-EX DOL releases.

GCMM-EX is a GameCube memory-card manager with complete memory-card
management and a modern workflow for GameCube and Wii.

## Unreleased

### Fixed

- Restore browsing can enter nested folders below `MCBACKUP` without allowing
  path traversal.
- GCI backup filenames replace path and FAT-reserved characters from untrusted
  save metadata instead of interpreting them as directories.
- Multi-block GCS restores derive the payload block count from the file size,
  matching the existing preview validation.
- RAW transfers now honor asynchronous read, erase, write, verification, and
  sync failures.
- RAW Flash ID decoding no longer mutates the loaded image header.
- Marked card-to-card copies verify each destination payload before reporting
  success.
- F-Zero GX and Phantasy Star Online saves validate required payload size and
  destination serial before an existing destination save can be deleted.
- Save overwrite stops on memory-card directory read errors instead of looping
  on stale directory data.
- RAW, GCP, and MCI restore headers now require a valid checksum and capacity
  field before destructive confirmation.
- GameCube `autoexec.dol` handoff validates every section range, load address,
  entry point, and ARAM span before reading or transferring the image.

### Changed

- Refreshed Wii-in-Dolphin documentation screenshots for the current home,
  save-management, and RAW-progress screens.
- Exit confirmation no longer renders an empty detail panel.

## [v1.0.1]

### Fixed

- Home-screen footer no longer reads **Start Start**: the START button chip is
  now followed by the **Help** label, matching the help text everywhere else.
- Save-banner previews that cross a physical memory-card sector now read every
  sector in range, preventing stale data from corrupting selected-save artwork.
- SD Gecko and GC2SD adapters are no longer probed as memory cards when the
  home screen opens, preventing a `CARD_ERROR_WRONGDEVICE` startup error.
- Error handling in `__card_txhandler`: `EXI_Deselect`/`EXI_Unlock` failures now
  set the error mask correctly, so `CARD_ERROR_NOCARD` is reported properly
  instead of being silently ignored.
- `SDSaveMCImage` could spin forever when the written GCI could not be reopened
  for verification; the retry limit now also applies on that path.
- `ARAMPut` (GameCube) read and transferred past the source buffer for small
  misaligned sections; the misaligned prefix is now capped to the transfer
  length.
- Storage folder names containing path separators or `..` could escape the
  backup directory during path construction.
- Storage drivers left started on some "no device" and mount-failure paths in
  `initFAT` and `detect_devices`; drivers are now shut down on those paths.
- `format_transfer_size` showed an incorrect decimal digit for the MB value;
  the fractional part is now computed correctly.
- Save banners with translucent pixels (most native GameCube banners) showed
  scrambled colors: the preview blended alpha against a fake gradient that
  varied per tile. The banner/icon decoder now extracts the true RGB5A3 color
  instead, removing the corruption.

### Security

- Rewrote `storage_entry_name_is_safe`/`storage_folder_is_safe` to reject `.`,
  `..`, `/`, and `\` in file and folder names used to build storage paths.

### Changed

- Split save-manager actions into dedicated selected-save and marked-save
  menus, reducing clutter and stating why unavailable actions are disabled.
- Added marked backup selection to restore flow, with distinct actions for
  chosen GCI, GCS, or SAV files and every backup in the folder.
- Reorganized the About screen around transfer safety, supported formats,
  hardware, storage, and project credits.
- Clarified that the home-screen backup restore flow uses GCI save files.
- Moved the software version into dedicated header space, separate from each
  screen title.
- Reorganized the home menu into task groups with visible separators and
  aligned section labels, so saves, card operations, and app actions are not
  mixed together.
- Removed the duplicated **Mounted storage backups** source from **Manage
  saves**: restoring a backup now lives only under **Restore from backup** at
  the home menu.
- Moved **Storage devices** out of **Settings & Info** into **Device &
  storage details**, which now groups a **Storage status** readout and a
  **Change storage device** selector under one home action.
- Restore-from-backup now marks the **X** button as **Restore all**: pressing
  it restores every GCI, GCS, and SAV in the current folder to one selected
  memory card with batch progress and a per-file result count. Open remains
  available to restore a single save.
- Replaced the **Settings & Info** submenu with a direct **About** entry on
  the home menu; controls and help remain available everywhere through
  **START**.
- Removed the **Help** screens and the persistent **START Help** footer chip
  across the entire UI; **START** no longer opens a help screen.
- Reworked the home menu to remove hidden functionality: full-card RAW
  backup/restore and formatting are now first-class home actions instead of
  living under **Others → Advanced options**.
- Replaced the large home-screen status card with a dedicated **Device &
  storage details** screen, keeping the home menu free of truncated status
  text.
- Renamed **Others** to **Settings & Info** (storage selection, controls, and
  About) and removed the **Advanced options** submenu.

## [v1.0.0 (alpha)]

### Added

- Task-oriented home, settings, memory-card selection, save details, and
  contextual save actions.
- Guided full-card and single-save GCI backup, card-to-card copy, move, batch
  deletion, and GCI/GCS/SAV restore flows with progress and results.
- exFAT support for Wii SD, Wii USB, SD Gecko, SD2SP2, and GC Loader through
  libdvm.

### Changed

- Renamed the application to GCMM-EX and credited Alex Ishida as author while
  preserving GCMM technical attribution and historical credits.
- Replaced the legacy interface with a new navigation model, visual design,
  and task-oriented workflow.
- Standardized controls across GameCube controllers, Wii Remotes, and Classic
  Controllers.
- Added selected-save banner previews and a compact single-row controller
  footer to the save manager.
- Consolidated action confirmations into one review screen while preserving
  operation details and destructive-action warnings.
- Moved Exit to the home menu and removed it from Advanced options.
- Refined information and credits screens for TV readability.
- Improved FreeType glyph blending for smoother small UI text.
- Replaced libfat with Extrems' libdvm and changed mounting to probe partition
  tables and select a supported filesystem.

### Fixed

- Full-card RAW transfer progress now advances with completed card blocks.
- Operations started without mounted storage now open the device chooser and
  provide a retry path after mount failures.
- Restore-list banner previews now follow the highlighted backup.
- Cleared the device path during unmounting, preventing stale drive names after
  using the device selector.
