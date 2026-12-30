# Build notes

These are the engineering notes behind the button. They cover the slim version and the [exact parts ordered for it](parts-list.md): a Seeed XIAO nRF52840 board, an Adafruit 1578 battery and four B3F-4000 switches per button. None of it has been tested on hardware yet. To build one, follow the [assembly and bench guide](assembly-and-bench-guide.md).

## What you need at home

- **An Apple home hub with a Thread radio**, such as a HomePod mini. Some Apple TV 4K models qualify, but the 2022 model with 64 GB doesn't.
- **A light and fan that Apple Home already controls.** The button never talks to them directly.

The button sleeps to save power, so it can't relay for other Thread devices, and it needs a strong link to a hub or a Thread device that's always powered. Measure the signal at the exact spot on the wall. A weak link shows up as short battery life before it shows up as missed presses.

## Test this first

Apple's documentation lists Generic Switch as supported for momentary buttons, but it warns that the page may be out of date, and other reports conflict. Before you build anything:

1. Load the [draft firmware](../firmware/untested-draft) onto the XIAO nRF52840 board.
2. Pair it with Apple Home. Expect a warning that the accessory isn't certified.
3. Check that a Single Press trigger appears in Automations and that it really runs.

## Matter setup

- One endpoint for each pad, of type Generic Switch (`0x000F`).
- Turn on `MomentarySwitch` and `MomentarySwitchRelease` only.
- Leave out long press and multi-press. With multi-press on, every press has to wait about half a second in case a second one follows. A toddler will just press again.

One press then sends `InitialPress` and `ShortRelease`.

## Designing for toddlers

- **Limit repeat presses.** Ignore light presses within about 0.5 seconds of the last one, and fan presses within about 4 seconds. Switching a fan motor on and off quickly is hard on it.
- **Debounce** for 20 to 30 ms.
- **Mount it low:** about 60 to 75 cm from the floor.
- **Tell the pads apart by position, shape and color.** Light on top, fan below, each with an icon that can be felt.
- **Keep the click.** It's the fastest sign that a press worked.
- **Avoid button batteries.** Swallowing one can cause severe burns within hours.
- **Decide about night time.** The light button works at 2 am too. Apple Home can limit it by time of day, but a button that does nothing may confuse a child.

## Apple Home automation

The Home app's editor sets a device on or off, but doesn't offer a plain toggle. The way around it is to convert the automation to a shortcut that checks whether the light or fan is on, then does the opposite. [Step 3 of the assembly and bench guide](assembly-and-bench-guide.md#step-3-wire-and-test-the-switches) has the taps.

## Power

The board should sleep until a pad wakes it, with radio polling kept as slow as possible. On paper, the slim version should last 16 to 20 months per charge, or about 10 in the worst case. To last a year, its average current has to stay under about 30 µA. Only a bench measurement can confirm that.

The [draft firmware](../firmware) is written to do the following, but none of it has been tested on a board:

- read the battery level and report when it's low, at 20% and again at 10%
- shut down at 3.4 V, before the battery is empty
- charge at 100 mA, which takes about six hours

## Charging port

The board's USB-C port sits open and flush in the bottom edge of the case.

- **Any ordinary plug:** the plug's housing stays outside the case, so its size matters less. The largest housing the USB-C standard allows, 12.35 x 6.5 mm, fits against the edge in the model.
- **What can be reached:** the gaps around the port are about 0.25 mm. By [Seeed's schematic](https://files.seeedstudio.com/wiki/XIAO-BLE/Seeed_Studio_XIAO_nRF52840_PDF.pdf), a diode and the charger chip keep the battery off the port when it's unplugged. Leakage could put about 0.1 V on it at most. If one of those parts failed, that would no longer hold. Check it with a meter.
- **Stops hold the board** at both ends, so a plug doesn't push or pull on tape or solder.
- **Both pads are the same shape** apart from their icons. A notch inside the lower edge clears the metal cover on the board. Only the fan pad needs it.

| Simulated load | Result |
|---|---|
| Push a plug in, 60 N | Pass, safety factor 3.2 |
| Pull a plug out, 40 N | Pass, 2.1 |
| Knock a plug sideways, 40 N | Pass, 5.1 |
| Pull a plug away from the wall, 40 N | Pass, 2.4 |
| Pull on the case front, 70 N | Pass, 2.4 |
| Hard lean on either pad, 112 N | Estimate only, above 5 |

The target is 2. A USB-C plug is normally rated to pull out at 20 N or less, so a yank harder than 40 N is the weak spot.

**Room over the battery:** with the pad fully pressed, the model leaves 1.35 mm above the largest battery this case allows. A 112 N lean bends the pad about 0.34 mm. Scaled up by hand to 250 N, that would be about 0.8 mm, which leaves some room for tape and swelling. That has not been simulated successfully or tested.

**An uneven wall needs more screws.** The back plate is 2 mm thick, and 1 mm behind the battery. It has eight wall screw holes: four at the corners, which are enough on a very flat wall, and four inner ones for any other wall. These runs have no wall touching the plate, only the screws:

| Simulated load on the back plate | Result |
|---|---|
| 112 N lean on the light pad, four corner screws | Fail, safety factor 0.7. It could crack. |
| 112 N lean on the light pad, all eight | Pass, 5.9 |
| 112 N lean on the fan pad, all eight | Pass, 2.6 |
| 30 N bump from the wall behind the battery, all eight | Fail, 1.9 at most |

On a flat wall the plate rests against the wall, which is meant to take the load. By a rough estimate, not a simulation, four screws just meet the target of 2 if the wall is flat to about 0.1 mm, or one sheet of paper. At 0.2 mm they fall to about 1.6 to 1.8. Six screws weren't enough for the fan pad (1.2). Extra screws don't help with a bump, so nothing may stick out of the wall behind the battery.

These runs assume PETG. They don't cover screw threads, wall anchors, repeated use or a poor print. The tool warns that a poor print could fall below the target on several of them. With no wall contact, a poor print could fall to about 1 on the fan pad even with all eight screws, so push-test the finished PETG print as described in [the guide](assembly-and-bench-guide.md#step-8-put-the-case-together-on-the-bench).

## Main risks

| Risk | Plan |
|---|---|
| Apple Home doesn't accept the button | Run the pairing test before connecting the battery or building the case |
| Weak Thread signal at the wall | Measure it there, and add a powered Thread device nearby if needed |
| Battery life falls short | Measure the average current before mounting it |
| The board is taller than assumed, which also moves the port | Measure it before printing the final case |
| A child gets to the battery | Closed with screws, no gap at the port that leads to the battery, and a qualified review before use |
| A child gets tangled in the charging cord | Charge only with an adult there, and put the cord away afterward |
