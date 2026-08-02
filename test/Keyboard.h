#pragma once
#include "KeyFunction.h"
#include "Bluetooth.h"

class Keyboard {
    uint32_t timers[25] = {};
    int keyPressState;
    int lastKeyPressState;
    int keyLayerState;
    int keyLayerState1;
    int keyLayerState2;
    int keySideState;
    int currentLayer = 0;
    bool stickyLayer = false;
    bool isAltDbl = false;

  public:
    void Begin();
    int Scan();
    int GetKeycode(int column, int row);
    bool GetKeyState(int keyCode);
    bool IsKeyClicked(int keyCode) const;
    bool IsKeyUnClicked(int keyCode) const;
    int GetKeyPressState() const { return keyPressState; }
    int GetCurrentLayer() const { return (currentLayer / 2) * 2; }
    KeyFunction GetKeyFunction(int keyCode);

  private:
    const KeyFunction keyFunctionMap[2][6][25] = {
        // Left Keyboard
        {
            // L0
            {_5,  _4,    _3,         _2,       _1, T, R, E, W, Q, G, F, D, S, A, TAB, V, C, X, Z, LAYER_SPECIAL,
             ESC, SPACE, MOD_LSHIFT, MOD_LCTRL},

            // L0'
            {F5,
             F4,
             F3,
             F2,
             F1,
             AMPERSAND,
             RIGHT_CURLY_BRACE,
             LEFT_CURLY_BRACE,
             DOUBLE_QUOTE,
             PLUS_SIGN,
             ASTERISK,
             RIGHT_PARENTHESIS,
             LEFT_PARENTHESIS,
             APOSTROPHE,
             MINUS,
             TILDE,
             RIGHTBRACE,
             LEFTBRACE,
             UNDERSCORE,
             EQUAL,
             LAYER_SPECIAL,
             LAYER_1,
             LAYER_2,
             MOD_RALT,
             MOD_RMETA},

            // L1
            {_5,  _4,    _3, _2, _1, R, E, W, Q, TAB, F, D, S, A, MOD_LSHIFT, V, C, X, Z, MOD_LCTRL, LAYER_SPECIAL,
             ESC, SPACE, G,  T},

            // L1'
            {F5,
             F4,
             F3,
             F2,
             F1,
             AMPERSAND,
             RIGHT_CURLY_BRACE,
             LEFT_CURLY_BRACE,
             DOUBLE_QUOTE,
             PLUS_SIGN,
             ASTERISK,
             RIGHT_PARENTHESIS,
             LEFT_PARENTHESIS,
             APOSTROPHE,
             MINUS,
             TILDE,
             RIGHTBRACE,
             LEFTBRACE,
             UNDERSCORE,
             EQUAL,
             LAYER_SPECIAL,
             LAYER_0,
             LAYER_2,
             MOD_RALT,
             MOD_RMETA},

            // L2
            {TURNOFF,  NONE,     NONE,        NONE,       AGAIN,       VOLUMEUP,     MOUSE_B1,
             MOUSE_UP, MOUSE_B2, PLAYPAUSE,   VOLUMEDOWN, MOUSE_RIGHT, MOUSE_B3,     MOUSE_LEFT,
             NEXTSONG, MUTE,     SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP,   PREVIOUSSONG, LAYER_SPECIAL,
             LAYER_0,  LAYER_1,  MOD_LSHIFT,  MOD_LCTRL},

            // L2'
            {NONE, NONE, NONE, NONE, NONE, NONE, NONE, UP,   NONE, NONE, NONE, RIGHT, DOWN,
             LEFT, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE},
        },
        // Right Keyboard
        {
            // Layer 0
            {_6,        _7,        _8,       _9,       _0,    Y,   U,
             I,         O,         P,        H,        J,     K,   L,
             SEMICOLON, B,         N,        M,        COMMA, DOT, LAYER_SPECIAL,
             ENTER,     BACKSPACE, MOD_RALT, MOD_RMETA},

            // Layer 0'
            {F6,        F7,        F8,         F9,       F10,    VERTICAL_BAR, QUESTION_MARK,
             UP,        F11,       F12,        SLASH,    LEFT,   DOWN,         RIGHT,
             SEMICOLON, BACKSLASH, HOME,       END,      DELETE, DOT,          LAYER_SPECIAL,
             LAYER_1,   LAYER_2,   MOD_LSHIFT, MOD_LCTRL},

            // Layer 1
            {F6,        F7,        F8,         F9,       F10,    VERTICAL_BAR, QUESTION_MARK,
             UP,        F11,       F12,        SLASH,    LEFT,   DOWN,         RIGHT,
             SEMICOLON, BACKSLASH, HOME,       END,      DELETE, DOT,          LAYER_SPECIAL,
             LAYER_0,   LAYER_2,   MOD_LSHIFT, MOD_LCTRL},

            // Layer 1'
            {F6,        F7,        F8,         F9,       F10,    VERTICAL_BAR, QUESTION_MARK,
             UP,        F11,       F12,        SLASH,    LEFT,   DOWN,         RIGHT,
             SEMICOLON, BACKSLASH, HOME,       END,      DELETE, DOT,          LAYER_SPECIAL,
             LAYER_0,   LAYER_2,   MOD_LSHIFT, MOD_LCTRL},

            // L2
            {TURNOFF,  NONE,     NONE,        NONE,       AGAIN,      VOLUMEUP,     MOUSE_B1,
             MOUSE_UP, MOUSE_B2, PLAYPAUSE,   VOLUMEDOWN, MOUSE_LEFT, MOUSE_B3,     MOUSE_RIGHT,
             NEXTSONG, MUTE,     SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP,  PREVIOUSSONG, LAYER_SPECIAL,
             LAYER_0,  LAYER_1,  MOD_LSHIFT,  MOD_LCTRL},

            // L2'
            {NONE,  NONE, NONE, NONE, NONE, NONE, NONE, UP,   NONE, NONE, NONE, LEFT, DOWN,
             RIGHT, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE},
        }
    };
#ifdef LEFT_SIDE
    const int columnPin[5] = {22, 20, 17, 8, 6};
    const int rowPin[5] = {9, 4 + 32, 6 + 32, 11, 32};
    bool isLeftSide = true;
#else
    const int columnPin[5] = {6 + 32, 4 + 32, 11, 32, 24};
    const int rowPin[5] = {22, 9, 10, 11 + 32, 13 + 32};
    bool isLeftSide = false;
#endif

    void HandleInternalKeyFunctions(int keycode, bool keyState);
};
extern Keyboard keyboard;
