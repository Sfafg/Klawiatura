#include "Menu.h"

Adafruit_FlashTransport_SPI flashTransport(SS, SPI);
Adafruit_SPIFlash flash(&flashTransport);
FatVolume fatfs;
File32 configFile;

constexpr int Menu::optionCount;
constexpr const char *Menu::optionNames[optionCount];
Menu menu;

bool DrawMenu(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display) {
    if (!menu.show) return false;

    display.setFont(u8g2_font_ncenB08_tr);
    display.setCursor(2, 8);
    display.setFont(u8g2_font_5x8_tr);
    print(display, "Menu");

    display.setCursor(58, 8);
    int j = menu.currentOption - 2;
    if (j + 5 >= menu.optionCount) j = menu.optionCount - 5;
    if (j < 0) j = 0;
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
