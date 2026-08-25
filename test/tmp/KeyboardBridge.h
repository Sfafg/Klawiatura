#pragma once
#include "Defines.h"
#include <bluefruit.h>

struct KeyboardData {
    uint8_t modifiers;

    bool operator==(const KeyboardData &);
    bool operator!=(const KeyboardData &);
    KeyboardData &operator=(const KeyboardData &);
};

class KeyboardBridge {
    friend class Bluetooth;
    static KeyboardData data;
    static KeyboardData lastSendData;
    static uint16_t bridgeConnectionHandle;
    static bool isUp;

  public:
    static void Init();
    static void InitServices();
    static bool IsUp();
    static void SetDown();
    static void SetUp();
    static const KeyboardData &GetData();
    static void SendData(const KeyboardData &data);
    static void BridgeConnectedCallback(uint16_t conn_handle);
    static void BridgeDisconnectedCallback(uint16_t conn_handle, uint8_t reason);

    static bool IsBridgeDevice(uint16_t conn_handle);

  private:
    static void DataReceivedCallback(uint8_t *data, uint16_t len);
    static void NotificationReceivedCallback(BLEClientCharacteristic *chr, uint8_t *data, uint16_t len);
    static void WriteCallback(uint16_t conn_handle, BLECharacteristic *chr, uint8_t *data, uint16_t len);
    static void ScanCallback(ble_gap_evt_adv_report_t *report);
};
