#pragma once
#include <U8g2lib.h>

#define SAMPLE_COUNT 2028
class Timer {
    uint8_t samples[SAMPLE_COUNT];
    uint32_t start;
    int sampleCount = 0;

  public:
    void BeginSample();
    void EndSample();
    void AddSample(uint8_t sample);
    uint8_t Max() const;
};
extern Timer scanTimer;
extern Timer bltTimer;
extern Timer drawTimer;

void DrawTimers(U8G2_SSD1306_128X64_NONAME_1_HW_I2C &display);
