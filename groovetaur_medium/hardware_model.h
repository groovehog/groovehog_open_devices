// Groovetaur Medium (groovetaur_medium): the keys its firmware sends, as Groovehog's pages read them.
// Generated from Groovehog's hardware models: don't edit it, it's replaced with each release.
#pragma once
#include <stdint.h>

#define HW_KEY(usage) ((uint8_t)((usage) + 136))
#define HW_MODEL_KEY "groovetaur_medium"
#define HW_MODEL_NAME "Groovetaur Medium"
#define HW_UNIT 1
#define HW_MAX_USAGE 0x73

const uint8_t HW_NECK_ROWS = 2;
const uint8_t HW_NECK_COLUMNS = 8;
// The neck, top row as drawn first (the highest string), left to right
const uint8_t HW_NECK_KEYS[16] = {
  HW_KEY(0x26) /* Digit9 */, HW_KEY(0x27) /* Digit0 */, HW_KEY(0x35) /* Backquote */, HW_KEY(0x2D) /* Minus */,
  HW_KEY(0x30) /* BracketRight */, HW_KEY(0x31) /* Backslash */, HW_KEY(0x34) /* Quote */, HW_KEY(0x36) /* Comma */,
  HW_KEY(0x37) /* Period */, HW_KEY(0x38) /* Slash */, HW_KEY(0x5E) /* Numpad6 */, HW_KEY(0x5F) /* Numpad7 */,
  HW_KEY(0x60) /* Numpad8 */, HW_KEY(0x61) /* Numpad9 */, HW_KEY(0x63) /* NumpadDecimal */, HW_KEY(0x57) /* NumpadAdd */
};
const uint8_t HW_PLUCK_COUNT = 12;
const uint8_t HW_PLUCK_KEYS[12] = {
  HW_KEY(0x56) /* NumpadSubtract */, HW_KEY(0x55) /* NumpadMultiply */, HW_KEY(0x54) /* NumpadDivide */, HW_KEY(0x58) /* NumpadEnter */,
  HW_KEY(0x67) /* NumpadEqual */, HW_KEY(0x12) /* KeyO */, HW_KEY(0x13) /* KeyP */, HW_KEY(0x0F) /* KeyL */,
  HW_KEY(0x1D) /* KeyZ */, HW_KEY(0x1B) /* KeyX */, HW_KEY(0x06) /* KeyC */, HW_KEY(0x19) /* KeyV */
};
// Each encoder: turned up, turned down (bend, then retune)
const uint8_t HW_ENCODER_COUNT = 2;
const uint8_t HW_ENCODER_KEYS[2][2] = {{HW_KEY(0x52) /* ArrowUp */, HW_KEY(0x51) /* ArrowDown */}, {HW_KEY(0x4F) /* ArrowRight */, HW_KEY(0x50) /* ArrowLeft */}};
