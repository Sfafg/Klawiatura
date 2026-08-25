#pragma once
#include <Adafruit_GFX.h>
#include "KeyFunction.h"
#include "Keyboard.h"

struct DisplayState {
    KeyBehaviourState keyBehaviourState;
    int layerID = 0;
    int side = 0;
    int bluetoothState = 0;
    int activeDevice = 0;
    int connectedDeviceCount = 0;

    bool operator==(const DisplayState &o);
    DisplayState &operator=(const DisplayState &o);
    void Update();
    void Draw();
};

class Display {
    static DisplayState displayState;
    static DisplayState lastDisplayState;

  public:
    static bool Init();
    static void Draw();
};
