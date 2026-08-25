#line 1 "/home/slawek/dev/Klawiatura/test/Hid.cpp"
#include "Hid.h"

Hid hid;

void Hid::PrepareRaports(KeyFunction *keyFunction, int keyFunctionCount) {

    if (keyFunctionCount > 0 && false) {
        for (int i = 0; i < keyFunctionCount; i++) {
            Serial.print(KeyFunctionName(keyFunction[i]));
            Serial.print(", ");
        }
        Serial.println("");
    }

    for (int i = 0; i < 6; i++) {
        lastKeycodes[i] = keycodes[i];
        keycodes[i] = 0;
    }
    lastModifier = modifier;
    lastConsumerKey = consumerKey;
    lastButtons = buttons;
    pressedCount = modifier = consumerKey = 0;
    buttons = mouseX = mouseY = scroll = 0;

    for (int i = 0; i < keyFunctionCount; i++) {
        KeyFunction key = keyFunction[i];

        if (IsHIDModifier(key)) {
            modifier |= key - KeyFunction::LAST_HID_MAPPED;
            continue;
        }

        if (IsConsumerKey(key)) {
            consumerKey = key;
            continue;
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
            continue;
        }

        if (IsShiftedCharacter(key)) {
            key = GetShiftCharacterKey(key);
            modifier |= KeyFunction::MOD_LSHIFT - KeyFunction::LAST_HID_MAPPED;
        }

        if (!IsHIDMapped(key)) continue;

        for (int i = 0; i < 6; i++) {
            if (keycodes[i] == 0) break;
            if (keycodes[i] == key) goto cont;
        }

        keycodes[pressedCount++ % 6] = key;

    cont:
        continue;
    }
}

bool Hid::IsKeyboardRaportSame() {
    for (int i = 0; i < 6; i++)
        if (lastKeycodes[i] != keycodes[i]) return false;
    return lastModifier == modifier;
}

bool Hid::IsConsumerRaportSame() { return consumerKey == lastConsumerKey; }

bool Hid::IsMouseRaportSame() { return buttons == lastButtons && mouseX == 0 && mouseY == 0 && scroll == 0; }
