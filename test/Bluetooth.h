#pragma once
#include "KeyFunction.h"
#include "Hid.h"

struct Advertising {
    bool bridgeNeedsAdvertising = false;
    bool bluetoothNeedsAdvertising = false;

    void UpdateAdvertising();
};

class Bluetooth {
    static Advertising advertising;
    friend class KeyboardBridge;

  public:
    static void Init();
    static void SendRaport();

    static void SetActiveDevice(int id);
    static int GetActiveDevice();
    static int GetConnectedDeviceCount();
    static const char (*GetConnectedDeviceNames())[64];

    static void Advertise(int timeOut = 15);

    static void Disconnect();
    static void Reconnect();
    static bool IsConnected();
    static bool IsAdvertising();
    static bool IsScanning();

    static void TurnOff();
    static void TurnOn();
    static bool IsOn();

  private:
    static void ConnectedCallback(uint16_t conn_handle);
    static void DisconnectedCallback(uint16_t conn_handle, uint8_t reason);
    static void BleUArtCommunicationCallback(uint16_t conn_handle);
};
