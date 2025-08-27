#pragma once
#include <U8g2lib.h>
class Image {
  const uint8_t* data;
  int width;
  int height;
public:
  template<int TSize>
  Image(const uint8_t (&data)[TSize], int width, int height)
    : data(data), width(width), height(height) {}

  void Draw(U8G2_SSD1306_128X64_NONAME_1_HW_I2C & display, int x, int y) const {
    display.drawXBMP(x, y, width, height, data);
  }
};