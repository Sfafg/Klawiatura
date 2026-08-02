#pragma once
#include <U8g2lib.h>
#include "Bitmaps.h"
#include "Keyboard.h"

void DrawBltState(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display) {
    int btState = bluetooth.GetState();
    switch (btState) {
    case 0: imagebluetoothOf.Draw(display, 110, 1); break;
    case 1: imagebluetoothOn.Draw(display, 110, 1); break;
    case 2: imagebluetoothSearchingDisconnected.Draw(display, 110, 1); break;
    case 3: imagebluetoothSearching.Draw(display, 110, 1); break;
    default: break;
    }
}
