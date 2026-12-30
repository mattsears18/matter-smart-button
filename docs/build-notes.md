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

The board's USB-C port faces the top edge of the case, behind a cover held by one screw.

- **Room for the plug:** in the model, a 12.35 x 6.5 mm plug housing fits, with 0.1 mm to spare at its tightest point. That's the largest housing the USB-C standard allows.
- **The cover locks itself.** Its back sits 0.8 mm inside the opening, so it's meant to turn only after the screw is loosened by about 1.2 mm.
- **Stops hold the board** at both ends, so a plug doesn't push or pull on tape. In simulation they passed a 60 N push and a 40 N pull, each with a safety factor above 2.
- **Case strength:** in simulation, a 70 N pull on the front passed with a safety factor of 2.75. A hard lean on either pad came out well above the target of 2, but those runs only count as estimates.

These runs assume PETG. They don't cover screw threads, wall anchors, repeated use or a poor print.

## Main risks

| Risk | Plan |
|---|---|
| Apple Home doesn't accept the button | Run the pairing test before connecting the battery or building the case |
| Weak Thread signal at the wall | Measure it there, and add a powered Thread device nearby if needed |
| Battery life falls short | Measure the average current before mounting it |
| The board is taller than assumed, which also moves the port | Measure it before printing the final case |
| A child gets to the battery | Closed with screws, a screwed-down cover over the charging port, and a qualified review before use |
| A child gets tangled in the charging cord | Charge only with an adult there, and put the cord away afterward |
