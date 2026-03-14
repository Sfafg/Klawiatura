//#define LEFT_SIDE
#include "Adafruit_TinyUSB.h"
#include "KeyFunction.h"
#include "Hid.h"
#include "Bluetooth.h"
#include "USB.h"
#include "Menu.h"
#include "Keyboard.h"
#include "Display.h"
#include "Timers.h"

void setup() {
  Serial.begin(9600);
  Bluefruit.begin();
  menu.Begin();
  keyboard.Begin();
  bluetooth.Begin();
  usb.Begin();
  DisplayInit();
}

void loop() {
  auto start = millis();
  if (menu.GetValue(Menu::Option::SleepTime) >= 0)
    delay(menu.GetValue(Menu::Option::SleepTime));
  keyboard.Scan();
  hid.Clear();

  for (int i = 0; i < 25; i++)
    if (keyboard.GetKeyState(i))
      hid.PressKey(keyboard.GetKeyFunction(i));

  auto end = millis();
  scanTimer.AddSample(end - start);

  start = millis();
  bluetooth.SendRaport();
  usb.SendRaport();
  end = millis();
  bltTimer.AddSample(end - start);

  start = millis();
  static int lastDrawTime = millis();
  if (millis() - lastDrawTime > menu.GetValue(Menu::Option::DrawDelay)) {
    DisplayDraw();
    lastDrawTime = millis();
  }
  end = millis();
  drawTimer.AddSample(end - start);
}