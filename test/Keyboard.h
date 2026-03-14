#pragma once
#include "KeyFunction.h"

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
  int GetKeyPressState() const {
    return keyPressState;
  }
  int GetCurrentLayer() const {
    return (currentLayer / 2) * 2;
  }
  KeyFunction GetKeyFunction(int keyCode);

private:
  const KeyFunction keyFunctionMap[2][6][25] = {
    // Left Keyboard
    {
      // L0
      { _5, _4, _3, _2, _1,
        T, R, E, W, Q,
        G, F, D, S, A,
        TAB, V, C, X, Z,
        LAYER_SPECIAL, ESC, SPACE, MOD_LSHIFT, MOD_LCTRL },

      // L0'
      { F5, F4, F3, F2, F1,
        AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN,
        ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS,
        TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL,
        LAYER_SPECIAL, LAYER_1, LAYER_2, MOD_RALT, MOD_RMETA },

      // L1
      { _5, _4, _3, _2, _1,
        R, E, W, Q, TAB,
        F, D, S, A, MOD_LSHIFT,
        V, C, X, Z, MOD_LCTRL,
        LAYER_SPECIAL, ESC, SPACE, G, T },

      // L1'
      { F5, F4, F3, F2, F1,
        AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN,
        ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS,
        TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL,
        LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_RALT, MOD_RMETA },

      // L2
      { TURNOFF, NONE, NONE, NONE, AGAIN,
        VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE,
        VOLUMEDOWN, MOUSE_RIGHT, MOUSE_B3, MOUSE_LEFT, NEXTSONG,
        MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG,
        LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL },

      // L2'
      { NONE, NONE, NONE, NONE, NONE,
        NONE, NONE, UP, NONE, NONE,
        NONE, RIGHT, DOWN, LEFT, NONE,
        NONE, NONE, NONE, NONE, NONE,
        NONE, NONE, NONE, NONE, NONE },
    },
    // Right Keyboard
    {
      // Layer 0
      { _6, _7, _8, _9, _0,
        Y, U, I, O, P,
        H, J, K, L, SEMICOLON,
        B, N, M, COMMA, DOT,
        LAYER_SPECIAL, ENTER, BACKSPACE, MOD_RALT, MOD_RMETA },

      // Layer 0'
      { F6, F7, F8, F9, F10,
        VERTICAL_BAR, QUESTION_MARK, UP, F11, F12,
        SLASH, LEFT, DOWN, RIGHT, SEMICOLON,
        BACKSLASH, HOME, END, DELETE, DOT,
        LAYER_SPECIAL, LAYER_1, LAYER_2, MOD_LSHIFT, MOD_LCTRL },

      // Layer 1
      { F6, F7, F8, F9, F10,
        VERTICAL_BAR, QUESTION_MARK, UP, F11, F12,
        SLASH, LEFT, DOWN, RIGHT, SEMICOLON,
        BACKSLASH, HOME, END, DELETE, DOT,
        LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL },

      // Layer 1'
      {
        F6, F7, F8, F9, F10,
        VERTICAL_BAR, QUESTION_MARK, UP, F11, F12,
        SLASH, LEFT, DOWN, RIGHT, SEMICOLON,
        BACKSLASH, HOME, END, DELETE, DOT,
        LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL },

      // L2
      { TURNOFF, NONE, NONE, NONE, AGAIN,
        VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE,
        VOLUMEDOWN, MOUSE_LEFT, MOUSE_B3, MOUSE_RIGHT, NEXTSONG,
        MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG,
        LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL },

      // L2'
      { NONE, NONE, NONE, NONE, NONE,
        NONE, NONE, UP, NONE, NONE,
        NONE, LEFT, DOWN, RIGHT, NONE,
        NONE, NONE, NONE, NONE, NONE,
        NONE, NONE, NONE, NONE, NONE },
    }
  };
#ifdef LEFT_SIDE
  const int columnPin[5] = { 22, 20, 17, 8, 6 };
  const int rowPin[5] = { 9, 4 + 32, 6 + 32, 11, 32 };
  bool isLeftSide = true;
