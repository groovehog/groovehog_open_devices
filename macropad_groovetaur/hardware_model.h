// Macropad (adafruit_macropad): the keys its firmware sends, as Groovehog's pages read them.
// Generated from Groovehog's hardware models: don't edit it, it's replaced with each release.
#pragma once
#include <stdint.h>

#define HW_KEY(usage) ((uint8_t)((usage) + 136))
#define HW_MODEL_KEY "adafruit_macropad"
#define HW_MODEL_NAME "Macropad"
#define HW_UNIT 1
#define HW_MAX_USAGE 0x73

const uint8_t HW_KEY_ROWS = 4;
const uint8_t HW_KEY_COLUMNS = 3;
// The keys in the board's own order: top left first, along each row
const uint8_t HW_KEYS[12] = {
  HW_KEY(0x68) /* F13 */, HW_KEY(0x6B) /* F16 */, HW_KEY(0x6C) /* F17 */, HW_KEY(0x6D) /* F18 */,
  HW_KEY(0x6E) /* F19 */, HW_KEY(0x6F) /* F20 */, HW_KEY(0x62) /* Numpad0 */, HW_KEY(0x59) /* Numpad1 */,
  HW_KEY(0x5A) /* Numpad2 */, HW_KEY(0x5B) /* Numpad3 */, HW_KEY(0x5C) /* Numpad4 */, HW_KEY(0x5D) /* Numpad5 */
};
// The knob: turned right, turned left; then the same pressed
const uint8_t HW_KNOB_TURN[2] = {HW_KEY(0x4F) /* ArrowRight */, HW_KEY(0x50) /* ArrowLeft */};
const uint8_t HW_KNOB_PRESSED_TURN[2] = {HW_KEY(0x52) /* ArrowUp */, HW_KEY(0x51) /* ArrowDown */};
// Whether each knob detent holds Shift, telling its arrows from a Groovetaur's
#define HW_KNOB_SHIFT 1
