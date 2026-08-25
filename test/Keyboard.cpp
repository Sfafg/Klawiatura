#include "Defines.h"
#include "Keyboard.h"
#include "Bluetooth.h"

KeyLayerState Keyboard::keyLayerState;
KeyBehaviourState Keyboard::keyBehaviourState;
int Keyboard::currentLayer = 0;
bool Keyboard::isRightSide = IS_RIGHT_SIDE;

const KeyFunction Keyboard::keyFunctionMap[2][LAYER_COUNT][ROW_COUNT * COLUMN_COUNT] = {
    // __CONFIG__ REPLACE Layout
    // clang-format off
    // LEFT Keyboard
    {
        // L0
        {_5, _4, _3, _2, _1, T, R, E, W, Q, G, F, D, S, A, TAB, V, C, X, Z, LAYER_SPECIAL, ESC, SPACE, MOD_LSHIFT, MOD_LCTRL},
        // L0_
        {F5, F4, F3, F2, F1, AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN, ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS, TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL, LAYER_SPECIAL, LAYER_1, LAYER_2, ALT, MOD_RMETA},
        // L1
        {_5, _4, _3, _2, _1, R, E, W, Q, TAB, F, D, S, A, MOD_LSHIFT, V, C, X, Z, MOD_LCTRL, LAYER_SPECIAL, ESC, SPACE, G, T},
        // L1_
        {F5, F4, F3, F2, F1, AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN, ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS, TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL, LAYER_SPECIAL, LAYER_0, LAYER_2, ALT, MOD_RMETA},
        // L2
        {TURNOFF, START_PAIRING, NONE, NONE, AGAIN, VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE, VOLUMEDOWN, MOUSE_RIGHT, MOUSE_B3, MOUSE_LEFT, NEXTSONG, MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG, LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL},
        // L2_
        {BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, LAYER_SPECIAL, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE},
    },
    // RIGHT Keyboard
    {
        // L0
        {_6, _7, _8, _9, _0, Y, U, I, O, P, H, J, K, L, SEMICOLON, B, N, M, COMMA, DOT, LAYER_SPECIAL, ENTER, BACKSPACE, ALT, MOD_RMETA},
        // L0_
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_1, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L1
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L1_
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L2
        {TURNOFF, START_PAIRING, NONE, NONE, AGAIN, VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE, VOLUMEDOWN, MOUSE_LEFT, MOUSE_B3, MOUSE_RIGHT, NEXTSONG, MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG, LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL},
        // L2_
        {BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, LAYER_SPECIAL, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE},
    },
    // clang-format on
    // __CONFIG__ REPLACE_END
};

int popcount(int);
void KeyLayerState::HandleKeys(int layerID, bool isRightSide, int physicalKeyState) {
    keyPressedState = physicalKeyState;
    keySideState = isRightSide ? keySideState | ~keySideState : keySideState & physicalKeyState;
    for (int i = 0; i < KEY_LAYER_BIT_COUNT; i++)
        keyLayerIDBits[i] =
            layerID & (1 << i) ? keyLayerIDBits[i] | ~physicalKeyState : keyLayerIDBits[i] & physicalKeyState;

    keyClickedState = 0;
    keyHeldState = 0;
    static int lastPhysicalKeyState = 0;
    for (int i = 0; i < ROW_COUNT * COLUMN_COUNT; i++) {
        bool isKeyPressed = physicalKeyState >> i & 1;
        bool wasKeyPressed = lastPhysicalKeyState >> i & 1;

        if (isKeyPressed) {
            if (millis() - holdTimers[i] > KEY_HOLD_TIME) {
                if (millis() - consecutiveClickTimers[i] <= KEY_DBL_CLICK_TIME + KEY_HOLD_TIME &&
                    consecutiveClickCounters[i] >= 1)
                    keyClickHoldState |= 1 << i;
                keyHeldState |= 1 << i;
            }

            continue;
        }
        keyClickHoldState &= ~(1 << i);

        if (!isKeyPressed && wasKeyPressed && millis() - holdTimers[i] <= KEY_CLICK_TIME) {
            keyClickedState |= 1 << i;

            if (millis() - consecutiveClickTimers[i] <= KEY_DBL_CLICK_TIME) consecutiveClickCounters[i]++;
            else consecutiveClickCounters[i] = 1;
            consecutiveClickTimers[i] = millis();
        }
        holdTimers[i] = millis();
    }
    lastPhysicalKeyState = physicalKeyState;

    int pressedKeyCount = popcount(physicalKeyState);
    if (pressedKeyCount == 0) {
        if (stickyKeyCandidateState != ~stickyKeyState) stickyKeyState = stickyKeyCandidateState;
        stickyKeyCandidateState = ~stickyKeyState;
    } else {
        stickyKeyState = 0;
        if (pressedKeyCount == 1) stickyKeyCandidateState &= physicalKeyState;
        else stickyKeyCandidateState = 0;
    }
}
bool KeyLayerState::GetKeySideState(int keyID) { return keySideState >> keyID & 1; }
int KeyLayerState::GetKeyLayer(int keyID) {
    int layerID = 0;
    for (int i = 0; i < KEY_LAYER_BIT_COUNT; i++) {
        layerID |= keyLayerIDBits[KEY_LAYER_BIT_COUNT - i - 1] >> keyID & 1;
        if (i < KEY_LAYER_BIT_COUNT - 1) layerID <<= 1;
    }

    return layerID;
}

