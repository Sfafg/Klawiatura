#pragma once
#include <U8g2lib.h>
#include "Bitmaps.h"
#include <SPI.h>
#include "SdFat_Adafruit_Fork.h"
#include <Adafruit_SPIFlash.h>

void print(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display, const char *fmt, ...);

extern Adafruit_FlashTransport_SPI flashTransport;
extern Adafruit_SPIFlash flash;
extern FatVolume fatfs;
extern File32 configFile;

class Menu {
  public:
    bool show = false;
    int currentOption = 0;
    int displayTimeout = 10;
    int drawDelay = 10;

    enum Option {
        SleepTime,
        DrawDelay,
        ShowTimers,
        DisplayOnTimeout,
        BltFastConnectionTimeout,
        BltConnectionTimeout,
        ConnIntervalMin,
        ConnIntervalMax,
        ConnSlaveLatency,
        ConnSupervisionTimeout,
    };

    static constexpr int optionCount = 10;
    static constexpr const char *optionNames[optionCount] = {
        "SlepTime:%dms\n", "DrwDelay:%dms\n", "ShowTimers:%d\n", "DispOnTmt:%ds\n", "FstConTmt:%ds\n",
        "ConecTmot:%ds\n", "CnIntrvlMn:%d\n", "CnIntrvlMx:%d\n", "ConSlveLat:%d\n", "CnSuperTmt:%d\n",
    };
    int options[optionCount] = {1, 4, 0, 5, 30, 60, 6, 9, 1, 100};

    void Begin() {}

    void NextOption() { currentOption = ++currentOption % optionCount; }

    void PrevOption() { currentOption = currentOption ? --currentOption : optionCount - 1; }

    void IncrCurrentValue() { options[currentOption]++; }
    void DecrCurrentValue() { options[currentOption]--; }

    int GetValue(Option option) { return options[option]; }
};

extern Menu menu;
bool DrawMenu(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display);
