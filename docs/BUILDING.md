# Build and verify Print Player

> For current development, use the [SDK 2 checks on main](../README.md). The packaging and device instructions below refer to earlier releases. For the 1.46 build, start from the [matching source](https://github.com/erhenius/OP-XY-Print-Player/tree/ddbe0c6e9c6daf862848ccf486049dae3ea9288a).

This candidate uses SDK 1.46 at `2c4c7f426c7e9ca7e0c123f6551c1a3f0d4053ae`. The official SDK supports extension-only collections. The manifest now pins only the Print Player service patch.

On an Apple silicon Mac with Python 3.12 and the Xcode Command Line Tools installed, double-click **Verify-public-build.command** in the source folder. Select your stock OS 1.2.1 image when prompted. The launcher creates a fresh run in `~/Developer/projects/Print-Player/runs/player-*/` with the SDK in `sdk/` and the verified output in `package/`. It fetches the pinned public SDK, applies the integration and runs the host checks. It uses an installed matching TE Builder toolchain or the SDK’s reviewed download. The SDK builds and independently reconstructs the candidate. A successful run reveals its package in Finder.

### Run the checks separately

From the repository root, clone the SDK alongside the source and check out the pinned commit. Use a fresh checkout for each patch application.

```sh
git clone https://github.com/etcetc000/open-xy.git ../open-xy-print
git -C ../open-xy-print checkout --detach 2c4c7f426c7e9ca7e0c123f6551c1a3f0d4053ae
python3 tools/prepare_sdk.py ../open-xy-print
python3 tools/check.py ../open-xy-print
```

With a compatible Blackfin toolchain and stock image, build to a fresh folder outside both repositories. For a build that also contains your other machines, supply those sources and your existing machine layout through TE Builder.

```sh
python3 ../open-xy-print/sdk.py toolchain fetch
python3 ../open-xy-print/sdk.py build --extension extension/print_player --stock-os /path/to/os.ldr --profiling off --out ../print-player-firmware
```

### Integration

On 15 December 2026, Print Player and Mic Trigger passed a combined hardware retest on OP-XY OS 1.2.1 with SDK 1.46. In a combined build, activate the Print Player profile after the shared player and display services are configured. Check the SDK report for active `pp_turn`, `pp_release_queue` and `pp_clear_queue` registrations. An encoder object can compile even when the menu never receives the turn event. See the [Mic Trigger menu check](https://github.com/erhenius/OP-XY-Mic-Trigger/blob/main/docs/BUILDING.md#sdk-146-hardware-check).

The SDK service owns post-player packet capture, audition output, a frame callback, controller input, pattern publication and stock player-page recovery. The standalone SDK has stock note delivery and no BAR overflow bank. The integration also contains adapters for recognized Hocket and Bar Controls units. The dev11 hardware pass used these two features in a composed development SDK. Compatibility of independently released patch bundles depends on their SDK revisions, their hook claims and their composition order. The SDK 1.46 standalone development build matched its fresh rebuild. Its separate on-device test is still open.

To regenerate the illustrations, run `python3 tools/render_gifs.py` with Pillow and a C++17 compiler. The demo uses the production drawing code, its bitmap font and the capture timing engine.
