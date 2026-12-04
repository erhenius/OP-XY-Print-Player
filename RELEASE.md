# Print Player 0.1.1

Packaging update restoring the established Mac build folder, `~/Developer/projects/Print-Player/runs/player-*/package`. This release targets OP-XY OS 1.2.1, promoting the device-tested dev11 implementation.

- Freeze a complete pass across up to eight instrument tracks and audition any selection.
- Snap the first onset to a sixteenth and rotate the whole take while preserving the groove.
- Publish ordinary pattern copies with the source player bypassed, and undo the last eligible print.

The production capture, panel, audition, writer and encoder sources are byte-identical to dev11. The public bundle replaces the development runner's private build prerequisites with a pinned Open-XY checkout and two SDK integration patches. The GIFs are host renders of the production UI using example notes.

The device pass covers dev11 on the full development collection. The public bundle passed patch application, extension selection and host regressions. A fresh Blackfin firmware build, TE Builder import on the release Mac, and an on-device check of the public package remain to be confirmed. Verify a two-track capture, K2 wrap, M3 release, M4 print, undo and reopening Player/Arp on the new firmware.

[Illustrated manual](docs/Print-Player-Manual.pdf) · [SDK integration and compatibility](docs/BUILDING.md)
