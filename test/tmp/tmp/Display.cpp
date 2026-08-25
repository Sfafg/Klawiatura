#include "Defines.h"
#include <Wire.h>
#include <U8g2lib.h>
#include "Display.h"
#include "Bitmaps.h"
#include "KeyFunctionImageMap.h"
#include "Keyboard.h"
#include "KeyboardBridge.h"
#include "Bluetooth.h"
#include "Timers.h"

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0);
DisplayState Display::displayState;
DisplayState Display::lastDisplayState;

bool DisplayState::operator==(const DisplayState &o) { return memcmp(this, &o, sizeof(*this)) == 0; }

DisplayState &DisplayState::operator=(const DisplayState &o) {
    if (&o == this) return *this;
    memcpy(this, &o, sizeof(*this));
    return *this;
}

void DisplayState::Update() {
    layerID = Keyboard::currentLayer;
    side = Keyboard::isRightSide;
    bluetoothState = Bluetooth::IsConnected() | Bluetooth::IsAdvertising() << 1;
    activeDevice = Bluetooth::GetActiveDevice();
    connectedDeviceCount = Bluetooth::GetConnectedDeviceCount();
}

void DrawTimers();
void DrawBltState(int btState, int activeDevice, int connectedDeviceCount);
void DrawLayer(int layerID, int side);

void DisplayState::Draw() {
    display.setDrawColor(1);
    DrawBltState(bluetoothState, activeDevice, connectedDeviceCount);
    DrawLayer(layerID, side);
}

bool Display::Init() {
    Wire.setPins(39, 34);
    Wire.begin();

    display.begin();
    display.setContrast(1);
    display.setFont(u8g2_font_5x7_tr);
    display.setPowerSave(0);
    display.setDrawColor(1);
    return true;
}

void Display::Draw() {
    static bool initFlag = Display::Init();
    static bool firstPage = true;
    static uint32_t lastDisplayStateChangeTime = millis();

    if (firstPage) {
        displayState.Update();
        // if (displayState == lastDisplayState) {
        // if (millis() - lastDisplayStateChangeTime > 3 * 1000) display.setPowerSave(1);
        //     delay(7);
        //     return;
        // }
        lastDisplayStateChangeTime = millis();
        lastDisplayState = displayState;

        display.setPowerSave(0);
        display.firstPage();
    }

    displayState.Draw();
    firstPage = !display.nextPage();
}

void DrawTimers() {
    display.setCursor(70, 30);
    display.print("Scn:");
    display.print(scanTimer.Max());
    display.setCursor(70, 40);
    display.print("Blt:");
    display.print(bltTimer.Max());
    display.setCursor(70, 50);
    display.print("Drw:");
    display.print(drawTimer.Max());
}

void DrawBltState(int btState, int activeDevice, int connectedDeviceCount) {
    switch (btState) {
    case 0: imagebluetoothOf.Draw(display, 110, 1); break;
    case 1: imagebluetoothOn.Draw(display, 110, 1); break;
    case 2: imagebluetoothSearchingDisconnected.Draw(display, 110, 1); break;
    case 3: imagebluetoothSearching.Draw(display, 110, 1); break;
    default: break;
    }

    display.setCursor(60, 40);
    display.print(KeyboardBridge::IsUp() ? "Bridge up" : "Bridge down");
    display.setCursor(60, 50);
    display.print(Bluetooth::IsScanning() ? "Scanning" : "");

    // if (connectedDeviceCount <= 1) return;
    const char (*names)[64] = Bluetooth::GetConnectedDeviceNames();
    display.setCursor(60, 10);
    display.print(connectedDeviceCount);
    display.print(" ");
    display.print(activeDevice);
    for (int i = 0; i < connectedDeviceCount; i++) {
        display.setCursor(60, i * 10 + 25);
        if (i == activeDevice) display.print(">");
        if (names[i] == 0) display.print("BT_Device");
        else display.print(names[i]);
    }
}

void DrawLayer(int layerID, int side) {
    for (int i = 0; i < ROW_COUNT; i++) {
        for (int j = 0; j < COLUMN_COUNT; j++) {
#ifdef RIGHT_SIDE
            int id = i + j * COLUMN_COUNT;
#else
            int id = (ROW_COUNT - i - 1) + j * COLUMN_COUNT;
#endif
            KeyLayerState &keyLayerState = Keyboard::keyLayerState;
            int side = keyLayerState.GetKeySideState(id);

            GetKeyFunctionImage(Keyboard::keyFunctionMap[side][layerID][id]).Draw(display, i * 12 + 1, j * 12 + 1);
        }
    }
}
