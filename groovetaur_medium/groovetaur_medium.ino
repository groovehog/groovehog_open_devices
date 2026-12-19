// Groovetaur as a keyboard, for playing Groovehog from a phone, tablet or laptop. A USB keyboard on an ESP32-S3
// (or S2) Feather; a Bluetooth keyboard on the ESP32 Feather V2, which has no native USB (the Medium's). It
// never touches the board's stored settings (NVS).
//
// The keys it sends are the Groovetaur Medium's in Groovehog's hardware models, through hardware_model.h,
// which that model generates (README.md). A first Medium sends codes no laptop key sends, so it plays beside
// the computer keyboard once set up in Play's "Your devices":
//   neck, 2 rows of 8      HW_NECK_KEYS
//   pluck pad, 12 keys     HW_PLUCK_KEYS, each electrode its own key; in Guitar mode 8 plucks the upper
//                          string and 11 the lower, the rest are silent
//   encoder 1              Up / Down         note bend
//   encoder 2              Right / Left      retune
// Play's "Your devices" lays it out from the same model: Keys mode (every key and pluck its own note) or Guitar
// mode (the neck frets, the strings' plucks sound them).
// FLASH_UNIT 2 (below) makes it a second Medium, "Groovetaur Medium 2": every key, pluck and encoder on codes no
// laptop key or first Medium sends (hardware_model_unit2.h), so it plays only what it's set up for.
// The Trill Hex slider is left out: a keyboard has no X, Y or pressure.
//
// USB (S3, S2): "USB Mode: USB-OTG (TinyUSB)", "USB CDC On Boot: Enabled" for the Serial log.
// Bluetooth (V2): the NimBLE-Arduino library (2.x), through ble_keys.h; it pairs as HW_MODEL_NAME ("Groovetaur
// Medium", or "Groovetaur Medium 2") with PAIRING_PIN (below). Its neck rests blue until a host connects, then green.
// Both: Adafruit seesaw, Adafruit MPR121.
//
// The parts are found on the I2C bus, not configured: each seesaw board answers with its product (NeoKey 1x4
// 4980, I2C rotary encoder 4991 or 5880), the MPR121 at 0x5A to 0x5D. NeoKeys and encoders are taken in address
// order. If keys come out in the wrong places, change NECK_SLOT_OF_KEY below; the Serial log prints what it found.

#if defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32S2)
#define GROOVETAUR_USB 1
#else
#define GROOVETAUR_USB 0
#endif

#include <Wire.h>
#if GROOVETAUR_USB
#include "USB.h"
#include "USBHIDKeyboard.h"
#else
#include "ble_keys.h"
#endif
#include "Adafruit_seesaw.h"
#include "Adafruit_NeoKey_1x4.h"
#include "seesaw_neopixel.h"
#include "Adafruit_MPR121.h"
// Bluetooth pairing PIN: the 6 digits a phone or laptop asks for the first time it pairs. Change it to
// your own (000000 to 999999), flash, and pair again; a host paired before keeps working until it forgets.
#define PAIRING_PIN 123456
// Bluetooth transmit power, in dBm: 0 is plenty for a host a few metres away and keeps the radio low for a
// device held against the body. The ESP32 takes -12 to +9 in steps of 3; more reaches further, less saves battery.
#define BLE_TX_POWER 0

// Which device this is: 1, or 2 for a second one beside the first, on codes of its own, so the
// two can play separate instruments (a page can't tell two keyboards apart by anything else). README.md.
#define FLASH_UNIT 1
#if FLASH_UNIT == 2
#include "hardware_model_unit2.h"
#else
#include "hardware_model.h"
#endif

#if GROOVETAUR_USB
USBHIDKeyboard Keyboard;
bool linked() { return true; }
#else
BleKeys Keyboard(HW_MODEL_NAME, PAIRING_PIN, BLE_TX_POWER);
bool linked() { return Keyboard.isConnected(); }
#endif

// ── The key map ──────────────────────────────────────────────────────────────────────────────────

