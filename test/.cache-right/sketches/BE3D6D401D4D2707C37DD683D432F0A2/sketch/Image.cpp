#line 1 "/home/slawek/dev/Klawiatura/test/Image.cpp"
#include "Image.h"

Image::Image() {};
Image::Image(const uint8_t *data, int width, int height) : data(data), width(width), height(height) {}

void Image::Draw(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display, int x, int y) const {
    display.drawXBMP(x, y, width, height, data);
}
