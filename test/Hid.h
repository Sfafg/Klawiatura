#pragma once
#include "KeyFunction.h"

class Hid {
public:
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
  uint8_t lastButtons = 0;
  void PressKey(KeyFunction key);
  bool IsEqual();
  bool IsConsumerEqual();
  bool IsMouseEqual();
  void Clear();
};
static Hid hid;

void Hid::PressKey(KeyFunction key) {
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
    if ((lastModifier & c) == c) m *= 1.8;
    if ((lastModifier & a) == a) m *= 0.35;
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

bool Hid::IsEqual() {
  for (int i = 0; i < 6; i++)
    if (lastKeycodes[i] != keycodes[i])
      return false;
  return lastModifier == modifier;
}

bool Hid::IsConsumerEqual() {
  return consumerKey == lastConsumerKey;
}

bool Hid::IsMouseEqual() {
  return buttons == lastButtons && mouseX == 0 && mouseY == 0 && scroll == 0;
}

void Hid::Clear() {

  for (int i = 0; i < 6; i++) {
    lastKeycodes[i] = keycodes[i];
    keycodes[i] = 0;
  }
  lastModifier = modifier;
  lastConsumerKey = consumerKey;
  lastButtons = buttons;
  pressedCount = 0;
  modifier = 0;
  consumerKey = 0;
  buttons = 0;
  mouseX = 0;
  mouseY = 0;
  scroll = 0;
}
