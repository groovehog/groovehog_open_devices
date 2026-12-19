# Groovehog Open Devices

Firmware for the hardware that interacts with [Groovehog](https://groovehog.com), the music site where you play along with
public domain compositions and your own instruments on [Groovehog Play](https://play.groovehog.com) and [Groovehog Studio](https://studio.groovehog.com) (Studio Coming soon, Play free and open only to Gmail users at this time).

Each sketch makes a device into a keyboard that sends codes of its own. In
[Groovehog Play](https://play.groovehog.com)'s **Your devices** you add the device and choose what it plays, and it
plays beside the computer keyboard, on a phone, tablet or laptop.

| Device | Folder | Connects by |
| --- | --- | --- |
| [Adafruit MacroPad RP2040](https://www.adafruit.com/product/5128): 12 keys, a knob, a screen | [`macropad_groovetaur/`](macropad_groovetaur/) | USB |
| Groovetaur Medium: a 16-key neck, a 12-key pluck pad, two encoders | [`groovetaur_medium/`](groovetaur_medium/) | Bluetooth (ESP32 Feather V2) or USB (ESP32-S3/S2 Feather) |

Each folder's README says how to flash it with the Arduino IDE and set it up in Play.

## Two of the same

A page can't tell two keyboards apart, so each sketch has a `FLASH_UNIT` setting: a second device of a model, flashed
with `FLASH_UNIT 2`, sends codes no first one does, and Play lists it as the model's "… 2".

## The key codes

Each folder's `hardware_model.h` (and `hardware_model_unit2.h`) holds the codes the device sends, generated from the
hardware models Groovehog's pages read. Don't edit them: they're replaced with each release of this repository.

## License

MIT, in [LICENSE](LICENSE). The sketches use Adafruit's libraries and NimBLE-Arduino, under their own licenses.
