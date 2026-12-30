# Slim two-pad button firmware (draft)

Matter-over-Thread firmware for a slim nursery wall button: a light pad and a
fan pad on a **Seeed Studio XIAO nRF52840** with a rechargeable 3.7 V lithium
polymer cell.

Adapted from [felix920506/nrf52840-battery-button](https://github.com/felix920506/nrf52840-battery-button)
(MIT, see [LICENSE](LICENSE)), which is made for coin cells and AAA batteries.

> **Draft. It has never run on a real board.** It compiles, and the logic
> tests below pass on a PC. Pairing, radio, charging, battery readings, the
> shutdown and the battery life are all untested.

For the full bench procedure, follow the
[assembly and bench guide](../docs/assembly-and-bench-guide.md). The compiled
file is in [untested-draft](untested-draft).

## What it does

- Reports each press at once as a single press. No long or double press, which
  would delay every press.
- Ignores repeat presses: 0.5 s for the light, 4 s for the fan (to spare the
  motor).
- Reads the cell through the board's own divider and reports its charge. The
  percentage is an estimate from typical cells.
- Warns at 20 %, reports critical at 10 %.
- Switches off at 3.4 V, checked hourly, three readings in a row. Pressing a
  pad does not wake it. Connecting USB power does.
- Charges at 100 mA instead of the board's default 50 mA, once it is running.
- A pad held down, for example by a toy, counts as one press and barely uses
  the battery.

## Hardware

For one button: 1 Seeed Studio XIAO nRF52840 (102010448), 1 Adafruit 1578
battery (3.7 V, 500 mAh, protected) and 4 B3F-4000 tactile switches. Links are
in the [parts list](../docs/parts-list.md).

## Wiring

| From | To |
|---|---|
| Both light switches, in parallel | D0 and GND |
| Both fan switches, in parallel | D1 and GND |
| Battery red | BAT+ on the back of the board |
| Battery black | BAT- on the back of the board |

**Never connect the battery to 3V3 or 5V.** The original project does use 3V3,
so do not follow its wiring. Use a cell with a built-in protection circuit,
check the polarity with a meter, and cut and solder one wire at a time.

## Install

Do the first test over USB with **no battery connected**.

1. Connect USB and press reset twice. A drive
   appears, usually named `XIAO-SENSE` or `XIAO-BOOT`.
2. Copy the `.uf2` file to it. On a Mac use Terminal, because Finder can fail:
   `cp -X untested-draft/slim-button-xiao-nrf52840-draft-1.uf2 /Volumes/XIAO-SENSE/`
3. Open the serial port, for example `screen /dev/cu.usbmodem* 115200`. It
   shows the pairing code and a QR code. Press `H` for commands.
4. In Apple Home, add an accessory and scan the code. The device is not
   certified, so expect a warning and an "Add Anyway" choice.

Press `S` to see the battery voltage and whether it is charging, and `F` for a
factory reset.

## Test on the bench before use

1. Pairing with Apple Home, and a single press from each pad starting an
   automation.
2. The voltage shown by `S` against a meter on the battery.
3. Average current at the BAT pads: 30 uA or less for a year per charge.
4. A full supervised charge, that it stops, and that the cell stays cool.
5. Shutdown at low battery, and restart when USB is connected.
6. Whether Apple Home shows the low battery warning.

## Build

nRF Connect SDK v3.4.1. The SDK downloads next to the source folder, so copy
this folder out of the repo first:

```sh
mkdir slim-button-ws && cp -R matter-smart-button/firmware slim-button-ws/slim-button
cd slim-button-ws
west init -l slim-button && west update
cd slim-button
west build -b xiao_ble/nrf52840 --sysbuild
```

The result is `build/battery_switch_app.uf2`.

Tests, on a PC:

```sh
cc -Wall -Wextra -Werror -Isrc tests/test_logic.c -o /tmp/test_logic && /tmp/test_logic
west build --no-sysbuild -b native_sim/native/64 tests/buttons -d build-test -t run
```

Settings are in [Kconfig](Kconfig), and the pins and pauses in
[boards/xiao_ble.overlay](boards/xiao_ble.overlay).
