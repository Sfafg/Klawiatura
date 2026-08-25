#line 1 "/home/slawek/dev/Klawiatura/test/Image.h"
#pragma once
#include <U8g2lib.h>
class Image {
    const uint8_t *data;
    int width;
    int height;

  public:
    Image();
    Image(const uint8_t *data, int width, int height);

    void Draw(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display, int x, int y) const;
};
