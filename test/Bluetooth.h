#pragma once
#include "KeyFunction.h"
#include "Hid.h"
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
extern Bluetooth bluetooth;
