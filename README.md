# Matter Smart Button

A slim, two-button wall switch that puts a nursery's ceiling light and fan within a toddler's reach. It's designed to work through Apple Home, using Matter over Thread.

<img src="images/slim-button.png" alt="Render of the slim button: a cream case with a yellow sun pad above a teal fan pad" width="480">

> **This is an unbuilt, untested prototype.** Everything here is a drawing, an estimate or a simulation. Please read [Safety](#safety) before you make one.

**[Try the interactive 3D demo](https://claude.ai/artifact/UD3Zz9c1QdigzVesm8HMWm)**

## The story

The wall switches for our nursery's ceiling fan and light are too high for my toddlers to reach. I wanted to put a button on the wall at their height, so they could turn the light and the fan on and off themselves.

The fan and light already work with Apple Home, so the button doesn't need to be wired to either one. It only has to tell Apple Home that it was pressed. Matter over Thread does that without adding another brand's hub.

The first design was a box 40 mm deep, with two arcade buttons and a pair of AAA batteries. Then I asked: can it be thinner?

A button battery looked like the obvious way to slim it down. I ruled it out because swallowing one can seriously injure a child, and this goes on a wall that small children can reach. It would also have saved less than half a millimeter.

The version here uses a flat rechargeable battery and two wide press pads instead. The case is 8.8 mm deep, or 10.3 mm including the pads.

Then came one more rule: it has to be easy to charge. The USB-C port now sits in the top edge, behind a small cover, so the button can stay on the wall while it charges.

## How it works

1. A press on either pad clicks a switch and wakes the circuit board.
2. The board sends a "pressed" event over Thread, a low-power wireless network.
3. An Apple home hub that supports Thread, such as a HomePod mini, receives it.
4. An Apple Home automation toggles the light or the fan.

Each pad is a Matter *Generic Switch* that reports single presses only. The [build notes](docs/build-notes.md) explain why, and the [assembly and bench guide](docs/assembly-and-bench-guide.md) covers the automation setup.

## Where it stands

| | Status |
|---|---|
| Slim case | Designed. The charging-port version is ready for its first fit-test print. |
| Electronics | [Parts ordered](#parts-and-prices), not yet tested. |
| Firmware | [Draft](firmware) that compiles and passes logic tests on a computer. It has never run on a real board. |
| Apple Home pairing | Not tested. This is the biggest open question. |
| Battery life | Estimated at 16 to 20 months per charge, or about 10 in the worst case. Needs a bench test. |

The case also assumes the circuit board is 4.5 mm tall, because the maker doesn't publish a height. Measure yours before you rely on the fit.

## Parts and prices

**The electronics for two buttons cost $61.61 delivered, or about $31 each.** That's what was really paid at DigiKey on December 30, 2026, including shipping, tariff and sales tax. Prices can change, and shipping and tax depend on where you live.

| Part | Part number | Per button | Ordered for two | Unit price | Cost |
|---|---|---|---|---|---|
| Seeed Studio XIAO nRF52840 board | 102010448, DigiKey [1597-102010448-ND](https://www.digikey.com/en/products/detail/seeed-technology-co-ltd/102010448/16652893) | 1 | 2 | $10.38 | $20.76 |
| Lithium battery, 3.7 V 500 mAh | Adafruit 1578, DigiKey [1528-1841-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/1578/5054539) | 1 | 2 | $7.95 | $15.90 |
| Tactile switch, Aratas (formerly Omron Components) | B3F-4000, DigiKey [SW411-ND](https://www.digikey.com/en/products/detail/omron-electronics-inc-emc-div/B3F-4000/63961) | 4 | 8 | $0.58 | $4.64 |
| M3 x 8 mm pan head Phillips screws | BFirst Industrial MPMS 003 0008 PH, DigiKey [H743-ND](https://www.digikey.com/product-detail/en/b-f-fastener-supply/MPMS-003-0008-PH/H743-ND/274954) | 5 | 100 | $5.17 per 100 | $5.17 |
| Parts subtotal | | | | | $46.47 |
| Shipping | | | | | $8.49 |
| Tariff and sales tax | | | | | $6.65 |
| **Total paid** | | | | | **$61.61** |

### Still to buy

These are for mounting the button on the wall, and they aren't in the total above.

| Part | Per button | Estimated price | For two buttons |
|---|---|---|---|
| #8 countersunk wall screws with anchors, heads up to 8.8 mm wide | 4 | $2.98 per button | $5.96 |

**Tools and supplies**

- Fine-tip soldering iron, thin solder, flux, tweezers and flush cutters
- Multimeter with a continuity beep and a mA range
- Insulated wire, about 30 AWG
- Heat-shrink or Kapton tape, and thin double-sided tape
- PETG filament, about 59 g per button
- Calipers, a Phillips screwdriver and safety glasses
- USB-C cable that carries data
- 3D printer

## Print it

Open [slim-case-all-parts.3mf](slim-case/print/slim-case-all-parts.3mf) in PrusaSlicer. It has all five parts, already facing the right way, with their own wall and infill settings. If your print has no opening in the top edge, it's an older version.

To print the light and fan buttons in another color, use [slim-case-body-only.3mf](slim-case/print/slim-case-body-only.3mf) and [slim-case-buttons-only.3mf](slim-case/print/slim-case-buttons-only.3mf) instead.

- **Material:** PETG. PLA is fine for checking the fit.
- **Layer height:** 0.2 mm
- **Supports:** none
- **Time and material:** about 5 hours and 59 g on a Prusa MK3S

To look at a part first, open its STL. GitHub shows it in a 3D viewer:
[case front](slim-case/print/case-front.stl) · [back plate](slim-case/print/back-plate.stl) · [light pad](slim-case/print/light-pad.stl) · [fan pad](slim-case/print/fan-pad.stl) · [port cover](slim-case/print/port-cover.stl)

## Put it together

<img src="images/slim-inside.png" alt="Inside the slim button: the board at the top, the battery below it, and a switch at each side of both pads" width="480">

**Follow the [assembly and bench guide](docs/assembly-and-bench-guide.md).** It covers loading the firmware, pairing with Apple Home, wiring, soldering the battery, charging and closing the case, with a pass and a stop point for each step. Nobody has followed it on real hardware yet.

| From | To |
|---|---|
| Both light switches, side by side | D0 and GND |
| Both fan switches, side by side | D1 and GND |
| Battery red | BAT+ on the underside of the board |
| Battery black | BAT- on the underside of the board |

**Never connect the battery to 3V3 or 5V, and cut and solder one battery wire at a time.** Touching the two wires together shorts the battery.

The guide ends on the bench. Once the button passes everything there, putting it on the wall is planned like this:

1. Take the front off, and screw the back plate to the wall through its four holes, into anchors or a stud. Keep the screws and tools away from the battery.
2. Hook the top edge of the front over the back plate, and fit four of the M3 x 8 mm screws.
3. Fit the port cover over the opening in the top edge with the fifth screw.

## Charge it

<img src="images/slim-charging.png" alt="The port cover swung aside on its screw, with a USB-C plug in the top edge of the button" width="480">

By estimate, a charge lasts 16 to 20 months and takes about six hours. The button can stay on the wall.

1. Loosen the screw on the top edge about two and a half turns. Stop as soon as the cover lifts free, because the screw comes out if you keep going.
2. Swing the cover aside and plug in a USB-C cable. The plug's plastic housing can be up to 12.35 x 6.5 mm.
3. When it's charged, unplug it, swing the cover back and tighten the screw until it's snug.

**Stay with it, and keep children out of the room.** A hanging cord can strangle a child, and the open port and loose screw are within reach. Put the cord away as soon as you're done.

## Safety

This is meant for a wall that small children can reach, so its safety matters more than its looks. The design has not been certified, and no one qualified has reviewed it.

- **Lithium battery:** a crushed, punctured or shorted lithium battery can catch fire. The walls around the battery are meant to keep a hard press off it. In simulation a hard lean stayed clear of the battery, but that run didn't give a full pass.
- **Small parts:** the case and the port cover are meant to open only with a tool, but any Phillips screwdriver fits. Check now and then that all five screws are tight. By estimate, the front holds a 70 N (16 lb) pull. A poor print could break sooner.
- **Charging cord:** a cord within a child's reach is a strangling risk. Only plug it in with an adult there, and put it away afterward.
- **Mounting:** use all four wall screws, with anchors or a stud.
- **No button batteries:** please don't swap one in.

Have someone qualified check the design and your build before it goes anywhere near a child.

## What's in this repo

| Folder | Contents |
|---|---|
| [`slim-case/`](slim-case) | The current design: [STEP model](slim-case/slim-button-assembly.step), print files and sources |
| [`firmware/`](firmware) | Source code for the board, its [guide](firmware/README.md), and a [compiled draft](firmware/untested-draft) that hasn't been tested |
| [`earlier-40mm-case/`](earlier-40mm-case) | The first design, kept for reference. Don't print this one by mistake. |
| [`docs/`](docs) | [Assembly and bench guide](docs/assembly-and-bench-guide.md), [parts list](docs/parts-list.md) and [build notes](docs/build-notes.md) |
| [`images/`](images) | Pictures used on these pages |

The `source` folders hold the design files from Claude's 3D Builds, saved as text.

## License

The `firmware` folder is adapted from [felix920506/nrf52840-battery-button](https://github.com/felix920506/nrf52840-battery-button) and keeps its [MIT license](firmware/LICENSE). The compiled draft also contains code under [other licenses](firmware/untested-draft/THIRD_PARTY_NOTICES.txt).

No license has been set for the rest of this repo yet, so the usual copyright rules apply there.
