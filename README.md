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

## How it works

1. A press on either pad clicks a switch and wakes the circuit board.
2. The board sends a "pressed" event over Thread, a low-power wireless network.
3. An Apple home hub that supports Thread, such as a HomePod mini, receives it.
4. An Apple Home automation toggles the light or the fan.

Each pad is planned as a Matter *Generic Switch* that reports single presses only. The [build notes](docs/build-notes.md) explain why, and cover the automation setup.

## Where it stands

| | Status |
|---|---|
| Slim case | Designed. First fit-test print is being prepared. |
| Electronics | Parts chosen, not yet bought or tested. |
| Firmware | Being drafted. Not in this repo yet. |
| Apple Home pairing | Not tested. This is the biggest open question. |
| Battery life | Estimated at 16 to 20 months per charge, or about 10 in the worst case. Needs a bench test. |

The case also assumes the circuit board is 4.5 mm tall, because the maker doesn't publish a height. Measure yours before you rely on the fit.

## Parts for the slim version

| Qty | Part |
|---|---|
| 1 | Seeed Studio XIAO nRF52840 board |
| 1 | Adafruit 1578 battery, protected 3.7 V 500 mAh lithium polymer |
| 4 | Omron B3F-4000 switches, legs trimmed to 1.4 mm |
| 4 | M3 x 10 mm button head screws, heads up to 5.7 mm wide |
| 4 | #8 countersunk wall screws with anchors, heads up to 8.8 mm wide |

That came to roughly $35 with shipping, before tax, in December 2026. The [parts list](docs/parts-list.md) has more detail.

## Print it

Open [slim-case-all-parts.3mf](slim-case/print/slim-case-all-parts.3mf) in PrusaSlicer. It has all four parts, already facing the right way, with their own wall and infill settings.

- **Material:** PETG. PLA is fine for checking the fit.
- **Layer height:** 0.2 mm
- **Supports:** none
- **Time and material:** about 4.5 hours and 56 g on a Prusa MK3S

To look at a part first, open its STL. GitHub shows it in a 3D viewer:
[case front](slim-case/print/case-front.stl) · [back plate](slim-case/print/back-plate.stl) · [light pad](slim-case/print/light-pad.stl) · [fan pad](slim-case/print/fan-pad.stl)

## Put it together

<img src="images/slim-inside.png" alt="Inside the slim button: the board at the top, the battery below it, and a switch at each side of both pads" width="480">

This is the planned order. Nobody has followed it yet, and there's no wiring diagram so far.

1. Test the board and firmware on a bench, including pairing with Apple Home.
2. Trim the switch legs and set the four switches on their blocks.
3. Fix the board in place with thin tape, about 0.4 mm thick. Its USB-C port faces the recess in the middle.
4. Wire the switches and the battery to the board. The board has no battery socket, so the battery's wires are soldered on. **Cut and solder one wire at a time, because touching them together shorts the battery.**
5. Lay the battery in its pocket, with nothing sharp under or beside it.
6. Screw the back plate to the wall, into anchors or a stud.
7. Put the pads in the case front, hook its top edge over the back plate, and fit the four case screws.

To charge it, take the front off and plug a USB-C cable into the board. Do this away from children.

## Safety

This is meant for a wall that small children can reach, so its safety matters more than its looks. The design has not been certified, and no one qualified has reviewed it.

- **Lithium battery:** a crushed, punctured or shorted lithium battery can catch fire. The walls around the battery are meant to keep a hard press off it. In simulation a hard lean stayed clear of the battery, but that run didn't give a full pass.
- **Small parts:** the case is meant to open only with a tool. By estimate, the front holds a 70 N (16 lb) pull. A poor print could break sooner.
- **Mounting:** use all four wall screws, with anchors or a stud.
- **No button batteries:** please don't swap one in.

Have someone qualified check the design and your build before it goes anywhere near a child.

## What's in this repo

| Folder | Contents |
|---|---|
| [`slim-case/`](slim-case) | The current design: [STEP model](slim-case/slim-button-assembly.step), print files and sources |
| [`earlier-40mm-case/`](earlier-40mm-case) | The first design, kept for reference. Don't print this one by mistake. |
| [`docs/`](docs) | Build notes and parts list |
| [`images/`](images) | Pictures used on these pages |

The `source` folders hold the design files from Claude's 3D Builds, saved as text.

## License

No license has been set yet, so the usual copyright rules apply.
