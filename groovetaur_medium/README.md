# Groovetaur Medium

Turns a Groovetaur Medium, or one you build from the same Adafruit parts, into a keyboard that plays
Groovehog Play's instruments on a phone, tablet or laptop: over **Bluetooth** on an ESP32 Feather V2, or over **USB**
on an ESP32-S3 or S2 Feather.

| Part | What it does |
| --- | --- |
| Neck: 16 keys, 2 rows of 8 | Four [NeoKey 1x4](https://www.adafruit.com/product/4980) boards (I2C 0x30–0x33) |
| Pluck pad: 12 keys | An [MPR121](https://www.adafruit.com/product/1982) touch sensor (I2C 0x5A) |
| Two encoders | [I2C rotary encoders](https://www.adafruit.com/product/4991) (0x36, 0x37): note bend, retune |
| Brain | [ESP32 Feather V2](https://www.adafruit.com/product/5400) (Bluetooth), or an ESP32-S3/S2 Feather (USB) |

The parts are found on the I2C bus at start, not configured: each NeoKey and encoder answers with its product number,
and they're taken in address order. The Serial log (115200) lists what it found.

Every key sends a code no laptop key sends, so the Groovetaur plays beside the computer keyboard. In Play you choose what it
plays: Keys mode (every key and pluck its own note) or Guitar mode (the neck frets, the strings' plucks sound them).

To build one, see [BUILD.md](BUILD.md).

## Flash it (Arduino IDE)

**ESP32 Feather V2 (Bluetooth):**

1. **Board:** Adafruit Feather ESP32 V2 (the Espressif ESP32 core 3.x), with "Erase All Flash Before Sketch Upload:
   Disabled".
2. **Libraries** (Library Manager): **Adafruit seesaw**, **Adafruit MPR121**, and **NimBLE-Arduino** 2.x (by h2zero).
3. **Open** `groovetaur_medium.ino` (keep the folder's `.h` files beside it), upload, and open the Serial Monitor at
   115200 to see the parts it found.

**ESP32-S3 or S2 Feather (USB):** choose its board with "USB Mode: USB-OTG (TinyUSB)" and "USB CDC On Boot: Enabled";
no Bluetooth library needed. Once it's a USB keyboard, flash it again by holding BOOT and tapping RESET.

## Pair and play

The neck rests dim blue until a host connects, then dim green.

1. On the phone or laptop, pair **Groovetaur Medium** in Bluetooth settings (or plug in the USB one). It asks for a
   PIN: **123456** unless you changed it. To use your own, set `PAIRING_PIN` near the top of the sketch (six digits)
   and flash it; anyone nearby can pair with a Groovetaur that still has the default.
   Its Bluetooth transmits at 0 dBm (`BLE_TX_POWER`, beside the PIN): plenty for a host a few metres away. Raise it
   (to +9) for more range, or lower it (to -12) to save battery.
2. Open [Groovehog Play](https://play.groovehog.com), go to **Your devices**, **Add a device**, and choose the
   Groovetaur Medium and the instrument it plays.

To make the Groovetaur forget every phone it has paired with, hold any neck key while pressing RESET; forget it on the
phone too, then pair again.

### A second Groovetaur

A page can't tell two keyboards apart, so a second one sends codes of its own. Before uploading, set
`#define FLASH_UNIT 2` near the top of the sketch: it pairs as "Groovetaur Medium 2", so both pair side by side. In
**Your devices**, choose its "… 2" model. Set it back to 1 for the next first unit.

## If something's off

- **Keys in the wrong places:** change `NECK_SLOT_OF_KEY`, which places each NeoKey key on the neck.
- **An encoder turns the wrong way:** flip `ENCODER_SIGN`.
- **Plucks in the wrong places:** change `PLUCK_OF_ELECTRODE`, which takes each touch pad as a pluck key.
- **A note missing from a big chord:** a keyboard reports six keys at once, so a seventh key held isn't sent until one
  is let go.

## Limits

- No velocity.
- At most 6 keys held at once.
- Keys go to the focused window: Play's tab must have focus, and not a text field.
- Bluetooth adds a little delay, about 10–20 ms.
- While paired, iOS hides its on-screen keyboard.

## Going back

Flashing replaces the app on the board, and the sketch never touches its stored settings (NVS). To be able to go back to
what was there, take a byte-for-byte copy first (the V2 has 8 MB):

```shell
esptool.py --port <port> read_flash 0 0x800000 groovetaur-medium-backup.bin
esptool.py --port <port> write_flash 0 groovetaur-medium-backup.bin     # to restore it
```

## Files

| File | |
| --- | --- |
| `groovetaur_medium.ino` | The sketch |
| `ble_keys.h` | A Bluetooth LE keyboard on NimBLE-Arduino, with the keys the Groovetaur sends |
| `hardware_model.h` | The key codes a first Medium sends, generated from Groovehog's hardware models |
| `hardware_model_unit2.h` | A second Medium's |
