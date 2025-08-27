#pragma once
#include "KeyFunction.h"
#include <bluefruit.h>

class Bluetooth {
  BLEDis bledis;
  BLEHidAdafruit blehid;

  uint8_t pressedCount = 0;
  uint8_t keycodes[6] = {};
  uint8_t modifier = {};
  uint16_t consumerKey = 0;
  uint8_t buttons = 0;
  int8_t mouseX = 0;
  int8_t mouseY = 0;
  int8_t scroll = 0;
  uint8_t lastKeycodes[6] = {};
  uint8_t lastModifier = {};
  uint16_t lastConsumerKey = 0;
  uint32_t lastReportSendTime;
  uint8_t lastButtons = 0;
public:
  void Begin();
  void PressKey(KeyFunction key);
  void SendRaport();
  void Disconnect();
  void Reconnect();
  bool IsConnected() const;
  bool IsSearching() const;
  int GetState() const;
private:
  void _RapportSend();
};
static Bluetooth bluetooth;

void Bluetooth::Begin() {
  Bluefruit.begin();

#ifdef LEFT_SIDE
  Bluefruit.setName("BLE_Keyboard_L");
#else
  Bluefruit.setName("BLE_Keyboard_R");
#endif
  bledis.setManufacturer("Adafruit");
  bledis.begin();

  blehid.begin();
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.setTxPower(0);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
  Bluefruit.Advertising.addName();
  Bluefruit.Advertising.addService(blehid);
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.start();
}

void Bluetooth::PressKey(KeyFunction key) {
  if (IsHIDModifier(key)) {
    modifier |= key - KeyFunction::LAST_HID_MAPPED;
    return;
  }

  if (IsConsumerKey(key)) {
    consumerKey = key;
    return;
  }

  if (IsMouseKey(key)) {
    int m = 14;
    int c = KeyFunction::MOD_LCTRL - KeyFunction::LAST_HID_MAPPED;
    int a = KeyFunction::MOD_LSHIFT - KeyFunction::LAST_HID_MAPPED;
    if((lastModifier & c) == c) m *= 1.8;
    if((lastModifier & a) == a) m *= 0.35;
    const int s = 1;
    switch (key) {
      case KeyFunction::MOUSE_LEFT: mouseX -= m; break;
      case KeyFunction::MOUSE_RIGHT: mouseX += m; break;
      case KeyFunction::MOUSE_UP: mouseY -= m; break;
      case KeyFunction::MOUSE_DOWN: mouseY += m; break;
      case KeyFunction::MOUSE_B1: buttons |= 1; break;
      case KeyFunction::MOUSE_B2: buttons |= 2; break;
      case KeyFunction::MOUSE_B3: buttons |= 4; break;
      case KeyFunction::SCROLL_DOWN: scroll -= s; break;
      case KeyFunction::SCROLL_UP: scroll += s; break;
    }
    return;
  }

  if (IsShiftedCharacter(key)) {
    key = GetShiftCharacterKey(key);
    modifier |= KeyFunction::MOD_LSHIFT - KeyFunction::LAST_HID_MAPPED;
  }

  if (!IsHIDMapped(key)) return;

  for (int i = 0; i < 6; i++) {
    if (keycodes[i] == 0) break;
    if (keycodes[i] == key) return;
  }

  keycodes[pressedCount++ % 6] = key;
}

void Bluetooth::SendRaport() {
  bool equal = true;
  for (int i = 0; i < 6; i++) {
    if (lastKeycodes[i] != keycodes[i]) {
      equal = false;
      break;
    }
  }

  equal = equal && (lastModifier == modifier);
  if (!equal) {
    blehid.keyboardReport(modifier, keycodes);
    // for (int i = 0; i < 6; i++) Serial.print(keycodes[i]);
    // Serial.print('\n');
    for (int i = 0; i < 6; i++) lastKeycodes[i] = keycodes[i];
    lastModifier = modifier;
  }

  if (consumerKey != lastConsumerKey) {
    blehid.consumerReport(consumerKey);
    lastConsumerKey = consumerKey;
  }

  if (buttons != lastButtons || mouseX != 0 || mouseY != 0 || scroll != 0) {
    blehid.mouseReport(buttons, mouseX, mouseY, scroll);
    lastButtons = buttons;
  }

  for (int i = 0; i < 6; i++) keycodes[i] = 0;
  pressedCount = 0;
  modifier = 0;
  consumerKey = 0;
  buttons = 0;
  mouseX = 0;
  mouseY = 0;
  scroll = 0;
}

void Bluetooth::Disconnect() {
  Bluefruit.Advertising.restartOnDisconnect(false);
  Bluefruit.Advertising.stop();
  uint8_t c = Bluefruit.connected();
  uint16_t handles[6];
  Bluefruit.getConnectedHandles(handles, c);
  for (int i = 0; i < c; i++) {
    Bluefruit.disconnect(handles[i]);
  }
}

void Bluetooth::Reconnect() {
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.start();
}

bool Bluetooth::IsConnected() const {
  return Bluefruit.connected();
}

bool Bluetooth::IsSearching() const {
  return Bluefruit.Advertising.isRunning();
}

int Bluetooth::GetState() const {
  return IsConnected() | (IsSearching() << 1);
}