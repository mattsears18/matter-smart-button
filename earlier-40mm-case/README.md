# Earlier version: 40 mm case

This was the first design. **The current one is the [slim case](../slim-case).** This one is kept for reference and was never built.

<img src="../images/earlier-40mm.png" alt="Renders of the earlier, deeper case with two round arcade buttons" width="640">

It holds two 30 mm arcade buttons, an ESP32-H2 board and two AAA batteries.

These parts are for this earlier case only. None of them are used in the current button, whose parts are in the [parts list](../docs/parts-list.md).

| Part | Notes |
|---|---|
| Espressif ESP32-H2-DevKitM-1 | Development board |
| 2 × Sanwa OBSF-30 arcade buttons | 30 mm, snap-in |
| 2 × AAA holder with switch | About 63 x 26 x 16 mm |
| 3 mm amber LED and 4.7 kΩ resistor | Shows that a press registered |
| 2 × M3 x 12 mm screws | The model shows 14 mm. See below. |

Known problems:

- **Battery:** the ESP32-H2 needs at least 3.0 V, and two AAA batteries drop below that with much of their charge left.
- **Case screws:** the model shows M3 x 14 mm screws. By its own dimensions they would bottom out by about 0.6 mm, so 12 mm is the better length.
- **Supports:** the shell needs them when printed.

Files: [STEP model](earlier-40mm-assembly.step) · [all parts, 3MF](print/earlier-40mm-all-parts.3mf) · [shell](print/shell.stl) · [back plate](print/back-plate.stl) · [light ring](print/light-bezel.stl) · [fan ring](print/fan-bezel.stl)
