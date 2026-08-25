#line 1 "/home/slawek/dev/Klawiatura/test/KeyScanner.cpp"
#include "Adafruit_TinyUSB.h"
#include "KeyScanner.h"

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

    // Scan each column and row.
    for (int i = 0; i < COLUMN_COUNT; i++) {
        digitalWrite(columnPin[i], HIGH);

        for (int j = 0; j < ROW_COUNT; j++) {
            int keyCode = GetKeyId(i, j);
            bool keyState = digitalRead(rowPin[j]);
            // bool stableKeyState = (lastKeyPressState >> keyCode) & 1;
            // if (keyState != stableKeyState && millis() - timers[keyCode] > 9) {
            //     timers[keyCode] = millis();
            //     stableKeyState = keyState;
            // }
            // keyState = stableKeyState;

            physicalKeyState |= keyState << keyCode;
        }
        digitalWrite(columnPin[i], LOW);
    }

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