// Where each NeoKey key (in the order the boards are found, 4 a board, by address) sits in HW_NECK_KEYS,
// which runs top row first. On the Medium the first two boards are the lower string, so they're the
// second row
const uint8_t NECK_SLOT_OF_KEY[] = {8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7};
const uint8_t NECK_KEY_COUNT = sizeof(NECK_SLOT_OF_KEY);
static_assert(NECK_KEY_COUNT == HW_NECK_ROWS * HW_NECK_COLUMNS, "NECK_SLOT_OF_KEY must cover the model's neck");

// Which pluck (of HW_PLUCK_KEYS, Studio's button index) each of the MPR121's 12 electrodes is: the same,
// as the generated firmware sends them. Change it if the pad is wired otherwise.
const uint8_t PLUCK_OF_ELECTRODE[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static_assert(HW_PLUCK_COUNT == 12, "hardware_model.h must be the Medium's, with its 12-key pluck pad");

// Each encoder's turn as keys, HW_ENCODER_KEYS: counting up, then counting down. As the generated
// firmware, which sends the seesaw's delta as rotary_delta, and Play's keys (Up and Right are +1:
// its encoder bank). A third encoder found is left out.
// Flip if an encoder turns the wrong way
const int8_t ENCODER_SIGN = 1;

// The neck's light when a key is down, at rest, and at rest with no host yet (Bluetooth, before pairing)
const uint32_t LIT = 0x00FF00;
const uint32_t REST = 0x000300;
const uint32_t WAITING = 0x000008;

// ── The parts ────────────────────────────────────────────────────────────────────────────────────

const uint16_t NEOKEY_PRODUCT = 4980;
// The encoder breakout alone (4991) or with its encoder fitted (5880)
bool isEncoderProduct(uint16_t product) { return product == 4991 || product == 5880; }
const uint8_t ENCODER_SWITCH = 24;
const uint8_t MAX_NEOKEYS = 4, MAX_ENCODERS = 4;

Adafruit_NeoKey_1x4 *neokeys[MAX_NEOKEYS];
uint8_t neokeyCount = 0;
uint8_t neckHeld[MAX_NEOKEYS] = {0};

Adafruit_seesaw *encoders[MAX_ENCODERS];
int32_t encoderAt[MAX_ENCODERS];
uint8_t encoderCount = 0;

Adafruit_MPR121 pluckMatrix;
bool hasPlucks = false;
uint16_t pluckTouched = 0;

bool answers(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

uint16_t seesawProduct(uint8_t address) {
  Adafruit_seesaw probe;
  if (!probe.begin(address)) return 0;
  return probe.getVersion() >> 16;
}

void addNeokey(uint8_t address) {
  if (neokeyCount >= MAX_NEOKEYS) return;
  Adafruit_NeoKey_1x4 *board = new Adafruit_NeoKey_1x4(address);
  if (!board->begin(address)) return;
  for (uint8_t i = 0; i < 4; i++) board->pixels.setPixelColor(i, linked() ? REST : WAITING);
  board->pixels.show();
  neokeys[neokeyCount++] = board;
  Serial.printf("NeoKey 1x4 at 0x%02X: neck keys %d to %d\n", address, (neokeyCount - 1) * 4, neokeyCount * 4 - 1);
}

void addEncoder(uint8_t address) {
  if (encoderCount >= MAX_ENCODERS) return;
  Adafruit_seesaw *board = new Adafruit_seesaw();
  if (!board->begin(address)) return;
  board->pinMode(ENCODER_SWITCH, INPUT_PULLUP);
  encoderAt[encoderCount] = board->getEncoderPosition();
  encoders[encoderCount++] = board;
  Serial.printf("Encoder at 0x%02X: encoder %d\n", address, encoderCount);
}

void findParts() {
  for (uint8_t address = 0x30; address <= 0x3F; address++) {
    if (!answers(address)) continue;
    uint16_t product = seesawProduct(address);
    if (product == NEOKEY_PRODUCT) addNeokey(address);
    else if (isEncoderProduct(product)) addEncoder(address);
    else Serial.printf("Seesaw 0x%02X: product %u, left alone\n", address, product);
  }
  for (uint8_t address = 0x5A; address <= 0x5D && !hasPlucks; address++) {
    if (answers(address) && pluckMatrix.begin(address)) {
      hasPlucks = true;
      Serial.printf("MPR121 at 0x%02X: the plucks\n", address);
    }
  }
}

// ── Each part's keys ─────────────────────────────────────────────────────────────────────────────

void neckKey(uint8_t index, bool down) {
  if (index >= NECK_KEY_COUNT) return;
  uint8_t key = HW_NECK_KEYS[NECK_SLOT_OF_KEY[index]];
  if (down) Keyboard.press(key);
  else Keyboard.release(key);
}

void readNeck() {
  for (uint8_t b = 0; b < neokeyCount; b++) {
    uint8_t held = neokeys[b]->read();
    uint8_t changed = held ^ neckHeld[b];
    if (!changed) continue;
    for (uint8_t i = 0; i < 4; i++) {
      if (!(changed & (1 << i))) continue;
      bool down = held & (1 << i);
      neckKey(b * 4 + i, down);
      neokeys[b]->pixels.setPixelColor(i, down ? LIT : (linked() ? REST : WAITING));
    }
    neokeys[b]->pixels.show();
    neckHeld[b] = held;
  }
}

void readEncoders() {
  for (uint8_t e = 0; e < encoderCount && e < HW_ENCODER_COUNT; e++) {
    int32_t at = encoders[e]->getEncoderPosition();
    int32_t turned = (at - encoderAt[e]) * ENCODER_SIGN;
    encoderAt[e] = at;
    // One tap a detent
    for (; turned > 0; turned--) Keyboard.write(HW_ENCODER_KEYS[e][0]);
    for (; turned < 0; turned++) Keyboard.write(HW_ENCODER_KEYS[e][1]);
  }
}

void pluck(uint8_t which, bool down) {
  if (down) Keyboard.press(HW_PLUCK_KEYS[which]);
  else Keyboard.release(HW_PLUCK_KEYS[which]);
}

void readPlucks() {
  if (!hasPlucks) return;
  uint16_t touched = pluckMatrix.touched();
  uint16_t changed = touched ^ pluckTouched;
  for (uint8_t i = 0; i < 12; i++) {
    if (changed & (1 << i)) pluck(PLUCK_OF_ELECTRODE[i], touched & (1 << i));
  }
  pluckTouched = touched;
}

// ── Start and run ────────────────────────────────────────────────────────────────────────────────

void setup() {
  Serial.begin(115200);
  Keyboard.begin();
#if GROOVETAUR_USB
  USB.begin();
#endif
  Wire.begin();
  delay(500);
  findParts();
  forgetPairingsIfAsked();
  Serial.printf("%s: %d neck keys, %d encoders, plucks %s\n", HW_MODEL_NAME, neokeyCount * 4, encoderCount,
                hasPlucks ? "on" : "not found");
}

// Held at start, any neck key forgets every phone the Groovetaur has paired with: a phone that forgot the
// Groovetaur while the Groovetaur kept its key connects, then drops
bool anyNeckKeyHeld() {
  for (uint8_t b = 0; b < neokeyCount; b++) {
    if (neokeys[b]->read()) return true;
  }
  return false;
}

void forgetPairingsIfAsked() {
#if !GROOVETAUR_USB
  Serial.printf("Pairings kept: %d\n", Keyboard.pairings());
  if (!anyNeckKeyHeld()) return;
  Keyboard.forgetPairings();
  Serial.println("Forgot every pairing");
#endif
}

// The neck at rest in blue while no host is connected (Bluetooth), green once one is; keys held are left lit
bool wasLinked = true;

void showLink() {
  bool now = linked();
  if (now == wasLinked) return;
  wasLinked = now;
  Serial.println(now ? "Connected" : "Not connected: advertising");
  for (uint8_t b = 0; b < neokeyCount; b++) {
    for (uint8_t i = 0; i < 4; i++) {
      if (!(neckHeld[b] & (1 << i))) neokeys[b]->pixels.setPixelColor(i, now ? REST : WAITING);
    }
    neokeys[b]->pixels.show();
  }
}

void loop() {
  showLink();
  readNeck();
  readEncoders();
  readPlucks();
  delay(2);
}
