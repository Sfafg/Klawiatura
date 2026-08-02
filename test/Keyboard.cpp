#include "Keyboard.h"

Keyboard keyboard;

void Keyboard::Begin() {
    for (int i = 0; i < 5; i++) {
        pinMode(columnPin[i], OUTPUT);
        pinMode(rowPin[i], INPUT_PULLDOWN);
    }
}

int Keyboard::Scan() {
    lastKeyPressState = keyPressState;
    keyPressState = 0;
    // Scan each column and row.
    for (int i = 0; i < 5; i++) {
        digitalWrite(columnPin[i], HIGH);

        for (int j = 0; j < 5; j++) {
            int keyCode = GetKeycode(i, j);
            bool keyState = digitalRead(rowPin[j]);
            bool stableKeyState = (lastKeyPressState >> keyCode) & 1;
            if (keyState != stableKeyState && millis() - timers[keyCode] > 9) {
                timers[keyCode] = millis();
                stableKeyState = keyState;
            }
            keyState = stableKeyState;

            if (keyState) keyPressState |= 1 << keyCode;
            HandleInternalKeyFunctions(keyCode, keyState);
        }
        digitalWrite(columnPin[i], LOW);
    }

    // Handle layer and side switching, only change states for released buttons.
    keyLayerState = currentLayer & 1 ? keyLayerState | ~keyPressState : keyLayerState & keyPressState;
    keyLayerState1 = currentLayer & 2 ? keyLayerState1 | ~keyPressState : keyLayerState1 & keyPressState;
    keyLayerState2 = currentLayer & 4 ? keyLayerState2 | ~keyPressState : keyLayerState2 & keyPressState;

    keySideState = isLeftSide ? keySideState |= ~keyPressState : keySideState &= keyPressState;
    menu.show = currentLayer == 5;

    return keyPressState;
}

int Keyboard::GetKeycode(int column, int row) { return column + (4 - row) * 5; }

bool Keyboard::GetKeyState(int keyCode) { return (keyPressState >> keyCode) & 1; }

KeyFunction Keyboard::GetKeyFunction(int keycode) {
    bool isKeyLeftSide = (keySideState >> keycode) & 1;
    int layer = ((keyLayerState >> keycode) & 1) | ((keyLayerState1 >> keycode) & 1) << 1 |
                ((keyLayerState2 >> keycode) & 1) << 2;

    KeyFunction f = keyFunctionMap[!isKeyLeftSide][layer][keycode];
    if (f == KeyFunction::MOD_RALT && isAltDbl) f = KeyFunction::MOD_LALT;
    return f;
}

bool Keyboard::IsKeyClicked(int keycode) const {
    return ((keyPressState >> keycode) & 1) && !((lastKeyPressState >> keycode) & 1);
}
bool Keyboard::IsKeyUnClicked(int keycode) const {
    return !((keyPressState >> keycode) & 1) && ((lastKeyPressState >> keycode) & 1);
}

void Keyboard::HandleInternalKeyFunctions(int keycode, bool state) {
    KeyFunction f = GetKeyFunction(keycode);
    static bool pressedNonLayerKey = false;
    static uint32_t doubleClickTimer = 0;
    static bool isLayer = 0;
    switch (f) {
    case KeyFunction::LAYER_SPECIAL: {
        isLayer = state;
        if (IsKeyClicked(keycode)) {
            if (doubleClickTimer == 0) doubleClickTimer = millis();
            else if (millis() - doubleClickTimer < 300) {
                isLeftSide = !isLeftSide;
                pressedNonLayerKey = true;
            }

            pressedNonLayerKey = false;
            if (stickyLayer) {
                stickyLayer = false;
                pressedNonLayerKey = true;
            }
        } else if (IsKeyUnClicked(keycode) && !pressedNonLayerKey) {
            stickyLayer = true;
        }
        currentLayer = GetCurrentLayer() + (state | stickyLayer);
        if (millis() - doubleClickTimer >= 300) doubleClickTimer = 0;
        return;
    }
    case KeyFunction::LAYER_0:
    case KeyFunction::LAYER_1:
    case KeyFunction::LAYER_2:
    case KeyFunction::LAYER_3: {
        if (state) currentLayer = (f - KeyFunction::LAYER_0) * 2;
        break;
    }
    case KeyFunction::MOD_RALT: {
        static uint32_t doubleClickTimer1 = 0;
        if (IsKeyClicked(keycode)) {
            if (doubleClickTimer1 == 0) doubleClickTimer1 = millis();
            else if (millis() - doubleClickTimer1 < 400) isAltDbl = true;
        }
        if (millis() - doubleClickTimer1 >= 400) doubleClickTimer1 = 0;
    }
    case KeyFunction::MOD_LALT: {
        if (!state) isAltDbl = false;
        break;
    }
    case KeyFunction::TURNOFF: {
        if (IsKeyClicked(keycode)) {
            if (bluetooth.IsOn()) bluetooth.TurnOff();
            else bluetooth.TurnOn();
        }
        break;
    }
    case KeyFunction::DOWN: {
        if (menu.show)
            if (IsKeyClicked(keycode)) menu.NextOption();
        break;
    }
    case KeyFunction::UP: {
        if (menu.show)
            if (IsKeyClicked(keycode)) menu.PrevOption();
        break;
    }
    case KeyFunction::LEFT: {
        if (menu.show)
            if (IsKeyClicked(keycode)) menu.DecrCurrentValue();
        break;
    }
    case KeyFunction::RIGHT: {
        if (menu.show)
            if (IsKeyClicked(keycode)) menu.IncrCurrentValue();
        break;
    }
    }
    if (IsHIDModifier(f)) return;

    if (state) {
        pressedNonLayerKey = true;
        stickyLayer = false;
        if (!isLayer) currentLayer = GetCurrentLayer();
    }
}
