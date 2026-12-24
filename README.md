# Print Player for OP-XY

## SDK 2 development on main

[Open-XY SDK 2 · 387f6132](https://github.com/etcetc000/open-xy/commit/387f61321ff725949a370529003f1bffd57339d8) · [SDK 1.46 source](https://github.com/erhenius/OP-XY-Print-Player/tree/ddbe0c6e9c6daf862848ccf486049dae3ea9288a)

The host test covers note-grid alignment. Live capture, audition and writing notes into a pattern require the matching device integration. The check uses only the companion headers in a temporary SDK copy. The existing standalone firmware package stays on SDK 1.46.

This repository tracks Print Player as an independent extension. Morph R31 integrates its capture, audition and pattern writing under a long press of Tempo. [R31 controls](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/QUICK_REFERENCE.md#4-print-player) · [Build Morph with this feature](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/INSTALLATION.md#build-a-local-reference-package).

With the pinned SDK in a sibling folder named `open-xy`, run this check from the repository root.

```sh
python3.12 -IB tools/check_sdk2.py ../open-xy
```

Turn a moving player phrase into editable pattern notes. Let an arpeggio or a multi-track handoff run, hold **TEMPO** to freeze a complete pass, and audition it. Print Player writes the timing and velocity you heard into new instrument patterns. The original patterns remain available.

![K2 aligns the first hit of a two-track groove and moves its delayed answer across the loop boundary.](docs/print-player-shift.gif)

*Rendered with the Print Player panel code and an illustrative T3/T4 take. T4 plays seventeen capture ticks after T3 throughout the shift.*

**[Illustrated manual (PDF)](docs/Print-Player-Manual.pdf)** · **[Release notes](RELEASE.md)** · **[Build and verification](docs/BUILDING.md)**

**Earlier SDK 1.42 collection.** The Open-XY 0.0.8 collection for OP-XY OS 1.2.1 includes Print Player through the `pp_probe.cpp` platform integration. A fresh build reproduced the baseline firmware digest. For a standalone build, use this repository’s documented SDK requirements. [Collection build and verification](https://github.com/erhenius/OP-XY-Mic-Trigger/blob/c6eddfa88a5ca1095d13f3c20a773ff55aa68e36/docs/BUILDING.md#sdk-142-collection-build)

## Legacy SDK 1.46 source

**[Download the SDK 1.46 source ZIP](https://github.com/erhenius/OP-XY-Print-Player/raw/ddbe0c6e9c6daf862848ccf486049dae3ea9288a/release/Print-Player-0.1.1-SDK1.46.zip)** · [Open-XY v0.0.8.5](https://github.com/etcetc000/open-xy/tree/v0.0.8.5) · OP-XY OS 1.2.1

**OP-XY hardware pass · 15 December 2026.** Print Player continued to work after the shared encoder registration was restored for Mic Trigger in the combined SDK 1.46 build.

The standalone source package passed the host checks and a reproducible Linux Blackfin development build. A separate device test of the standalone package is still pending. Supply your own stock OS for the build.

Print Player now checks a BLAKE2s-256 fingerprint of each pattern before publishing changes or undoing a print. This frees about 335 KiB of static storage. Check operation timing on the instrument.

Use the [build guide](docs/BUILDING.md) to prepare the standalone extension. Capture, editing, paired key releases, undo, playback, service selection and source compilation passed the host checks.

## Your first print

1. On an instrument track, play a pattern with Record off. Let one complete pass finish. The default is two bars.
2. Hold **TEMPO** for one second. The panel freezes the last complete pass available when you first pressed the key. You can also open the panel before playback to change settings.
3. Choose **Current**, **All**, or **Selected** with **K1** or **M1**. In Selected, numbered track keys toggle the destinations to include.
4. Press **M3** to hear the frozen take. Turn **K2** if you want its first note on a sixteenth, then press **M4** to print. The new patterns become active in the current scene with their players switched off.
5. To undo the last print, reopen Print Player and press **Shift + M2**. Undo is available while the new copies are unedited and unused by another scene.

## Timing by ear

K2 uses the earliest sounding onset across the selected tracks. Its first detent brings an off-grid onset to the nearest sixteenth. An onset exactly halfway moves in the direction you turn. Once aligned, every detent moves the phrase one sixteenth. Notes wrap in either direction and keep their gate lengths, velocities, and spacing. A held note can cross the loop boundary. Click K2 to restore the captured timing. Each fresh opening starts at **RAW**.

![Panel tour showing Current, All, Selected and the global capture settings.](docs/print-player-controls.gif)

## Capture settings

Press **M2** for Settings. Turn **K1** or press **M1** to toggle capture. Turn **K2** or use **M2/M3** to choose a shorter or longer pass. Press **M4** to return. The setting is shared by the eight instrument tracks. After changing it, play a full new pass and reopen the panel.

Pass lengths range from ¼ to 16 bars. A printed copy holds up to **120 notes and 128 local steps**. At the normal track rate an eight-bar pass fits the step limit. A sixteen-bar pass can fit at half rate. The writer also checks for a free pattern slot, the original source and scene, and representable timing. If a selected track fails a check, the group stays as it was.

## Install from source

This release targets **OP-XY OS 1.2.1**. Import **Print-Player-0.1.1-SDK1.46.zip** as an extension source in TE Builder, select Print Player for your XY and build with the compatible SDK and your own stock OS image. The bundle includes the SDK integration. For an independent build on macOS, run **Verify-public-build.command** from this repository or follow the [build guide](docs/BUILDING.md). Use your usual device workflow after a verified build.

The dev11 implementation passed on the OP-XY. The public SDK packaging has separate verification status in the [release notes](RELEASE.md).
