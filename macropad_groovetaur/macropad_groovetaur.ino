// Groovehog Groovetaur on an Adafruit MacroPad RP2040. A USB keyboard that plays Groovehog Play's keys on
// whichever site is open, as the Groovetaur Medium's sketch does (../groovetaur_medium).
//
// The 12 keys send the MacroPad's codes in Groovehog's hardware models, F13 and F16 to F20 and the keypad's
// 0 to 5 (not F14 or F15: macOS dims the screen with them), through hardware_model.h, which that model
// generates (README.md). No laptop key sends them, so the MacroPad plays beside the computer keyboard, set up in Play's "Your
// devices" ("Add a device"): a neck (low notes bottom left) on Keys, or the drums' pads. With nothing saved,
// these keys play nothing.
//
// FLASH_UNIT 2 (below) makes it a second MacroPad: its keys and knob on codes no first MacroPad, Groovetaur or
// laptop key sends (hardware_model_unit2.h), so it can play the drums while a first one plays the keys.
// Its splash says "groovetaur 2".
//
// SEND_LAPTOP_KEYS true sends the Groovetaur's laptop keys instead, which play
// on any site with nothing saved (a signed-out groovehog.com visitor too) but not beside the laptop's:
//
//   W E R        top
//   J K Q
//   F G H
//   A S D        bottom: the lowest notes, steps 0 to 11 from here up
//
// The knob slides held notes along the scale (Right and Left arrows); pressed, it bends them instead
// (Up and Down), and pressed again goes back to slide. Play acts on the arrows only while a note is held. A first
// MacroPad holds Shift with each (HW_KNOB_SHIFT), so Play tells its arrows from a Groovetaur's.
//
// Board: "Adafruit MacroPad RP2040" from the Raspberry Pi Pico/RP2040 core (Earle Philhower), USB Stack
// "Pico SDK". Libraries: Adafruit SH110X (brings Adafruit GFX), Adafruit NeoPixel. README.md beside this.

#include <Adafruit_NeoPixel.h>
#include <Adafruit_SH110X.h>
#include <Keyboard.h>
// Which device this is: 1, or 2 for a second one beside the first, on codes of its own, so the
// two can play separate instruments (a page can't tell two keyboards apart by anything else). README.md.
#define FLASH_UNIT 1
#if FLASH_UNIT == 2
#include "hardware_model_unit2.h"
#else
#include "hardware_model.h"
#endif

// ── The key map ──────────────────────────────────────────────────────────────────────────────────

const bool SEND_LAPTOP_KEYS = false;

// Each key's laptop letter, by MacroPad key (0 is top left, 11 bottom right), for SEND_LAPTOP_KEYS
const char LAPTOP_KEYS[12] = {'w', 'e', 'r', 'j', 'k', 'q', 'f', 'g', 'h', 'a', 's', 'd'};
static_assert(HW_KEY_ROWS * HW_KEY_COLUMNS == 12, "hardware_model.h must be the MacroPad's");

uint8_t keyCode(uint8_t key) { return SEND_LAPTOP_KEYS ? LAPTOP_KEYS[key] : HW_KEYS[key]; }

// The key's step on a neck laid out from the bottom left (0 for the bottom left, 11 for the top right)
uint8_t stepOf(uint8_t key) { return (HW_KEY_ROWS - 1 - key / HW_KEY_COLUMNS) * HW_KEY_COLUMNS + key % HW_KEY_COLUMNS; }

// The knob's modes: its name on screen, and its keys for a clockwise and a counter-clockwise detent
struct KnobMode {
  const char *name;
  uint8_t clockwise;
  uint8_t counter;
};
const KnobMode SLIDE = {"Slide", HW_KNOB_TURN[0], HW_KNOB_TURN[1]};
const KnobMode BEND = {"Bend", HW_KNOB_PRESSED_TURN[0], HW_KNOB_PRESSED_TURN[1]};
// Flip if the knob turns the wrong way
const int8_t KNOB_SIGN = 1;

// Groovehog's family colours, one a row, bottom row first
const uint32_t ROW_COLOURS[4] = {0x26D9C2, 0xEAB515, 0xEC7513, 0x8726D9};
const uint8_t REST_LEVEL = 16;   // of 255
const uint8_t BRIGHTNESS = 80;   // of 255: the phone powers the pad, so the lights stay modest

const uint16_t SPLASH_MS = 2000;
const uint8_t TAP_MS = 8;
const uint8_t DEBOUNCE_MS = 5;

// ── The parts ────────────────────────────────────────────────────────────────────────────────────

