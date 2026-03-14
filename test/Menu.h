#pragma once
#include <U8g2lib.h>
#include "Bitmaps.h"
#include <SPI.h>
#include "SdFat_Adafruit_Fork.h"
#include <Adafruit_SPIFlash.h>

void print(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display, const char *fmt, ...);

Adafruit_FlashTransport_SPI flashTransport(SS, SPI);
Adafruit_SPIFlash flash(&flashTransport);
FatVolume fatfs;
File32 configFile;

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
    "SlepTime:%dms\n",
    "DrwDelay:%dms\n",
    "ShowTimers:%d\n",
    "DispOnTmt:%ds\n",
    "FstConTmt:%ds\n",
    "ConecTmot:%ds\n",
    "CnIntrvlMn:%d\n",
    "CnIntrvlMx:%d\n",
    "ConSlveLat:%d\n",
    "CnSuperTmt:%d\n",
  };
  int options[optionCount] = {
    1, 4, 0, 5, 30, 60, 6, 9, 1, 100
  };

  void Begin() {
  }

  void
  NextOption() {
    currentOption = ++currentOption % optionCount;
  }

  void PrevOption() {
    currentOption = currentOption ? --currentOption : optionCount - 1;
  }

  void IncrCurrentValue() {
    options[currentOption]++;
  }
  void DecrCurrentValue() {
    options[currentOption]--;
  }

  int GetValue(Option option) {
    return options[option];
  }
};
constexpr int Menu::optionCount;
constexpr const char *Menu::optionNames[optionCount];

static Menu menu;

bool DrawMenu(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display) {
  if (!menu.show)
    return false;

  display.setFont(u8g2_font_ncenB08_tr);
  display.setCursor(2, 8);
  display.setFont(u8g2_font_5x8_tr);
  print(display, "Menu");

  display.setCursor(58, 8);
  int j = menu.currentOption - 2;
  if (j + 5 >= menu.optionCount)
    j = menu.optionCount - 5;
  if (j < 0)
    j = 0;
  for (int i = 0; i < 5; i++) {
    int16_t x = display.getCursorX();
    int16_t y = display.getCursorY();

    if (menu.currentOption == j) {
      display.setCursor(x - 10, y);
      print(display, ">>");
    }
    display.setCursor(58, y);

    print(display, menu.optionNames[j], menu.options[j]);
    j++;
  }

  return true;
}

void print(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display, const char *fmt, ...) {
  char buf[128];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  int lineHeight = display.getAscent() - display.getDescent();
  int16_t x = display.getCursorX();
  int16_t y = display.getCursorY();

  for (const char *p = buf; *p; p++) {
    if (*p == '\n') {
      y += lineHeight + 2;
      display.setCursor(x, y);
    } else {
      display.print(*p);
    }
  }
}