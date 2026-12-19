// Groovetaur Medium 2 (groovetaur_medium): the keys its firmware sends, as Groovehog's pages read them.
// Generated from Groovehog's hardware models: don't edit it, it's replaced with each release.
#pragma once
#include <stdint.h>

#define HW_KEY(usage) ((uint8_t)((usage) + 136))
#define HW_MODEL_KEY "groovetaur_medium"
#define HW_MODEL_NAME "Groovetaur Medium 2"
#define HW_UNIT 2
#define HW_MAX_USAGE 0x73

const uint8_t HW_NECK_ROWS = 2;
const uint8_t HW_NECK_COLUMNS = 8;
// The neck, top row as drawn first (the highest string), left to right
const uint8_t HW_NECK_KEYS[16] = {
  HW_KEY(0x14) /* KeyQ */, HW_KEY(0x1A) /* KeyW */, HW_KEY(0x08) /* KeyE */, HW_KEY(0x15) /* KeyR */,
  HW_KEY(0x17) /* KeyT */, HW_KEY(0x1C) /* KeyY */, HW_KEY(0x18) /* KeyU */, HW_KEY(0x0C) /* KeyI */,
  HW_KEY(0x04) /* KeyA */, HW_KEY(0x16) /* KeyS */, HW_KEY(0x07) /* KeyD */, HW_KEY(0x09) /* KeyF */,
  HW_KEY(0x0A) /* KeyG */, HW_KEY(0x0B) /* KeyH */, HW_KEY(0x0D) /* KeyJ */, HW_KEY(0x0E) /* KeyK */
};
const uint8_t HW_PLUCK_COUNT = 12;
const uint8_t HW_PLUCK_KEYS[12] = {
  HW_KEY(0x1E) /* Digit1 */, HW_KEY(0x1F) /* Digit2 */, HW_KEY(0x20) /* Digit3 */, HW_KEY(0x21) /* Digit4 */,
  HW_KEY(0x22) /* Digit5 */, HW_KEY(0x23) /* Digit6 */, HW_KEY(0x24) /* Digit7 */, HW_KEY(0x25) /* Digit8 */,
  HW_KEY(0x2F) /* BracketLeft */, HW_KEY(0x2E) /* Equal */, HW_KEY(0x05) /* KeyB */, HW_KEY(0x33) /* Semicolon */
};
// Each encoder: turned up, turned down (bend, then retune)
const uint8_t HW_ENCODER_COUNT = 2;
const uint8_t HW_ENCODER_KEYS[2][2] = {{HW_KEY(0x52) /* ArrowUp */, HW_KEY(0x51) /* ArrowDown */}, {HW_KEY(0x4F) /* ArrowRight */, HW_KEY(0x50) /* ArrowLeft */}};
