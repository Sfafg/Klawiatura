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
    static const char (*GetConnectedDeviceNames())[64];

    static void Advertise(int timeOut = 60);

    static void Disconnect();
    static void Reconnect();
    static bool IsConnected();
    static bool IsAdvertising();
    static bool IsScanning();

    static void TurnOff();
    static void TurnOn();
    static bool IsOn();
};
