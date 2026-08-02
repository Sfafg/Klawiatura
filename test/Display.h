#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <U8g2lib.h>
#include "KeyFunction.h"

extern U8G2_SSD1306_128X64_NONAME_1_HW_I2C display;
void _Draw(KeyFunction *f, bool *state, int btState);

bool isSSD1306Available(uint8_t address = 0x3C);

extern bool working;
void DisplayDraw();
void DisplayInit();
