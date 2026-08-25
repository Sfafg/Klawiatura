#pragma once
#include "KeyFunction.h"

struct KeyLayerState {
    int keySideState;
    int keyLayerIDBits[KEY_LAYER_BIT_COUNT];
    uint32_t holdTimers[ROW_COUNT * COLUMN_COUNT];
    uint32_t consecutiveClickTimers[ROW_COUNT * COLUMN_COUNT];
    int consecutiveClickCounters[ROW_COUNT * COLUMN_COUNT];
    int keyPressedState;
    int keyClickedState;
    int keyClickHoldState;
    int keyHeldState;
    int stickyKeyState;
    int stickyKeyCandidateState;
    int stickyKeyToBeState;

    void HandleKeys(int layerID, bool isRightSide, int physicalKeyState);

    bool GetKeySideState(int keyID);
    int GetKeyLayer(int keyID);
    int GetKeyConsecutiveClickCounter(int keyID);
    bool GetKeyPressedState(int keyID);
    bool GetKeyClickedState(int keyID);
    bool GetKeyClickHoldState(int keyID);
    bool GetKeyHeldState(int keyID);
    bool GetKeyStickyKeyState(int keyID);
};

enum KeyBehaviour { Normal = 0, Switch, ClickerSwitch, HoldClicker, LastBehaviour = HoldClicker };

struct KeyBehaviourState {
    constexpr static int bitCount = 2;
    int keyBehaviourBits[bitCount] = {0};

    KeyBehaviour GetKeyBehaviour(int keyID);
    void SetKeyBehaviour(int keyID, KeyBehaviour behaviour);
    void NextKeyBehaviour(int keyID);
    int ModifyPhysicalKeys(int physicalKeyState);
};

class Keyboard {
  public:
    static KeyLayerState keyLayerState;
    static KeyBehaviourState keyBehaviourState;
    static int currentLayer;
    static bool isRightSide;
    static const KeyFunction keyFunctionMap[2][LAYER_COUNT][ROW_COUNT * COLUMN_COUNT];

    static int HandleKeys(int physicalKeyState, KeyFunction *activeKeyFunctions);
};