int KeyLayerState::GetKeyConsecutiveClickCounter(int keyID) { return consecutiveClickCounters[keyID]; }
bool KeyLayerState::GetKeyPressedState(int keyID) { return keyPressedState >> keyID & 1; }
bool KeyLayerState::GetKeyClickedState(int keyID) { return keyClickedState >> keyID & 1; }
bool KeyLayerState::GetKeyClickHoldState(int keyID) { return keyClickHoldState >> keyID & 1; }
bool KeyLayerState::GetKeyHeldState(int keyID) { return keyHeldState >> keyID & 1; }
bool KeyLayerState::GetKeyStickyKeyState(int keyID) { return stickyKeyState >> keyID & 1; }

KeyBehaviour KeyBehaviourState::GetKeyBehaviour(int keyID) {
    int behaviour = 0;
    for (int i = 0; i < bitCount; i++) {
        behaviour |= keyBehaviourBits[bitCount - i - 1] >> keyID & 1;
        if (i < bitCount - 1) behaviour <<= 1;
    }

    return (KeyBehaviour)behaviour;
}
void KeyBehaviourState::SetKeyBehaviour(int keyID, KeyBehaviour behaviour) {
    for (int i = 0; i < bitCount; i++) {
        bool isBitOn = behaviour >> i & 1;
        if (isBitOn) keyBehaviourBits[i] |= 1 << keyID;
        else keyBehaviourBits[i] &= ~(1 << keyID);
    }
}

void KeyBehaviourState::NextKeyBehaviour(int keyID) {
    KeyBehaviour next = (KeyBehaviour)((GetKeyBehaviour(keyID) + 1) % (KeyBehaviour::LastBehaviour + 1));
    SetKeyBehaviour(keyID, next);
}

int KeyBehaviourState::ModifyPhysicalKeys(int currentState) {
    int modifiedState = 0;
    static int lastState = 0;
    static int lastModifiedState = 0;
    static int isSwitchOn = 0;

    for (int i = 0; i < ROW_COUNT * COLUMN_COUNT; i++) {
        bool keyState = currentState >> i & 1;
        bool lastKeyState = lastState >> i & 1;
        bool lastModifiedKeyState = lastModifiedState >> i & 1;
        KeyBehaviour behaviour = GetKeyBehaviour(i);
        bool modifiedKeyState = keyState;

        switch (behaviour) {
        case KeyBehaviour::Normal: modifiedKeyState = keyState; break;
        case KeyBehaviour::Switch:
            if (keyState && !lastKeyState) isSwitchOn ^= 1 << i;
            modifiedKeyState = isSwitchOn >> i & 1;
            break;
        case KeyBehaviour::ClickerSwitch:
            if (keyState && !lastKeyState) isSwitchOn ^= 1 << i;
            if (isSwitchOn >> i & 1) modifiedKeyState = !lastModifiedKeyState;
            else modifiedKeyState = 0;
            break;
        case KeyBehaviour::HoldClicker:
            if (keyState) modifiedKeyState = !lastModifiedKeyState;
            break;
        }

        modifiedState |= modifiedKeyState << i;
    }

    lastState = currentState;
    lastModifiedState = modifiedState;
    return modifiedState;
}