Adafruit_NeoPixel pixels(12, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);
Adafruit_SH1106G display(128, 64, &SPI1, OLED_DC, OLED_RST, OLED_CS);
// The knob, read here rather than through a library: each change of its two pins steps a quarter of a
// detent, by Gray code (the table: the pins' last two states, 4 bits, to -1, 0 or +1)
const int8_t QUARTER_STEPS[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
volatile int32_t knobQuarters = 0;
volatile uint8_t knobPins = 0;

uint8_t readKnobPins() { return (digitalRead(PIN_ROTA) << 1) | digitalRead(PIN_ROTB); }

void tickEncoder() {
  knobPins = ((knobPins << 2) | readKnobPins()) & 0x0F;
  knobQuarters += QUARTER_STEPS[knobPins];
}

// Whole detents turned since start (an arithmetic shift, so a quarter either side of 0 rounds the same way)
long knobPosition() {
  noInterrupts();
  int32_t quarters = knobQuarters;
  interrupts();
  return quarters >> 2;
}

bool held[12] = {false};
const KnobMode *mode = &SLIDE;
long knobAt = 0;
int lastTurn = 0;
bool knobWasDown = false;
uint32_t knobChangedAt = 0;

// ── Lights ───────────────────────────────────────────────────────────────────────────────────────

// The key's row counted from the bottom: 0 for A S D, 3 for W E R
uint8_t rowOf(uint8_t key) { return 3 - key / 3; }

uint32_t scaled(uint32_t colour, uint8_t level) {
  uint8_t red = ((colour >> 16) & 0xFF) * level / 255;
  uint8_t green = ((colour >> 8) & 0xFF) * level / 255;
  uint8_t blue = (colour & 0xFF) * level / 255;
  return pixels.Color(red, green, blue);
}

void light(uint8_t key, bool on) {
  pixels.setPixelColor(key, scaled(ROW_COLOURS[rowOf(key)], on ? 255 : REST_LEVEL));
}

void restAll() {
  for (uint8_t key = 0; key < 12; key++) light(key, false);
  pixels.show();
}

// The splash's lights: each row in its colour, bottom up, then down to rest
void sweep() {
  for (uint8_t row = 0; row < 4; row++) {
    for (uint8_t key = 0; key < 12; key++) {
      if (rowOf(key) == row) light(key, true);
    }
    pixels.show();
    delay(150);
  }
  delay(300);
  restAll();
}

// ── Screen ───────────────────────────────────────────────────────────────────────────────────────

void centred(const char *words, uint8_t size, int16_t y) {
  display.setTextSize(size);
  int16_t x = (128 - (int16_t)strlen(words) * 6 * size) / 2;
  display.setCursor(x < 0 ? 0 : x, y);
  display.print(words);
}

void splash() {
  display.clearDisplay();
  centred("GROOVEHOG", 2, 16);
  centred(HW_UNIT == 2 ? "groovetaur 2" : "groovetaur", 1, 40);
  display.display();
  sweep();
  delay(SPLASH_MS > 900 ? SPLASH_MS - 900 : 0);
}

// The knob's mode with its last turn, a hint, and the keys held
void showScreen() {
  char line[24];
  display.clearDisplay();
  centred("GROOVEHOG", 1, 0);
  snprintf(line, sizeof(line), "%s%s", mode->name, lastTurn > 0 ? " >" : (lastTurn < 0 ? " <" : ""));
  centred(line, 2, 16);
  centred(mode == &SLIDE ? "press knob: bend" : "press knob: slide", 1, 38);
  uint8_t at = 0;
  for (uint8_t key = 0; key < 12 && at < sizeof(line) - 4; key++) {
    if (!held[key]) continue;
    at += snprintf(line + at, sizeof(line) - at, "%u ", stepOf(key) + 1);
  }
  line[at] = '\0';
  centred(at ? line : "play a key", 1, 54);
  display.display();
}

// ── Play ─────────────────────────────────────────────────────────────────────────────────────────

// Keys 0 to 11 are on pins 1 to 12, low while pressed
bool keyDown(uint8_t key) { return digitalRead(key + 1) == LOW; }

bool readNeck() {
  bool changed = false;
  for (uint8_t key = 0; key < 12; key++) {
    bool down = keyDown(key);
    if (down == held[key]) continue;
    held[key] = down;
    if (down) Keyboard.press(keyCode(key));
    else Keyboard.release(keyCode(key));
    light(key, down);
    changed = true;
  }
  if (changed) pixels.show();
  return changed;
}

// A knob detent, with Shift held for a first MacroPad (HW_KNOB_SHIFT), so a page tells its arrows from a
// Groovetaur's encoders
void tap(uint8_t key) {
  if (HW_KNOB_SHIFT) Keyboard.press(KEY_LEFT_SHIFT);
  Keyboard.press(key);
  delay(TAP_MS);
  Keyboard.release(key);
  if (HW_KNOB_SHIFT) Keyboard.release(KEY_LEFT_SHIFT);
}

bool readKnob() {
  long now = knobPosition();
  long detents = (now - knobAt) * KNOB_SIGN;
  knobAt = now;
  if (detents == 0) return false;
  lastTurn = detents > 0 ? 1 : -1;
  for (; detents > 0; detents--) tap(mode->clockwise);
  for (; detents < 0; detents++) tap(mode->counter);
  return true;
}

// The knob's press switches slide and bend, once a press, debounced
bool readKnobPress() {
  bool down = digitalRead(PIN_SWITCH) == LOW;
  if (down == knobWasDown || millis() - knobChangedAt < DEBOUNCE_MS * 4) return false;
  knobWasDown = down;
  knobChangedAt = millis();
  if (!down) return false;
  mode = (mode == &SLIDE) ? &BEND : &SLIDE;
  lastTurn = 0;
  return true;
}

// ── Start and run ────────────────────────────────────────────────────────────────────────────────

void setup() {
  pinMode(PIN_SPEAKER_ENABLE, OUTPUT);
  digitalWrite(PIN_SPEAKER_ENABLE, LOW);
  for (uint8_t pin = 0; pin <= 12; pin++) pinMode(pin, INPUT_PULLUP);  // the knob's switch, then the keys
  pinMode(PIN_ROTA, INPUT_PULLUP);
  pinMode(PIN_ROTB, INPUT_PULLUP);
  knobPins = readKnobPins();
  attachInterrupt(digitalPinToInterrupt(PIN_ROTA), tickEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ROTB), tickEncoder, CHANGE);
  pixels.begin();
  pixels.setBrightness(BRIGHTNESS);
  display.begin(0, true);
  display.setTextColor(SH110X_WHITE);
  display.setTextWrap(false);
  Keyboard.begin();
  splash();
  knobAt = knobPosition();
  showScreen();
}

void loop() {
  bool neck = readNeck();
  bool knob = readKnob();
  bool press = readKnobPress();
  if (neck || knob || press) showScreen();
  delay(DEBOUNCE_MS);
}
