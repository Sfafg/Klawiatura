#line 1 "/home/slawek/dev/Klawiatura/test/Hid.h"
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
    void PrepareRaports(KeyFunction *keyFunction, int keyFunctionCount);
    bool IsKeyboardRaportSame();
    bool IsConsumerRaportSame();
    bool IsMouseRaportSame();
};
extern Hid hid;
