#include "Adafruit_TinyUSB.h"
#include "KeyScanner.h"

uint32_t KeyScanner::lastPhysicalKeyState[stateMemoryCount];
uint32_t KeyScanner::physicalKeyState;
constexpr int KeyScanner::columnPin[COLUMN_COUNT];
constexpr int KeyScanner::rowPin[ROW_COUNT];

void KeyScanner::Init() {
    for (int i = 0; i < COLUMN_COUNT; i++) pinMode(columnPin[i], OUTPUT);
    for (int i = 0; i < ROW_COUNT; i++) pinMode(rowPin[i], INPUT_PULLDOWN);

    static_assert(ROW_COUNT * COLUMN_COUNT <= 32);
}

int GetKeyId(int column, int row) { return column + (ROW_COUNT - 1 - row) * COLUMN_COUNT; }

int KeyScanner::Scan() {
    physicalKeyState = 0;
    uint32_t realyPressedKeys = 0;

    // Scan each column and row.
    for (int i = 0; i < COLUMN_COUNT; i++) {
        digitalWrite(columnPin[i], HIGH);

        for (int j = 0; j < ROW_COUNT; j++) {
            int keyCode = GetKeyId(i, j);
            bool keyState = digitalRead(rowPin[j]);
            bool lastKeyState = false;

            realyPressedKeys |= keyState << keyCode;
            for (int k = 0; k < stateMemoryCount; k++) lastKeyState |= (lastPhysicalKeyState[k] >> keyCode) & 1;

            keyState |= lastKeyState;
            physicalKeyState |= keyState << keyCode;
        }
        digitalWrite(columnPin[i], LOW);
    }
    if (stateMemoryCount > 0) lastPhysicalKeyState[0] = realyPressedKeys;
    for (int i = 1; i < stateMemoryCount; i++) lastPhysicalKeyState[i] = lastPhysicalKeyState[i - 1];

    if (physicalKeyState != 0 && false) {
        for (int i = 0; i < COLUMN_COUNT; i++) {
            for (int j = 0; j < ROW_COUNT; j++) {
                int keyCode = GetKeyId(i, j);
                bool keyState = physicalKeyState >> keyCode & 1;
                Serial.print(keyState);
                Serial.print(" ");
            }
            Serial.print("\n");
        }
        Serial.println("");
    }

    return physicalKeyState;
}

bool KeyScanner::GetPhysicalKeyState(int id) { return (physicalKeyState >> id) & 1; }
uint32_t KeyScanner::GetPhysicalKeyState() { return physicalKeyState; }
