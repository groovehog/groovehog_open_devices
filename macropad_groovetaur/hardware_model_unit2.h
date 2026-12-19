// Macropad 2 (adafruit_macropad): the keys its firmware sends, as Groovehog's pages read them.
// Generated from Groovehog's hardware models: don't edit it, it's replaced with each release.
#pragma once
#include <stdint.h>

#define HW_KEY(usage) ((uint8_t)((usage) + 136))
#define HW_MODEL_KEY "adafruit_macropad"
#define HW_MODEL_NAME "Macropad 2"
#define HW_UNIT 2
#define HW_MAX_USAGE 0x73

const uint8_t HW_KEY_ROWS = 4;
const uint8_t HW_KEY_COLUMNS = 3;
// The keys in the board's own order: top left first, along each row
const uint8_t HW_KEYS[12] = {
  HW_KEY(0x31) /* Backslash */, HW_KEY(0x34) /* Quote */, HW_KEY(0x36) /* Comma */, HW_KEY(0x37) /* Period */,
  HW_KEY(0x38) /* Slash */, HW_KEY(0x5E) /* Numpad6 */, HW_KEY(0x5F) /* Numpad7 */, HW_KEY(0x60) /* Numpad8 */,
  HW_KEY(0x61) /* Numpad9 */, HW_KEY(0x63) /* NumpadDecimal */, HW_KEY(0x57) /* NumpadAdd */, HW_KEY(0x56) /* NumpadSubtract */
};
// The knob: turned right, turned left; then the same pressed
const uint8_t HW_KNOB_TURN[2] = {HW_KEY(0x55) /* NumpadMultiply */, HW_KEY(0x54) /* NumpadDivide */};
const uint8_t HW_KNOB_PRESSED_TURN[2] = {HW_KEY(0x58) /* NumpadEnter */, HW_KEY(0x67) /* NumpadEqual */};
// Whether each knob detent holds Shift, telling its arrows from a Groovetaur's
#define HW_KNOB_SHIFT 0
