#line 1 "/home/slawek/dev/Klawiatura/test/Bluetooth.h"
#pragma once
#include "KeyFunction.h"
#include "Hid.h"

class Bluetooth {
  public:
    static void Init();
    static void SendRaport();

    static void SetActiveDevice(int id);
    static int GetActiveDevice();
    static int GetConnectedDeviceCount();
    static const char *const *GetConnectedDeviceNames();

    static void Advertise(int timeOut = 60);

    static void Disconnect();
    static void Reconnect();
    static bool IsConnected();
    static bool IsSearching();
    static bool IsScanning();

    static void TurnOff();
    static void TurnOn();
    static bool IsOn();
};