int Keyboard::HandleKeys(int physicalKeyState, KeyFunction *activeKeyFunctions) {
    if (currentLayer != 5) physicalKeyState = keyBehaviourState.ModifyPhysicalKeys(physicalKeyState);
    keyLayerState.HandleKeys(currentLayer, isRightSide, physicalKeyState);

    int activeKeyFunctionCount = 0;
    for (int i = 0; i < ROW_COUNT * COLUMN_COUNT; i++) {
        int keySide = keyLayerState.GetKeySideState(i);
        int keyLayer = keyLayerState.GetKeyLayer(i);
        int clickCounter = keyLayerState.GetKeyConsecutiveClickCounter(i);
        bool pressed = keyLayerState.GetKeyPressedState(i);
        bool clicked = keyLayerState.GetKeyClickedState(i);
        bool clickHold = keyLayerState.GetKeyClickHoldState(i);
        bool hold = keyLayerState.GetKeyHeldState(i);
        bool sticky = keyLayerState.GetKeyStickyKeyState(i);

        KeyFunction baseKeyFunction = keyFunctionMap[keySide][keyLayer][i];

        switch (baseKeyFunction) {
            // __CONFIG__ REPLACE Handling
        case KeyFunction::LAYER_SPECIAL: {
            if (false) {
            } else if (sticky) {
                currentLayer = currentLayer / 2 * 2 + 1;
            } else if (clickHold) {
                currentLayer = 0;
                isRightSide = IS_RIGHT_SIDE;
            } else if (clicked) {
                if (clickCounter == 2)
                    Bluetooth::SetActiveDevice(
                        (Bluetooth::GetActiveDevice() + 1) % Bluetooth::GetConnectedDeviceCount()
                    );
                else if (clickCounter == 3) isRightSide = !isRightSide;
            } else if (pressed) {
                currentLayer = currentLayer / 2 * 2 + 1;
            } else if (true) {
                currentLayer = currentLayer / 2 * 2;
            }
            break;
        }
        case KeyFunction::LAYER_0: {
            if (false) {
            } else if (pressed) {
                currentLayer = 0;
            }
            break;
        }
        case KeyFunction::LAYER_1: {
            if (false) {
            } else if (pressed) {
                currentLayer = 2;
            }
            break;
        }
        case KeyFunction::LAYER_2: {
            if (false) {
            } else if (pressed) {
                currentLayer = 4;
            }
            break;
        }
        case KeyFunction::ALT: {
            if (false) {
            } else if (clickHold) {
                activeKeyFunctions[activeKeyFunctionCount++] = MOD_LALT;
            } else if (pressed) {
                activeKeyFunctions[activeKeyFunctionCount++] = MOD_RALT;
            }
            break;
        }
        case KeyFunction::TURNOFF: {
            if (false) {
            } else if (clicked) {
                if (Bluetooth::IsOn()) Bluetooth::TurnOff();
                else Bluetooth::TurnOn();
            }
            break;
        }
        case KeyFunction::START_PAIRING: {
            if (false) {
            } else if (pressed) {
                Bluetooth::Advertise();
            }
            break;
        }
        case KeyFunction::BEHAVIOUR_CYCLE: {
            if (false) {
            } else if (clicked) {
                keyBehaviourState.NextKeyBehaviour(i);
            }
            break;
        }
            // __CONFIG__ REPLACE_END
        default: break;
        }
        if ((IsMouseKey(baseKeyFunction) || IsShiftedCharacter(baseKeyFunction) || IsHIDModifier(baseKeyFunction) ||
             IsHIDMapped(baseKeyFunction)) &&
            pressed)
            activeKeyFunctions[activeKeyFunctionCount++] = baseKeyFunction;
    }

    return activeKeyFunctionCount;
}

int popcount(int n) {
    int cnt = 0;
    while (n > 0) {
        n = n & (n - 1);
        cnt++;
    }
    return cnt;
}
