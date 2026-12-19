# Build a Groovetaur Medium

The Groovetaur Medium is built from Adafruit boards on one I2C bus (STEMMA QT cables), so it needs no custom circuit
board. This page lists the parts and how to set them up so the sketch finds them in the right places. There's no
published enclosure yet: mount the boards on a neck and body of your own.

## What you need

| Part | Adafruit product | How many |
| --- | --- | --- |
| Adafruit ESP32 Feather V2 (Bluetooth), or an ESP32-S3 Feather (USB) | [5400](https://www.adafruit.com/product/5400) (V2) | 1 |
| NeoKey 1x4 QT I2C, the neck's keys (4 a board) | [4980](https://www.adafruit.com/product/4980) | 4 |
| Mechanical key switches (MX-compatible) and keycaps | | 16 |
| I2C QT Rotary Encoder with NeoPixel | [5880](https://www.adafruit.com/product/5880) | 2 |
| Knobs for them | | 2 |
| MPR121 12-key capacitive touch sensor (STEMMA QT) | [4830](https://www.adafruit.com/product/4830) | 1 |
| Touch pads for the pluck pad: copper tape, foil, wire or screw terminals | | 12 |
| STEMMA QT / Qwiic cables, various lengths | | 10-12 |
| Chassis or mounting hardware of your choice | | 1 |
| Standoffs for mounting the boards | | many |
| Lithium-ion polymer battery, 3.7 V, JST-PH (for the Feather V2) | | 1 |

## Set the I2C addresses

The sketch finds each board by what it answers and takes the NeoKeys and encoders in address order, so each needs its
own address, set with the solder jumpers on its back:

| Board | Address | Jumpers |
| --- | --- | --- |
| NeoKey 1 | 0x30 | none |
| NeoKey 2 | 0x31 | A0 |
| NeoKey 3 | 0x32 | A1 |
| NeoKey 4 | 0x33 | A0 and A1 |
| Encoder 1: note bend | 0x36 | none |
| Encoder 2: retune | 0x37 | A0 |
| MPR121 | 0x5A | none (the default) |

## Put it together

1. **The neck:** two rows of 8 keys. NeoKeys 1 and 2 (0x30, 0x31) are the lower row, left to right; NeoKeys 3 and 4
   (0x32, 0x33) the upper row. Built otherwise, change `NECK_SLOT_OF_KEY` in the sketch.
2. **The pluck pad:** a touch pad wired to each of the MPR121's 12 electrodes. Pads 8 and 11 are the strings' plucks in
   Guitar mode (11 beside the lower string's keys); the rest are notes of their own in Keys mode. Wired otherwise,
   change `PLUCK_OF_ELECTRODE`.
3. **The encoders:** where a thumb reaches them, bend first.
4. **Chain** every board to the Feather with STEMMA QT cables, in any order: the bus doesn't care.
5. **Power:** plug the battery into the Feather. It charges over USB.

Then flash the sketch (README.md) and open the Serial Monitor at 115200: it should list NeoKeys at 0x30–0x33, encoders
at 0x36 and 0x37, and the MPR121 at 0x5A.
