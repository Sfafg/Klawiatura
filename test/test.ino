// #define LEFT_SIDE
#include "Adafruit_TinyUSB.h"
#include "KeyFunction.h"
#include "BleHid.h"
#include "Keyboard.h"
#include "Display.h"

void setup() {
  Serial.begin(9600);
  keyboard.Begin();
  bluetooth.Begin();
  DisplayInit();
}
// static int t = millis();
void loop() {
  // int ct = millis();
  // Serial.println(ct - t);
  // t = ct;
  keyboard.Scan();
  for (int i = 0; i < 25; i++)
    if (keyboard.GetKeyState(i))
      bluetooth.PressKey(keyboard.GetKeyFunction(i));

  bluetooth.SendRaport();
  DisplayDraw();
}