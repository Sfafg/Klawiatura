#include <Wire.h>
#include <Adafruit_GFX.h>
#include <U8g2lib.h>
#include "Bitmaps.h"
#include "KeyFunctionImageMap.h"
#include "Keyboard.h"
#include "BleHid.h"

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0);
bool isSSD1306Available(uint8_t address = 0x3C) {
  Wire.beginTransmission(address);
  return (Wire.endTransmission() == 0);
}
void _Draw(KeyFunction* f, bool* state, int btState) {
  display.setDrawColor(1);
  switch (btState) {
    case 0: imagebluetoothOf.Draw(display, 110, 1); break;
    case 1: imagebluetoothOn.Draw(display, 110, 1); break;
    case 2: imagebluetoothSearchingDisconnected.Draw(display, 110, 1); break;
    case 3: imagebluetoothSearching.Draw(display, 110, 1); break;
    default: break;
  }

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      int x = i * 12;
#ifdef LEFT_SIDE
      x = (4 - i) * 12;
#endif
      int y = (4 - j) * 12;
      display.setDrawColor(1);
      GetKeyFunctionImage(f[i * 5 + j]).Draw(display, x + 1, y + 1);
      display.setDrawColor(2);
      if (state[i * 5 + j])
        display.drawBox(x, y, 12, 12);
    }
  }
}
bool working = false;
void DisplayDraw() {
  static int lastKeyPressState = keyboard.GetKeyPressState();
  static int lastBluetoothState = 999;
  static uint32_t lastDrawTime = millis();
  static int keyPressState;
  static int btState;
  static KeyFunction f[25];
  static bool state[25];

  static bool disabled = false;
  static bool firstPage = true;

  if (!working) {
    if (isSSD1306Available) {
      display.begin();
      display.setContrast(1);
      working = true;
    } else return;
  }
  if (firstPage) {
    ;
    keyPressState = keyboard.GetKeyPressState();
    btState = bluetooth.GetState();

    if (keyPressState == lastKeyPressState && lastBluetoothState == btState) {
      if (!disabled && millis() - lastDrawTime >= 1000 * 120) {
        display.firstPage();
        firstPage = !display.nextPage();
        disabled = true;
        display.setPowerSave(1);
      } else delay(3);
      return;
    }
    display.setPowerSave(0);
    lastDrawTime = millis();
    disabled = false;
    lastKeyPressState = keyPressState;
    lastBluetoothState = btState;

    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        int keyCode = keyboard.GetKeycode(i, j);
        f[i * 5 + j] = keyboard.GetKeyFunction(keyCode);
        state[i * 5 + j] = keyPressState >> keyCode & 1;
      }
    }
    display.firstPage();
    _Draw(f, state, btState);
    firstPage = !display.nextPage();
  } else {
    if (disabled) {
      firstPage = !display.nextPage();
    } else {
      _Draw(f, state, btState);
      firstPage = !display.nextPage();
    }
  }
}
void DisplayInit() {
  Wire.setPins(39, 34);
  Wire.begin();
  if (isSSD1306Available) {
    display.begin();
    display.setContrast(1);
    working = true;
  }
}
