#include "Adafruit_TinyUSB.h"
#include "KeyScanner.h"
#include "Hid.h"
#include "Bluetooth.h"
#include "USB.h"
#include "Keyboard.h"
#include "KeyboardBridge.h"
#include "Display.h"
#include "Timers.h"

// Naprawić to że delay jest duży gdy jest połączony z więcej niż jednym urządzeniem.
//
// Program aware layouty.
// Optymalizacja opóźnień i baterii.

void setup() {
  // Serial.begin(9600);
  // delay(2000);
  
  KeyScanner::Init();
  Bluetooth::Init();
  usb.Begin();
  totalTimer.BeginSample();
}

void loop() {
  totalTimer.EndSample();
  totalTimer.BeginSample();
  // Physical key state.
  delay(7);
  scanTimer.BeginSample();
  int physicalKeyState = KeyScanner::Scan();

  // GetOtherKeyboard's state.
  // const KeyboardData& otherState = KeyboardBridge::GetData(); 

  // Logical key state.
  KeyFunction activeKeyFunctions[32];
  int activeKeyFunctionCount = Keyboard::HandleKeys(physicalKeyState, activeKeyFunctions);
  scanTimer.EndSample();

  // Key state transmission.
  bltTimer.BeginSample();
  hid.PrepareRaports(activeKeyFunctions, activeKeyFunctionCount);
  sendDataTimer.BeginSample();
  // KeyboardBridge::SendData({hid.modifier});
  // hid.modifier |=otherState.modifiers;
  sendDataTimer.EndSample();

  Bluetooth::SendRaport();
  if(!Bluetooth::IsConnected())
    usb.SendRaport();

  bltTimer.EndSample();
 
  // Display drawing.
  drawTimer.BeginSample();
  Display::Draw();
  drawTimer.EndSample();
}