#else
  const int columnPin[5] = { 6 + 32, 4 + 32, 11, 32, 24 };
  const int rowPin[5] = { 22, 9, 10, 11 + 32, 13 + 32 };
  bool isLeftSide = false;
#endif

  void HandleInternalKeyFunctions(int keycode, bool keyState);
};
static Keyboard keyboard;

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

      if (keyState)
        keyPressState |= 1 << keyCode;
      HandleInternalKeyFunctions(keyCode, keyState);
    }
    digitalWrite(columnPin[i], LOW);
  }

  // Handle layer and side switching, only change states for released buttons.
  keyLayerState = currentLayer & 1
                    ? keyLayerState | ~keyPressState
                    : keyLayerState & keyPressState;
  keyLayerState1 = currentLayer & 2
                     ? keyLayerState1 | ~keyPressState
                     : keyLayerState1 & keyPressState;
  keyLayerState2 = currentLayer & 4
                     ? keyLayerState2 | ~keyPressState
                     : keyLayerState2 & keyPressState;

  keySideState = isLeftSide
                   ? keySideState |= ~keyPressState
                   : keySideState &= keyPressState;
  menu.show = currentLayer == 5;

  return keyPressState;
}

int Keyboard::GetKeycode(int column, int row) {
  return column + (4 - row) * 5;
}

bool Keyboard::GetKeyState(int keyCode) {
  return (keyPressState >> keyCode) & 1;
}

KeyFunction Keyboard::GetKeyFunction(int keycode) {
  bool isKeyLeftSide = (keySideState >> keycode) & 1;
  int layer = ((keyLayerState >> keycode) & 1) | ((keyLayerState1 >> keycode) & 1) << 1 | ((keyLayerState2 >> keycode) & 1) << 2;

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
    case KeyFunction::LAYER_SPECIAL:
      {
        isLayer = state;
        if (IsKeyClicked(keycode)) {
          if (doubleClickTimer == 0)
            doubleClickTimer = millis();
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
        if (millis() - doubleClickTimer >= 300)
          doubleClickTimer = 0;
        return;
      }
    case KeyFunction::LAYER_0:
    case KeyFunction::LAYER_1:
    case KeyFunction::LAYER_2:
    case KeyFunction::LAYER_3:
      {
        if (state)
          currentLayer = (f - KeyFunction::LAYER_0) * 2;
        break;
      }
    case KeyFunction::MOD_RALT:
      {
        static uint32_t doubleClickTimer1 = 0;
        if (IsKeyClicked(keycode)) {
          if (doubleClickTimer1 == 0)
            doubleClickTimer1 = millis();
          else if (millis() - doubleClickTimer1 < 400)
            isAltDbl = true;
        }
        if (millis() - doubleClickTimer1 >= 400)
          doubleClickTimer1 = 0;
      }
    case KeyFunction::MOD_LALT:
      {
        if (!state) isAltDbl = false;
        break;
      }
    case KeyFunction::TURNOFF:
      {
        if (IsKeyClicked(keycode)) {
          if (bluetooth.IsOn())
            bluetooth.TurnOff();
          else bluetooth.TurnOn();
        }
        break;
      }
    case KeyFunction::DOWN:
      {
        if (menu.show)
          if (IsKeyClicked(keycode))
            menu.NextOption();
        break;
      }
    case KeyFunction::UP:
      {
        if (menu.show)
          if (IsKeyClicked(keycode))
            menu.PrevOption();
        break;
      }
    case KeyFunction::LEFT:
      {
        if (menu.show)
          if (IsKeyClicked(keycode))
            menu.DecrCurrentValue();
        break;
      }
    case KeyFunction::RIGHT:
      {
        if (menu.show)
          if (IsKeyClicked(keycode))
            menu.IncrCurrentValue();
        break;
      }
  }
  if (IsHIDModifier(f)) return;

  if (state) {
    pressedNonLayerKey = true;
    stickyLayer = false;
    if (!isLayer)
      currentLayer = GetCurrentLayer();
  }
}