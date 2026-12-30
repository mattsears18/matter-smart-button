# Parts list

These are the parts for one button. Prices are DigiKey's from December 2026, before shipping, tax and any tariff, so check before you order. The design hasn't been tested on real hardware.

## Slim version

| Qty | Part | DigiKey part number | Price | Notes |
|---|---|---|---|---|
| 1 | Seeed XIAO nRF52840 | [1597-102010448-ND](https://www.digikey.com/en/products/detail/seeed-technology-co-ltd/102010448/16652893) | $10.38 | The plain version, without soldered headers. The Sense and Plus versions haven't been checked with this design. |
| 1 | Adafruit 1578 battery, protected, 500 mAh | [1528-1841-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/1578/5054539) | $7.95 | Ships by ground only. |
| 4 | Omron B3F-4000 switches | [SW411-ND](https://www.digikey.com/en/products/detail/omron-electronics-inc-emc-div/B3F-4000/63961) | $2.32 for 4 | Trim the legs to 1.4 mm. |
| 4 | **M3 x 10 mm button head screws, for the finished button** | None found in a small quantity | | Heads up to 5.7 mm wide. Try a hardware store. |
| 4 | M3 x 8 mm pan head Phillips screws, **for bench testing only** | [H743-ND](https://www.digikey.com/product-detail/en/b-f-fastener-supply/MPMS-003-0008-PH/H743-ND/274954) | $5.17 for 100 | Optional. See below. |
| 4 | #8 countersunk screws with anchors | | | Heads up to 8.8 mm wide. |
| | Insulated wire, about 30 gauge | | | Space in the case is tight, so thicker wire may not fit. |

**Why the M3 x 8 mm screws are only for the bench:** the heads stick out about 0.3 mm, about 30% less thread holds the case shut, and any Phillips screwdriver opens them. Fit the M3 x 10 mm button heads before the button goes on a wall.

Other sellers list the same battery type slightly larger, at 30 x 35.5 x 5.05 mm. The back plate has room for that size too.

## Tools and supplies

- Fine-tip soldering iron, thin solder, flux, tweezers and flush cutters
- Multimeter with a continuity beep and a mA range
- Heat-shrink or Kapton tape, and thin double-sided tape
- Calipers, a 2 mm hex key, a Phillips screwdriver and safety glasses
- USB-C cable that carries data
- PETG filament. PLA is fine for checking the fit.

## Earlier 40 mm version

| Part | Notes |
|---|---|
| Espressif ESP32-H2-DevKitM-1 | Good ready-made example code, so it's still useful for an Apple Home test |
| 2 × Sanwa OBSF-30 arcade buttons | 30 mm, snap-in |
| 2 × AAA holder with switch | About 63 x 26 x 16 mm. Two AAAs are a poor match for this board. |
| 3 mm amber LED and 4.7 kΩ resistor | Shows that a press registered |
| 2 × M3 x 12 mm screws | The model shows 14 mm, which would bottom out |
