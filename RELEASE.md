# Print Player 0.1.1

## SDK 1.46 · 15 December 2026

Print Player passed the OP-XY hardware retest in a combined build with Mic Trigger. K1 opened MicTriggs from Mod, and Print Player continued to work. This update records that result and refreshes the documentation in the source ZIP. The extension and SDK integration code are unchanged. The standalone package still needs its own hardware test.

## Earlier dev11 release

Packaging update restoring the established Mac build folder, `~/Developer/projects/Print-Player/runs/player-*/package`. This release targets OP-XY OS 1.2.1, promoting the device-tested dev11 implementation.

- Freeze a complete pass across up to eight instrument tracks and audition any selection.
- Snap the first onset to a sixteenth and rotate the whole take while preserving the groove.
- Publish ordinary pattern copies with the source player bypassed, and undo the last eligible print.

In the earlier release, the production capture, panel, audition, writer and encoder sources were byte-identical to dev11. That bundle replaced the development runner's private build prerequisites with a pinned Open-XY checkout and two SDK integration patches. The GIFs are host renders of the production UI using example notes.

The earlier device pass covered dev11 on the full development collection. That public bundle passed patch application, extension selection and host regressions. For a separate standalone test, verify a two-track capture, K2 wrap, M3 release, M4 print, undo and reopening Player/Arp on the new firmware.

[Illustrated manual](docs/Print-Player-Manual.pdf) · [SDK integration and compatibility](docs/BUILDING.md)
