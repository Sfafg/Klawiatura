#pragma once
#include <U8g2lib.h>

#define SAMPLE_COUNT 2028
class Timer {
  uint8_t samples[SAMPLE_COUNT];
  int sampleCount = 0;
public:
  void AddSample(uint8_t sample) {
    samples[sampleCount++ % SAMPLE_COUNT] = sample;
  }
  uint8_t Max() const {
    uint8_t max = samples[0];
    for (int i = 1; i < SAMPLE_COUNT; i++)
      if (samples[i] > max) max = samples[i];
    return max;
  }
};
static Timer scanTimer;
static Timer bltTimer;
static Timer drawTimer;

void DrawTimers(U8G2_SSD1306_128X64_NONAME_1_HW_I2C& display) {
  display.setFont(u8g2_font_ncenB08_tr);
  display.setCursor(70, 20);
  display.print(scanTimer.Max());
  display.print("ms.");
  display.setCursor(70, 30);
  display.print(bltTimer.Max());
  display.print("ms.");
  display.setCursor(70, 40);
  display.print(drawTimer.Max());
  display.print("ms.");
}