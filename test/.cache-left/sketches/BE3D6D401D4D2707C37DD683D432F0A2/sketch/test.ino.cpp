#include <Arduino.h>
#line 1 "/home/slawek/dev/Klawiatura/test/test.ino"
#include "Adafruit_TinyUSB.h"
#include "KeyScanner.h"
#include "Hid.h"
#include "Bluetooth.h"
#include "USB.h"
#include "Keyboard.h"
#include "Display.h"
#include "Timers.h"

// Komunikacja między klawiaturami.
// Stabilny stan klawiszy.
//
// States like switch, button, clicker, hold clicker.
// Program aware layouty.
// Optymalizacja opóźnień i baterii.

#line 17 "/home/slawek/dev/Klawiatura/test/test.ino"
void setup();
#line 24 "/home/slawek/dev/Klawiatura/test/test.ino"
void loop();
#line 17 "/home/slawek/dev/Klawiatura/test/test.ino"
void setup() {
  Serial.begin(9600);
  KeyScanner::Init();
  Bluetooth::Init();
  usb.Begin();
}

void loop() {
  // Physical key state.
  delay(3);
  scanTimer.BeginSample();
  int physicalKeyState = KeyScanner::Scan();

  // Logical key state.
  KeyFunction activeKeyFunctions[32];
  int activeKeyFunctionCount = Keyboard::HandleKeys(physicalKeyState, activeKeyFunctions);
  scanTimer.EndSample();

  // Key state transmission.
  bltTimer.BeginSample();
  hid.PrepareRaports(activeKeyFunctions, activeKeyFunctionCount);
  Bluetooth::SendRaport();
  if(!Bluetooth::IsConnected())
    usb.SendRaport();
  bltTimer.EndSample();
  
  // Display drawing.
  drawTimer.BeginSample();
  Display::Draw();
  drawTimer.EndSample();
}

