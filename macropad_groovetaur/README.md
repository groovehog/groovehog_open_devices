# MacroPad Groovetaur

Turns an [Adafruit MacroPad RP2040](https://www.adafruit.com/product/5128) into a USB keyboard that plays
Groovehog Play's instruments, on a phone, tablet or laptop.

- **12 keys:** each sends a key code no laptop key sends (F13, F16 to F20 and the keypad's 0 to 5), so the
  MacroPad plays beside the computer keyboard. In Play you choose what they play.
- **Knob:** slides held notes along the scale. Press it to bend them instead; press again to go back.
- **Lights:** each row in one of Groovehog's colours, dim at rest and bright while held.
- **Screen:** a splash at start, then the knob's mode, its last turn, and the keys held.

## What to buy

An [Adafruit MacroPad RP2040](https://www.adafruit.com/product/5128), with switches and keycaps (the starter kit has
them), and a USB-C cable to the phone, tablet or laptop it plays. Nothing to build.

## Flash it (Arduino IDE)

1. **Board package:** in Settings, add
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json` to the
   additional boards URLs. Then in the Boards Manager install **Raspberry Pi Pico/RP2040/RP2350** (Earle F. Philhower).
2. **Board:** choose **Adafruit MacroPad RP2040**, with **USB Stack: Pico SDK**.
3. **Libraries** (Library Manager): **Adafruit SH110X** (say yes to Adafruit GFX and BusIO) and **Adafruit NeoPixel**.
4. **Open** `macropad_groovetaur.ino` (keep the folder's `.h` files beside it) and **upload**. The first time, hold the
   knob down while plugging the MacroPad in, so it shows up as `RPI-RP2`, and pick that as the port. After that,
   plain uploads work.

## Play it

1. Open [Groovehog Play](https://play.groovehog.com) and go to **Your devices**.
2. **Add a device:** choose the MacroPad, and what it plays: a neck on Keys (low notes at the bottom left), or the
   drums' pads.
3. Hold a key and turn the knob.

With nothing set up, the keys play nothing. To check the MacroPad itself, open a text field: the knob selects text
(Shift and the arrows).

### A second MacroPad

A page can't tell two keyboards apart, so a second MacroPad sends codes of its own. Before uploading, set
`#define FLASH_UNIT 2` near the top of the sketch; its splash then says "groovetaur 2". In **Your devices**, choose its
"… 2" model. Set it back to 1 for the next first unit.

### Laptop keys instead

`SEND_LAPTOP_KEYS = true` makes the keys send the letters of Play's on-screen keys (A S D, F G H, J K Q, W E R, from
the bottom up), which play its first 12 notes with nothing set up, but not beside the laptop's own keys.

## If something's off

- **The knob turns the wrong way:** set `KNOB_SIGN = -1`.
- **Too bright for a phone:** lower `BRIGHTNESS`.

## Limits

- No velocity.
- At most 6 keys held at once (a standard keyboard report).
- Keys go to the focused window: Play's tab must have focus, and not a text field.

## Going back

Upload another sketch, or hold the knob while plugging in and drag a UF2 (such as CircuitPython) onto `RPI-RP2`.

## Files

| File | |
| --- | --- |
| `macropad_groovetaur.ino` | The sketch |
| `hardware_model.h` | The key codes a first MacroPad sends, generated from Groovehog's hardware models |
| `hardware_model_unit2.h` | A second MacroPad's |
