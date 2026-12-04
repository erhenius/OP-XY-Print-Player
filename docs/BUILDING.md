# Build and verify Print Player

The TE Builder source is the repository root. The public bundle targets Open-XY SDK API 1.17 at commit `ca122f4062f08f13a3023904620a4c35ff9b4a45`. Its manifest lists both integration patches with their SHA-256 digests. The catalog descriptor lives in `extension/print_player`. An upstream catalog build needs the SDK service as well as that descriptor.

On an Apple silicon Mac with Python 3.12 and the Xcode Command Line Tools installed, double-click **Verify-public-build.command** in the source folder. Select your stock OS 1.2.1 image when prompted. The launcher creates a fresh run in `~/Developer/projects/Print-Player/runs/player-*/` with the SDK in `sdk/` and the verified output in `package/`. It fetches the pinned public SDK, applies the integration and runs the host checks. It uses an installed matching TE Builder toolchain or the SDK’s reviewed download. The SDK builds and independently reconstructs the candidate. A successful run reveals its package in Finder.

### Run the checks separately

From the repository root, clone the SDK alongside the source and check out the pinned commit. Use a fresh checkout for each patch application.

```sh
git clone https://github.com/etcetc000/open-xy.git ../open-xy-print
git -C ../open-xy-print checkout --detach ca122f4062f08f13a3023904620a4c35ff9b4a45
python3 tools/prepare_sdk.py ../open-xy-print
python3 tools/check.py ../open-xy-print
```

With a compatible Blackfin toolchain and stock image, build to a fresh folder outside both repositories. For a build that also contains your other machines, supply those sources and your existing machine layout through TE Builder.

```sh
python3 ../open-xy-print/sdk.py toolchain fetch
python3 ../open-xy-print/sdk.py build --extension extension/print_player --stock-os /path/to/os.ldr --profiling off --out ../print-player-firmware
```

### Integration

The SDK service owns post-player packet capture, audition output, a frame callback, controller input, pattern publication and stock player-page recovery. The standalone SDK has stock note delivery and no BAR overflow bank. The integration also contains adapters for recognized Hocket and Bar Controls units. The dev11 hardware pass used these two features in a composed development SDK. Compatibility of independently released patch bundles depends on their SDK revisions, their hook claims and their composition order. The public standalone package requires a native and device check before it is promoted in the upstream catalog.

To regenerate the illustrations, run `python3 tools/render_gifs.py` with Pillow and a C++11 compiler. The demo uses the production drawing code, its bitmap font and the capture timing engine.
