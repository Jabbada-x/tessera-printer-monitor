# Validation and Tessera Store release

Use the official Tessera catalog tools and Python 3.11 or newer.

```sh
git clone https://github.com/MaxGramser/tessera-plugins ../tessera-plugins
TESSERA_REF=main python3 ../tessera-plugins/tools/check.py .
bash tests/run.sh
python3 ../tessera-plugins/tools/preview.py --setup
python3 ../tessera-plugins/tools/preview.py . --strict
python3 ../tessera-plugins/tools/store_image.py . --from .preview
```

The preview fixture uses synthetic Creator 5 Pro and generic sensor readings. It covers 1×1 through full-page layouts and includes a second printer with Fahrenheit and layer readings, an offline printer and an unconfigured tile.

## Results for 0.2.0

On 12 December 2026, the catalog check, C++ sensor tests and strict simulator passed. The simulator used Tessera main at `3ae067a` and rendered four reference display profiles in light and dark. It exercised taps on camera-bound tiles, the card with a synthetic image, and the fallback on a display without picture support.

The maintainer confirmed the camera feature worked on physical hardware with the preview that became 0.2.0. The official simulator also passed all four reference display profiles with zero warnings after the preview artwork was updated.

## Results for 0.1.2

On 29 November 2026, the catalog check and C++ sensor tests passed. The strict simulator rendered all four reference profiles in light and dark with zero warnings, using Tessera main at `b9c6a49`. The 2×2, larger and full-page previews were used to verify readable temperature labels and scaling in square, landscape and portrait layouts. The store image was regenerated from this run.

The maintainer also tested version 0.1.2 successfully on physical 4-, 7- and 10-inch Tessera displays.

## Results for 0.1.1

The catalog check and C++ sensor tests passed. The strict simulator rendered all four reference profiles in light and dark with zero warnings after the status typography change. The store image uses these renders.

## Results for 0.1.0

On 28 November 2026, the catalog check and C++ sensor tests passed. The official strict simulator rendered CYD, Guition, Waveshare 4.3-inch portrait and JC8012P4A1 in light and dark with zero warnings, using Tessera main at `18d6fc1` and ESPHome 2026.9.0. The checked screenshots produced the included 1280 × 720 store image.

The user also tested 0.1.0 on a physical 7-inch Tessera display in light and dark mode. The exact board and coverage of a complete print cycle were not reported.

The manifest budgets 5,120 bytes for the tile's state and up to 26 LVGL objects. The 24 KB flash allocation is an estimate from the optimized host object.

## Release steps

Before release, inspect both themes, especially the 1×1 tile and the full Creator 5 Pro layout. Install on a Tessera screen and verify the selected entities through a real print, including idle, printing, pause, completion and loss of availability. Check that the firmware fits the target board and review the declared memory and flash estimates.

1. Host the plugin in a public GitHub repository with issues enabled. The prepared community entry assumes `Jabbada-x/tessera-printer-monitor`. Update it if the final repository differs.
2. Run **Validate plugin** on the default branch. Commit the generated `store.png` after inspecting it. The **Import verified store image** workflow can commit the PNG from a successful default-branch run.
3. Create a GitHub release with a tag matching the manifest from the commit containing the manifest, changelog and verified image.
4. The [existing Tessera Community catalog entry](https://github.com/MaxGramser/tessera-plugins/blob/main/community/printer_monitor.yaml) follows published releases.

[Tessera publishing requirements](https://github.com/MaxGramser/tessera-plugins/blob/main/docs/PUBLISHING.md)
