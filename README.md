<a href="https://www.buymeacoffee.com/Jabbada" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me a Coffee" style="height: 60px !important;width: 217px !important;" ></a>

# 3D Printer Monitor

See your 3D printer’s status and progress on Tessera. The 1×1 tile shows the current status, a percentage and a progress bar. As space increases, the tile can show the estimated remaining time, print file, current layer and temperatures. A full-page tile has room for the bed, four print heads and the chamber.

## Set up

1. In Home Assistant, add your printer and confirm that its status and progress sensors have values. For a Creator 5 or Creator 5 Pro, use the [FlashForge Creator 5 integration](https://github.com/Jabbada-x/ha-flashforge-creator5).
2. In Tessera under **Plugins**, select **3D Printer Monitor**, add it to your display and wait for the firmware build and installation.
3. In the layout editor, add **3D Printer** and select the printer's **Print status** and **Print progress** sensors.
4. Enlarge the tile and select any additional sensors. For the Creator 5, assign its print file, remaining print time, bed temperature and tools 1–4. The Creator 5 Pro also has a chamber sensor. Leave unavailable options empty.
5. To monitor another printer, add a second tile and select its own sensors.

## Install from GitHub or a local folder

In **Plugins → Add with a link**, use the [plugin repository](https://github.com/Jabbada-x/tessera-printer-monitor). For a local install, copy this folder to `tessera-plugins/printer_monitor/` in the Home Assistant configuration folder and select it in Tessera.

## Camera preview

In the Tessera plugin details, use **Test a branch** and select `camera-preview`. After the firmware build, open the printer tile settings in **Layout** and select the printer camera under **Entity**. The FlashForge integration exposes it as **Printer Camera** in [v0.1.4](https://github.com/Jabbada-x/ha-flashforge-creator5/releases/tag/v0.1.4). Save and tap the tile to open a still image. Use Back to close the card. Opening it again requests a new image. The camera assignment is optional.

## Other printers

For example, OctoPrint exposes the current printer state, job completion percentage, file name and actual bed and nozzle temperatures. To display its estimated finish timestamp as time remaining, expose the difference as a duration sensor in Home Assistant. [OctoPrint integration](https://www.home-assistant.io/integrations/octoprint/#sensor)

| Reading | Expected Home Assistant sensor |
| --- | --- |
| Status | Text. Common states are translated. Other states are shown as reported. |
| Progress | Numeric 0–100 with `%` or no unit. Convert a 0–1 source to percent through a Home Assistant template sensor. |
| Remaining time | Numeric duration in `s`, `min` or `h`. |
| File | Text containing the file or job name. |
| Temperatures | Numeric values in °C, °F or K. The short bars share a 0–300 °C scale. |
| Layers | Optional numeric current and total layer sensors. |

Missing progress is shown as a dash with an empty bar. The remaining time reflects the latest estimate from Home Assistant. Tessera delivers the selected sensor readings to each tile. Printer credentials stay in the Home Assistant integration.

## Validation

Version 0.1.2 was tested successfully on physical 4-, 7- and 10-inch Tessera displays.

See [validation and release preparation](VALIDATION.md).
