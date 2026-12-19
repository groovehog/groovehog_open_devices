// A Bluetooth LE keyboard on NimBLE-Arduino 2.x, with the few keys the Groovetaur sends. It replaces the
// ESP32 BLE Keyboard library (T-vK), whose pairing Android dropped after a few seconds on ESP32 core 3.x
// Same calls as the USB keyboard: begin, press, release, write.
#pragma once

#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

// Arduino's names for the arrows, as the USB keyboard has them
#define KEY_RIGHT_ARROW 0xD7
#define KEY_LEFT_ARROW 0xD8
#define KEY_DOWN_ARROW 0xD9
#define KEY_UP_ARROW 0xDA

// A boot keyboard: modifiers, a reserved byte, then up to six keys held. Keys run to usage 0x73 (F24), so
// F13 and up and the keypad reach the host (the codes in Groovehog's hardware models)
static const uint8_t KEYBOARD_REPORT_MAP[] = {
  0x05, 0x01, 0x09, 0x06, 0xA1, 0x01, 0x85, 0x01,                          // keyboard, report 1
  0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7, 0x15, 0x00, 0x25, 0x01,              // modifiers
  0x75, 0x01, 0x95, 0x08, 0x81, 0x02,
  0x95, 0x01, 0x75, 0x08, 0x81, 0x01,                                      // reserved
  0x95, 0x06, 0x75, 0x08, 0x15, 0x00, 0x25, 0x73, 0x05, 0x07, 0x19, 0x00,  // six keys
  0x29, 0x73, 0x81, 0x00,
  0xC0,
};

// The HID usage for each key the Groovetaur sends; 0 for any other. As Arduino's keyboards, a key of 136 and up
// is a raw usage plus 136 (hardware_model.h's HW_KEY, and the arrows above)
inline uint8_t usageOf(uint8_t key) {
  if (key >= 136) return key - 136;
  if (key >= 'a' && key <= 'z') return 0x04 + (key - 'a');
  switch (key) {
    case '[': return 0x2F;
    case ';': return 0x33;
    default: return 0;
  }
}

class BleKeys : public NimBLEServerCallbacks {
 public:
  BleKeys(const char *name, uint32_t pin, int8_t txPower = 0) : name(name), pin(pin % 1000000), txPower(txPower) {}

  void begin() {
    NimBLEDevice::init(name);
    NimBLEDevice::setPower(txPower);
    // Bond, with the PIN (a host types it; the board shows it nowhere, so it's fixed), secure connections
    NimBLEDevice::setSecurityAuth(true, true, true);
    NimBLEDevice::setSecurityIOCap(BLE_HS_IO_DISPLAY_ONLY);
    NimBLEDevice::setSecurityPasskey(pin);
    NimBLEServer *server = NimBLEDevice::createServer();
    server->setCallbacks(this);
    server->advertiseOnDisconnect(true);
    NimBLEHIDDevice *hid = new NimBLEHIDDevice(server);
    input = hid->getInputReport(1);
    hid->setManufacturer("Groovehog");
    hid->setPnp(0x02, 0xE502, 0xA111, 0x0210);
    hid->setHidInfo(0x00, 0x01);
    hid->setReportMap((uint8_t *)KEYBOARD_REPORT_MAP, sizeof(KEYBOARD_REPORT_MAP));
    hid->startServices();
    hid->setBatteryLevel(100);
    NimBLEAdvertising *advertising = NimBLEDevice::getAdvertising();
    advertising->setAppearance(0x03C1);  // keyboard
    advertising->addServiceUUID(hid->getHidService()->getUUID());
    advertising->setName(name);
    advertising->enableScanResponse(true);
    advertising->start();
  }

  bool isConnected() { return connected; }
  int pairings() { return NimBLEDevice::getNumBonds(); }
  void forgetPairings() { NimBLEDevice::deleteAllBonds(); }

  void press(uint8_t key) {
    uint8_t usage = usageOf(key);
    if (!usage || holds(usage)) return;
    for (uint8_t i = 2; i < 8; i++) {
      if (report[i] == 0) {
        report[i] = usage;
        break;
      }
    }
    send();
  }

  void release(uint8_t key) {
    uint8_t usage = usageOf(key);
    for (uint8_t i = 2; i < 8; i++) {
      if (report[i] == usage) report[i] = 0;
    }
    send();
  }

  void write(uint8_t key) {
    press(key);
    delay(8);
    release(key);
  }

  void onConnect(NimBLEServer *server, NimBLEConnInfo &info) override { connected = true; }

  void onDisconnect(NimBLEServer *server, NimBLEConnInfo &info, int reason) override {
    connected = false;
    memset(report, 0, sizeof(report));
    Serial.printf("Dropped, reason 0x%X\n", reason);
  }

  // The PIN a host asks for, as this board would show it if it had a screen
  uint32_t onPassKeyDisplay() override { return pin; }

  void onAuthenticationComplete(NimBLEConnInfo &info) override {
    Serial.printf("Paired: %s, %s\n", info.isEncrypted() ? "encrypted" : "not encrypted",
                  info.isBonded() ? "bonded" : "not bonded");
  }

 private:
  const char *name;
  uint32_t pin;
  int8_t txPower;
  NimBLECharacteristic *input = nullptr;
  bool connected = false;
  uint8_t report[8] = {0};

  bool holds(uint8_t usage) {
    for (uint8_t i = 2; i < 8; i++) {
      if (report[i] == usage) return true;
    }
    return false;
  }

  void send() {
    if (!connected || !input) return;
    input->setValue(report, sizeof(report));
    input->notify();
  }
};
