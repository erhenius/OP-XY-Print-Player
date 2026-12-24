# Print Player for OP-XY

**The current R31 version is built into [Morph](https://github.com/erhenius/OP-XY-MORPH).** Morph, Hocket, Print Player and Mic Triggers run as **one SDK 2 controller on AUX 4**. Build Morph once from the linked repository. Leave this standalone project out of the R31 build.

[Build Morph R31](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/INSTALLATION.md) · [Print Player controls](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/QUICK_REFERENCE.md#4-print-player) · [Illustrated guide · pp. 24–31](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/Morph-Quick-Reference.pdf) · [R31 code](https://github.com/erhenius/OP-XY-MORPH/blob/main/sdk2/morphcapture/platform/liminal_notes/pp_writer.hpp)

## Play Print Player in Morph

Keep a phrase after it happens. Print Player captures the resulting notes across all eight instrument tracks. Choose the parts you want and turn them into editable pattern copies.

**Open it** · With recording off, play one complete pass. The default is two bars. On an instrument track, hold **Tempo for one second**. Print Player selects the last complete pass when you press the key. A short tap keeps the normal Tempo action.

<img src="https://raw.githubusercontent.com/erhenius/OP-XY-MORPH/main/docs/r31/print.gif" width="480" alt="Print Player settings, scope and audition screens">

| Main page | What it does |
| --- | --- |
| **M1 or turn K1** | Select Current, All or Selected. In Selected, tap T1–T8 to change the lit tracks. |
| **M2** | Open Settings. M1 toggles capture. M2 and M3 shorten or lengthen the pass from 1/4 to 16 bars. M4 goes back. Play another complete pass after a change. |
| **Turn K2** | Align the first selected attack to a sixteenth, then shift the whole passage in sixteenths. Press K2 for the original Raw timing. |
| **M3** | Audition or stop. Listen at the join and check the first note. |
| **M4** | Print the selected tracks into new pattern copies. The original patterns remain available. |
| **Shift + M2** | Undo the last print on the main page. Reopen with Tempo before editing the copies or changing scenes. |

**Keep a delayed answer.** If T1 sends a phrase to T2, select both before turning K2. The same offset moves both tracks and keeps the delay between them. Press M3 to check it. Hold Tempo again to leave without writing.

<img src="https://raw.githubusercontent.com/erhenius/OP-XY-MORPH/main/docs/r31/print-settings.png" width="380" alt="Capture enabled for a two-bar pass"> <img src="https://raw.githubusercontent.com/erhenius/OP-XY-MORPH/main/docs/r31/audition.png" width="380" alt="Audition running with M3 showing Stop">

**After printing**, the copies bypass the generator and retain its settings. Printed notes skip repeat processing by Hocket. Live keys still work through Hocket. A print stores notes and timing. Use AUX M1 with Record + K4 to record a Morph sweep separately.

Check that each selected track has a free pattern slot. If a long or dense pass exceeds the format, shorten the capture window and play a fresh pass.

*Screens and animation from the [R31 controller renderer](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/PROVENANCE.md).*

---

## Standalone SDK 2 development

This repository preserves the independent Print Player project. Its host tests cover a different implementation from the [integrated R31 controller](https://github.com/erhenius/OP-XY-MORPH/tree/main/sdk2/morphcapture).

[Open-XY SDK 2 · 387f6132](https://github.com/etcetc000/open-xy/commit/387f61321ff725949a370529003f1bffd57339d8) · [SDK 1.46 source](https://github.com/erhenius/OP-XY-Print-Player/tree/ddbe0c6e9c6daf862848ccf486049dae3ea9288a)

The host test covers note-grid alignment. Live capture, audition and writing notes into a pattern require the matching device integration. The check uses only the companion headers in a temporary SDK copy. The existing standalone firmware package stays on SDK 1.46.

With the pinned SDK in a sibling folder named `open-xy`, run this check from the repository root.

```sh
python3.12 -IB tools/check_sdk2.py ../open-xy
```

## Earlier standalone releases · SDK 1.x

The controls, package links and hardware results below apply to the standalone releases. For the current four tools, use the [Morph R31 guide](https://github.com/erhenius/OP-XY-MORPH/blob/main/docs/QUICK_REFERENCE.md).

<details>
<summary>Show standalone installation, manuals and controls</summary>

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

</details>
