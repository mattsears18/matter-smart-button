# Assembly and bench guide

Build one button all the way through before you start another. Do the steps in order: the battery is not connected until step 5.

> ⚠️ **Nothing here has been tried on real hardware.** The firmware compiles and passes tests on a computer, and the case has only been checked in a model. If a step doesn't pass, stop there.

- [Before you start](#before-you-start)
- [Step 1: Load the firmware](#step-1-load-the-firmware)
- [Step 2: Pair with Apple Home](#step-2-pair-with-apple-home)
- [Step 3: Wire and test the switches](#step-3-wire-and-test-the-switches)
- [Step 4: Check the parts fit before using the battery](#step-4-check-the-parts-fit-before-using-the-battery)
- [Step 5: Connect the battery](#step-5-connect-the-battery)
- [Step 6: Measure the sleep current](#step-6-measure-the-sleep-current)
- [Step 7: Solder the red wire and charge](#step-7-solder-the-red-wire-and-charge)
- [Step 8: Put the case together on the bench](#step-8-put-the-case-together-on-the-bench)
- [Step 9: Put it on the wall](#step-9-put-it-on-the-wall)
- [Never tried on real hardware](#never-tried-on-real-hardware)

## Before you start

**Parts for one button,** from the [parts list](parts-list.md):

- 1 Seeed Studio XIAO nRF52840 board (102010448)
- 1 Adafruit 1578 lithium battery, 3.7 V 500 mAh
- 4 B3F-4000 tactile switches, Aratas (formerly Omron Components)
- 4 M3x8 pan head Phillips screws (BFirst Industrial MPMS 003 0008 PH)
- 8 #8 countersunk wall screws with anchors for step 9, or 4 if the wall is very flat

The screws go into printed threads, about 5 mm deep. Nobody has tested how well those threads hold, so stop turning as soon as a screw is snug. Don't use ordinary threadlocker, because it can crack some plastics.

**Tools**

- Mac, and a USB-C cable that carries data
- iPhone, and a Thread home hub: HomePod mini, HomePod (2nd generation) or a Thread-capable Apple TV 4K
- Fine-tip soldering iron, thin solder, flux, tweezers, flush cutters
- Multimeter with a continuity beep and a mA range
- About 30 gauge insulated wire, heat-shrink or Kapton tape, thin double-sided tape
- Calipers, a Phillips screwdriver, safety glasses
- A clear, non-flammable surface for battery work
- Optional: Nordic Power Profiler Kit II, the only way here to confirm battery life

**Files:** [`slim-button-xiao-nrf52840-draft-1.uf2`](../firmware/untested-draft/slim-button-xiao-nrf52840-draft-1.uf2), and the [case parts](../slim-case/print). The right case has an opening in its bottom edge for USB-C. An older print without it is out of date.

## Step 1: Load the firmware

No battery connected.

1. Plug the board into the Mac and press its tiny reset button twice, quickly. A USB drive appears, usually named `XIAO-SENSE` or `XIAO-BOOT`, even on the plain board.
2. In Terminal, run `ls /Volumes` to see the exact drive name.
3. Copy the file, changing the drive name if yours differs. Use Terminal, because Finder can fail:

   ```sh
   cp -X ~/Downloads/slim-button-xiao-nrf52840-draft-1.uf2 /Volumes/XIAO-SENSE/
   ```

4. Open the board's text screen. To leave it later, press Ctrl-A, then K, then Y.

   ```sh
   screen /dev/cu.usbmodem* 115200
   ```

**Pass:** the drive disappears, the light flashes three times, and the screen shows "Slim Button", "Firmware: draft-1" and a QR code. An error as the drive disappears is normal if the rest appears.

**Stop:** the board gets hot, or there is no drive after several double presses and a second cable.

## Step 2: Pair with Apple Home

1. Check that the blue light blinks every 2 seconds. If not, press `P` on the text screen. Pairing mode lasts 15 minutes.
2. In the Home app, tap **+**, then **Add Accessory**, and scan the QR code on the Mac.
3. When the app warns about an uncertified accessory, tap **Add Anyway**. This is expected, because this is a home-made device.
4. Name the two buttons Light and Fan. The first button is the light.

**Pass:** Home shows two buttons, the blue light stops blinking, and pressing `S` shows it as paired.

**Stop:** two failed attempts. Copy the text screen, which names the step that failed. The original firmware project was only tested with Home Assistant, so this is the biggest unknown.

## Step 3: Wire and test the switches

Unplug USB before soldering. Each button uses four switches.

1. On each switch, find two legs that beep **only while it is pressed**. Two diagonal legs normally do. Use those two.
2. Trim the legs to 1.4 mm. Wear glasses, because the ends fly.
3. Cut the wires to suit the case: light switches at the left and right of the top pad, fan switches at the left and right of the bottom pad, board behind the bottom pad.
4. Solder the wires. The two switches of each pair are wired side by side, so either one works:

   | Switches | One leg to | Other leg to |
   |---|---|---|
   | Both light switches | D0 | GND |
   | Both fan switches | D1 | GND |

5. With USB still unplugged, check between D0 and GND, then D1 and GND. Each should beep only while one of its switches is pressed. Also check that 3V3 and GND don't beep.
6. Plug in USB and set up the automation for each button:
   1. In Home, press and hold the button, open **Accessory Details**, and choose **Single Press**.
   2. Tap **Add or Remove Accessories and Scenes**, scroll down and tap **Convert to Shortcut**.
   3. Delete the default action and add **If**. Set its input to your light or fan, and the condition to **Is On**.
   4. Under **If**, add **Control Home** and turn it off. Under **Otherwise**, add **Control Home** and turn it on.

**Pass:** 10 presses on each switch, one every 5 seconds, all work. Quick repeat presses are ignored for 0.5 seconds on the light and 4 seconds on the fan, on purpose.

**Stop:** any missed or double press, or the wrong device responds. Fix it now, while there is no battery.

## Step 4: Check the parts fit before using the battery

The maker doesn't give the board's height, so the design assumes 4.5 mm.

1. Measure the board from its underside to the top of the USB socket.
2. Dry-fit the board on the back plate with its tape and wires, USB socket facing the bottom edge. Measure from the floor of its pocket to the top of the socket.
3. Measure the battery without squeezing it.
4. Drop a screw into each recess of the case front.
5. Lay the case front over the back plate and board, and plug your USB-C cable in through the bottom edge. Take it apart again afterward.

| Check | Pass | Stop |
|---|---|---|
| Board alone | 4.5 mm or less | Over 4.5 mm, unless the next check passes |
| Board with tape and wires | 5.0 mm or less | Over 5.0 mm: the fan pad could press on it |
| Battery | 30 x 36 x 5.05 mm or smaller | Any side larger |
| USB-C plug | Goes all the way in, and the socket is flush with the edge | It catches or stops short: fix the board height or position |
| Screw heads | Drop in and turn freely, and sit below the surface | They bind: open the recess by hand with a 1/4 inch drill bit |

The battery's own wires may be too thick to run under the board. Put only the bare end on the pad, with the insulated part beyond the board's edge. If that isn't possible, stop.

## Step 5: Connect the battery

> ⚠️ Unplug USB first. Never let the two battery wires touch, never cut both at once, and keep the iron off the battery itself. If it swells, smells, gets warm or is dented, stop using it.

1. Set the multimeter to volts, with its red probe in the **V** socket. Touch the probes to the two contacts in the battery's plug.
2. **Pass:** about 3.6 to 4.2 V, with no minus sign when the red probe is on the red wire. **Stop:** a minus sign means the colors are swapped, so don't trust them. Below 3.0 V, don't use the battery. From 3.0 to 3.6 V, do step 7 before step 6, because the board won't start on a low battery.
3. Find the BAT+ and BAT- pads on the underside of the board. With the iron, put a little solder on each. Check that they don't beep to each other.
4. Cut only the **black** wire near the plug and strip 2 mm. Solder it to **BAT-**, then cover the joint.
5. Cut only the **red** wire and tape over its end at once. Don't solder it yet.

Never connect the battery to 3V3 or 5V. The original firmware project does, so don't follow its wiring.

## Step 6: Measure the sleep current

Do this after pairing, with USB unplugged and the hub nearby.

1. Set the meter to its **mA** range, not µA, and move the red probe to the **mA** socket. The µA range can starve the board and restart it.
2. Clip the red probe to the battery's red wire and the black probe to **BAT+**. The board now runs through the meter.
3. Wait 5 minutes without pressing anything, then watch for a minute.
4. Press each switch once to check that it works on battery.
5. Disconnect, then **move the red probe back to the V socket**. Measuring volts with it in the mA socket shorts the battery.

**Pass:** mostly 0.00 to 0.05 mA, with brief jumps. **Stop:** it stays above 0.10 mA, which would empty the battery in about six months or less.

This only catches big problems. One year needs an average of 0.03 mA (30 µA) or less, and a normal meter can't confirm that. To confirm it, use the Power Profiler Kit II as the power source at 3.8 V on BAT+ and BAT-, with the battery fully disconnected. Average over 10 minutes or more.

## Step 7: Solder the red wire and charge

1. With USB unplugged, strip 2 mm of the red wire, solder it to **BAT+**, and cover the joint. Tug both wires gently.
2. Measure volts across BAT+ and BAT-. It should match step 5, with no minus sign.
3. Put the battery on a non-flammable surface with nothing pressing on it. Plug in USB, open the text screen and press `S`.
4. Stay with it for the whole charge, about 5 to 7 hours from empty and less from new. Touch the battery and press `S` every 30 minutes. If you have to leave, unplug it.
5. When it reports finished, unplug USB, wait 10 minutes, and measure the battery again.

**Pass:** `S` shows "charging", then "charging finished". The battery stays flat and near room temperature, and ends at about 4.1 to 4.2 V. The voltage from `S`, read just before you unplug, is within 0.1 V of the meter at the same moment.

**Stop:** unplug at once if the battery is warm, swollen or smells, reads above 4.25 V, or is still charging after 10 hours. Keep it away from anything that burns, and don't charge it again.

## Step 8: Put the case together on the bench

Unplug USB. Don't mount it on the wall yet. Before you put any electronics in, do the marking and drilling in [step 9](#step-9-put-it-on-the-wall).

1. Before fitting the parts, turn a screw into each of the four back plate holes once, slowly, to check the printed threads. Stop turning as soon as it's snug.
2. Tape the battery into its pocket behind the light pad with thin tape. Don't use foam.
3. Tape the board between its two walls behind the fan pad, with the USB socket facing the bottom edge. The board should touch the stops at both ends. Keep the battery wires and joints away from the opening.
4. Set the four switches on their blocks. Run every wire through the gaps, with none crossing the battery, a block or a rim.
5. Lay the case front face down and drop in both pads from behind: the sun at the top, the fan at the bottom.
6. Hook the back plate's two tabs under the top edge, then lower the rest. It should close with finger pressure.
7. Fit the two bottom screws, then one on each side. Stop when snug.
8. Plug USB in and out a few times. With it unplugged, measure volts between the metal shell of the port and the pads inside it, if your probes fit without touching two pads at once. It should read close to 0.

**Pass:** the case closes without bulging, both pads click and spring back, and 10 presses on each pad work. A gentle pull at each edge opens no gap.

**Stop:** if it needs force, open it and find the trapped wire. Forcing it can crush the battery. If a screw keeps turning, its printed thread has stripped, so reprint the back plate.

Leave it on the bench for a week, out of children's reach. Open it to check the battery is flat and `S` shows little change. If you're building another, start it now. Each one gets its own pairing code.

**Push test for the finished PETG print**

A poor print can be much weaker than the estimate, so test yours. **Never do this with the real battery inside.**

1. Print a block the size of the battery, 30 x 36 x 5.05 mm. Put it in the battery's place with a thin layer of soft clay on top.
2. Screw the back plate to a piece of scrap drywall with the same number of screws and anchors you'll use on the wall, then fit the front.
3. Press each pad with 25 lb (11 kg) for 10 seconds, through a flat disc about 1 1/8 inches (29 mm) wide.

**Pass:** the clay isn't marked, and nothing has cracked, including the back plate. **Stop:** if either happens, don't use that print.

**Before it goes in the nursery**

- [ ] All four M3x8 screws snug, with their heads below the surface
- [ ] USB-C plugs in and out with the case closed, and the board doesn't shift
- [ ] Case printed in PETG, the material used in the strength estimate
- [ ] Push test passed on the PETG print, with no real battery inside
- [ ] Average current confirmed at 30 µA or less, or you accept charging it more often
- [ ] Low battery warning, shutdown and restart on USB all seen working
- [ ] A week on the bench with no faults, and a firm pull doesn't open it
- [ ] A spot chosen at least 1 m (3 ft) from a crib or bed
- [ ] Design and build checked by someone qualified

## Step 9: Put it on the wall

Do parts 1 to 5 with the bare back plate, before any electronics go in.

1. Choose a spot at least 1 m (3 ft) from a crib or bed. Check the wall for cables and pipes, and keep away from the areas above, below and beside switches and outlets.
2. Hold the bare back plate level with the USB-C end down, and draw around it. Nothing may stick out behind the plate, such as a screw head, a nail, an anchor or rough plaster. The plate is only 1 mm thick behind the battery. Sand down any bumps, or choose another spot.
3. Use all eight screws unless the wall is very flat. Lay a straight ruler across the marked outline in several directions. If one sheet of paper slides under it anywhere, or you're not sure, use all eight.
4. Hold the plate on its outline again. Mark all eight holes, or only the four corner ones if the wall passed.
5. Drill the holes and fit the anchors flush with the wall, unless a screw goes into a stud. Test every screw by hand. Their heads must sit flush, and the plate must lie flat without rocking or bending.
6. Once the button has passed everything above, take the front off. Cover the battery with stiff card, then drive the wall screws by hand. Keep every wire out from under the screw heads. Never use a power driver near the battery.
7. Remove the card. Hook the top edge of the front over the back plate, then fit the four case screws until they're snug.
8. Pull firmly at each edge. Nothing should move.

**Charging it on the wall**

The port is open, so plug a USB-C cable straight into the bottom edge.

- Stay with it the whole time, about 5 to 7 hours from empty, or unplug it when you leave. Keep children out of the room, because a hanging cord can strangle a child.
- Unplug it at once if the case gets warm, bulges or smells.
- Pull on the plug, not the cord. A hard yank on the cord has less strength margin than the rest of the case.
- Put the cord away as soon as you're done, and never leave one plugged in within a child's reach.
- Check that all four case screws are snug. If one is loose or keeps turning, take the button down.
- If crumbs, liquid or anything else gets into the port, don't charge it.

**Taking it down:** unplug it, take the front off, and cover the battery with stiff card before you loosen the wall screws.

## Never tried on real hardware

| Part | What we have so far |
|---|---|
| Firmware running on the board | Compiles, and button logic passes on a computer |
| Pairing and presses in Apple Home | Another XIAO project reports the same Add Anyway step |
| Battery reading, charging, shutdown at 3.4 V | Written from the maker's documents |
| Battery life | Estimated at 16 to 20 months, about 10 at worst |
| Case fit, screws and wire routing | Checked in the model only, without wires |
| Open charging port | Checked in the model and the schematic only |
| Case strength | Estimated in the model only |

## Sources

- [XIAO nRF52840, Seeed](https://wiki.seeedstudio.com/XIAO_BLE/)
- [500 mAh battery 1578, Adafruit](https://www.adafruit.com/product/1578)
- [Lithium battery safety, Adafruit](https://learn.adafruit.com/li-ion-and-lipoly-batteries.md?view=all)
- [M3x8 screw sizes, DigiKey](https://www.digikey.com/product-detail/en/b-f-fastener-supply/MPMS-003-0008-PH/H743-ND/274954)
- [Matter accessories, Apple](https://support.apple.com/en-us/HT213441)
- [Thread devices, Apple](https://support.apple.com/102078)
- [Uncertified warning, Apple developer forum](https://developer.apple.com/forums/thread/844870)
- [Pairing a XIAO with Apple Home, halo-nrf52840](https://github.com/Junyi-99/halo-nrf52840)
- [Toggle automation steps, Linkdhome](https://linkdhome.com/articles/how-to-toggle-in-homekit)
- [Power Profiler Kit II, Nordic](https://www.nordicsemi.com/Products/Development-hardware/Power-Profiler-Kit-2)
- [Original firmware project](https://github.com/felix920506/nrf52840-battery-button)
