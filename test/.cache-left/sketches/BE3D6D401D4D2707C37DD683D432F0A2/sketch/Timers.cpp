#line 1 "/home/slawek/dev/Klawiatura/test/Timers.cpp"
#include "Timers.h"

void Timer::BeginSample() { start = millis(); }
void Timer::EndSample() {
    uint32_t end = millis();
    AddSample(end - start);
}
void Timer::AddSample(uint8_t sample) { samples[sampleCount++ % SAMPLE_COUNT] = sample; }
uint8_t Timer::Max() const {
    uint8_t max = samples[0];
    for (int i = 1; i < SAMPLE_COUNT; i++)
        if (samples[i] > max) max = samples[i];
    return max;
}

Timer scanTimer;
Timer bltTimer;
Timer drawTimer;

