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
extern Timer totalTimer;
extern Timer scanTimer;
extern Timer bltTimer;
extern Timer sendDataTimer;
extern Timer drawTimer;
