#pragma once
#include <U8g2lib.h>
#include "Bitmaps.h"
#include "KeyFunctionImageMap.h"
#include "Keyboard.h"

void DrawGridState(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display) {
    int keyPressState = keyboard.GetKeyPressState();
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int x = i * 12;
#ifdef LEFT_SIDE
            x = (4 - i) * 12;
#endif
            int y = (4 - j) * 12;
            int keyCode = keyboard.GetKeycode(i, j);
            GetKeyFunctionImage(keyboard.GetKeyFunction(keyCode)).Draw(display, x + 1, y + 1);
            display.setDrawColor(2);

            if (keyboard.GetKeyFunction(keyCode) == KeyFunction::NONE) continue;
            if (keyPressState >> keyCode & 1) display.drawBox(x, y, 12, 12);
        }
    }
}
