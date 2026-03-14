#pragma once
#include "KeyFunction.h"
#include <bluefruit.h>
#include "Menu.h"

class Bluetooth {
  BLEDis bledis;
  BLEHidAdafruit blehid;

  // uint8_t pressedCount = 0;
  // uint8_t keycodes[6] = {};
  // uint8_t modifier = {};
  // uint16_t consumerKey = 0;
  // uint8_t buttons = 0;
  // int8_t mouseX = 0;
  // int8_t mouseY = 0;
  // int8_t scroll = 0;
  // uint8_t lastKeycodes[6] = {};
  // uint8_t lastModifier = {};
  // uint16_t lastConsumerKey = 0;
  // uint8_t lastButtons = 0;
  bool isOn = true;
public:
  void TurnOff();
  void TurnOn();
  bool IsOn();
  void Begin();
  void SendRaport();
  void Disconnect();
  void Reconnect();
  bool IsConnected() const;
  bool IsSearching() const;
  int GetState() const;
};
static Bluetooth bluetooth;

void Bluetooth::TurnOff() {
  isOn = false;
  Disconnect();
}

void Bluetooth::TurnOn() {
  isOn = true;
  Reconnect();
}

bool Bluetooth::IsOn() {
  return isOn;
}

void Bluetooth::Begin() {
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
  Bluefruit.Advertising.setFastTimeout(menu.GetValue(Menu::Option::BltFastConnectionTimeout));
  Bluefruit.Periph.setConnInterval(menu.GetValue(Menu::Option::ConnIntervalMin), menu.GetValue(Menu::Option::ConnIntervalMax));
  Bluefruit.Periph.setConnSlaveLatency(menu.GetValue(Menu::Option::ConnSlaveLatency));
  Bluefruit.Periph.setConnSupervisionTimeout(menu.GetValue(Menu::Option::ConnSupervisionTimeout));
  Bluefruit.Advertising.start(menu.GetValue(Menu::Option::BltConnectionTimeout));
}

void Bluetooth::SendRaport() {
  if(isOn && !IsConnected() && !IsSearching() && (hid.pressedCount + hid.modifier + hid.consumerKey + hid.buttons != 0 ))
    Reconnect();
    
  if (!isOn) return;

  if (!hid.IsEqual())
    blehid.keyboardReport(hid.modifier, hid.keycodes);

  if (!hid.IsConsumerEqual())
    blehid.consumerReport(hid.consumerKey);

  if (!hid.IsMouseEqual())
    blehid.mouseReport(hid.buttons, hid.mouseX, hid.mouseY, hid.scroll);

  // const int retransmitTimeout = 150;
  // const int retransmitTimes = 1;
  // const int mergeTimeOut = 50;
  // static int lastReport = millis();
  // static int retransmitCounter = 0;

  // pressedCount = hid.pressedCount;
  // for (int i = 0; i < 6; i++) keycodes[i] = hid.keycodes[i];
  // modifier = hid.modifier;
  // consumerKey = hid.consumerKey;
  // buttons = hid.buttons;
  // mouseX = hid.mouseX;
  // mouseY = hid.mouseY;
  // scroll = hid.scroll;

  // bool equal = true;
  // for (int i = 0; i < 6; i++) {
  //   if (lastKeycodes[i] != hid.keycodes[i]) {
  //     equal = false;
  //     break;
  //   }
  // }

  // bool merge = (millis() - lastReport) < mergeTimeOut;
  // merge = false;
  // bool retransmit = ((millis() - lastReport) < retransmitTimeout) && retransmitCounter < retransmitTimes;
  // equal = equal && (lastModifier == modifier);

  // for (int i = 0; i < hid.pressedCount; i++) {
  //   bool contains = false;
  //   for (int j = 0; j < pressedCount; j++) {
  //     if (hid.keycodes[i] == keycodes[j]) {
  //       contains = true;
  //       break;
  //     }
  //   }

  //   if (!contains)
  //     keycodes[pressedCount++ % 6] = hid.keycodes[i];

  // Transmituj jeżeli nie mergujesz, i nie równe lub retransmisja
  // if (!merge && (!equal || retransmit)) {
  //   lastReport = millis();
  //   if (equal) {
  //     retransmitCounter++;
  //   } else retransmitCounter = 0;

  //   blehid.keyboardReport(modifier, keycodes);

  //   for (int i = 0; i < 6; i++) lastKeycodes[i] = keycodes[i];
  //   lastModifier = modifier;
  // }

  // if (consumerKey != lastConsumerKey) {
  //   blehid.consumerReport(consumerKey);
  //   lastConsumerKey = consumerKey;
  // }

  // if (buttons != lastButtons || mouseX != 0 || mouseY != 0 || scroll != 0) {
  //   blehid.mouseReport(buttons, mouseX, mouseY, scroll);
  //   lastButtons = buttons;
  // }

  // if (!merge) {
  //   for (int i = 0; i < 6; i++) keycodes[i] = 0;
  //   pressedCount = 0;
  //   modifier = 0;
  // }

  // consumerKey = 0;
  // buttons = 0;
  // mouseX = 0;
  // mouseY = 0;
  // scroll = 0;
}


void Bluetooth::Disconnect() {
  if (isOn) return;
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
  if (!isOn) return;

  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setFastTimeout(menu.GetValue(Menu::Option::BltFastConnectionTimeout));
  Bluefruit.Periph.setConnInterval(menu.GetValue(Menu::Option::ConnIntervalMin), menu.GetValue(Menu::Option::ConnIntervalMax));
  Bluefruit.Periph.setConnSlaveLatency(menu.GetValue(Menu::Option::ConnSlaveLatency));
  Bluefruit.Periph.setConnSupervisionTimeout(menu.GetValue(Menu::Option::ConnSupervisionTimeout));
  Bluefruit.Advertising.start(menu.GetValue(Menu::Option::BltConnectionTimeout));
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