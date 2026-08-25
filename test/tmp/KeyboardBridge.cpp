#include "KeyboardBridge.h"
#include "Bluetooth.h"

bool KeyboardData::operator==(const KeyboardData &o) { return memcmp(this, &o, sizeof(KeyboardData)) == 0; }
bool KeyboardData::operator!=(const KeyboardData &o) { return !(*this == o); }

KeyboardData &KeyboardData::operator=(const KeyboardData &o) {
    if (this == &o) return *this;
    memcpy(this, &o, sizeof(KeyboardData));

    return *this;
}

KeyboardData KeyboardBridge::data;
KeyboardData KeyboardBridge::lastSendData;
uint16_t KeyboardBridge::bridgeConnectionHandle = BLE_CONN_HANDLE_INVALID;
bool KeyboardBridge::isUp = false;

#ifdef CENTRAL_DEVICE
BLEClientService keyboardServiceClient(SERVICE_UUID);
BLEClientCharacteristic keyboardDataClient(DATA_UUID);
#else
BLEService keyboardService(SERVICE_UUID);
BLECharacteristic keyboardData(DATA_UUID);
#endif

void KeyboardBridge::Init() {
#ifdef CENTRAL_DEVICE
    Bluefruit.Central.setConnIntervalMS(7.5, 7.5);
    Bluefruit.Central.setConnectCallback(KeyboardBridge::BridgeConnectedCallback);
    Bluefruit.Central.setDisconnectCallback(KeyboardBridge::BridgeDisconnectedCallback);
    Bluefruit.Scanner.setRxCallback(KeyboardBridge::ScanCallback);
    // Bluefruit.Scanner.filterRssi(-80);
    // Bluefruit.Scanner.filterUuid(BLEUuid(SERVICE_UUID));
    Bluefruit.Scanner.setInterval(160, 80);
    Bluefruit.Scanner.useActiveScan(true);
#else
    Bluetooth::advertising.bridgeNeedsAdvertising = true;
    Bluetooth::advertising.UpdateAdvertising();
#endif

    SetUp();
}

void KeyboardBridge::InitServices() {
#ifdef CENTRAL_DEVICE
    keyboardServiceClient.begin();
    keyboardDataClient.setNotifyCallback(KeyboardBridge::NotificationReceivedCallback);
    keyboardDataClient.begin();
#else
    keyboardService.begin();
    keyboardData.setProperties(CHR_PROPS_NOTIFY | CHR_PROPS_WRITE);
    keyboardData.setPermission(SECMODE_OPEN, SECMODE_OPEN);
    keyboardData.setFixedLen(sizeof(KeyboardData));
    keyboardData.setWriteCallback(KeyboardBridge::WriteCallback);
    keyboardData.begin();
    Bluefruit.Advertising.addService(keyboardService);
#endif
}

bool KeyboardBridge::IsUp() { return isUp; }

void KeyboardBridge::SetDown() {
    isUp = false;

#ifdef CENTRAL_DEVICE
    Bluefruit.Scanner.restartOnDisconnect(false);
    Bluefruit.Scanner.stop();
#else
    Bluetooth::advertising.bridgeNeedsAdvertising = false;
    Bluetooth::advertising.UpdateAdvertising();
#endif
    if (bridgeConnectionHandle != BLE_CONN_HANDLE_INVALID) Bluefruit.disconnect(bridgeConnectionHandle);
}

void KeyboardBridge::SetUp() {
    if (isUp) return;

#ifdef CENTRAL_DEVICE
    Bluefruit.Scanner.restartOnDisconnect(true);
    Bluefruit.Scanner.start(15);
#else
    Bluetooth::advertising.bridgeNeedsAdvertising = true;
    Bluetooth::advertising.UpdateAdvertising();
#endif
}

const KeyboardData &KeyboardBridge::GetData() { return data; }

void KeyboardBridge::SendData(const KeyboardData &data) {
    if (!IsUp()) return;
    if (lastSendData == data) return;

#ifdef CENTRAL_DEVICE
    if (keyboardDataClient.write(&data, sizeof(KeyboardData))) lastSendData = data;
#else
    if (keyboardData.notify(&data, sizeof(KeyboardData))) lastSendData = data;
#endif
}

bool KeyboardBridge::IsBridgeDevice(uint16_t conn_handle) {
    if (bridgeConnectionHandle != BLE_CONN_HANDLE_INVALID) return conn_handle == bridgeConnectionHandle;

    char name[64];
    BLEConnection *connection = Bluefruit.Connection(conn_handle);
    name[connection->getPeerName(name, 64)] = 0;
    name[63] = 0;

    return strcmp(name, IS_RIGHT_SIDE ? "BLE_Keyboard_L" : "BLE_Keyboard_R") == 0;
}

void KeyboardBridge::DataReceivedCallback(uint8_t *data, uint16_t len) {
    if (len != sizeof(KeyboardData)) return;
    memcpy(&KeyboardBridge::data, data, sizeof(KeyboardData));
}

void KeyboardBridge::NotificationReceivedCallback(BLEClientCharacteristic *chr, uint8_t *data, uint16_t len) {
    DataReceivedCallback(data, len);
}

void KeyboardBridge::WriteCallback(uint16_t conn_handle, BLECharacteristic *chr, uint8_t *data, uint16_t len) {
    DataReceivedCallback(data, len);
}

#ifdef CENTRAL_DEVICE
void KeyboardBridge::ScanCallback(ble_gap_evt_adv_report_t *report) {
    if (IsUp()) return;

    uint8_t name[32];
    uint8_t len =
        Bluefruit.Scanner.parseReportByType(report, BLE_GAP_AD_TYPE_COMPLETE_LOCAL_NAME, name, sizeof(name) - 1);
    if (len > 0) {
        name[len] = '\0';
        if (strcmp((char *)name, IS_RIGHT_SIDE ? "BLE_Keyboard_L" : "BLE_Keyboard_R") == 0) {
            if (Bluefruit.Central.connect(report)) { Bluefruit.Scanner.stop(); }
        }
    }
}
#endif

void KeyboardBridge::BridgeConnectedCallback(uint16_t conn_handle) {
#ifdef CENTRAL_DEVICE
    if (!keyboardServiceClient.discover(conn_handle)) return;
    if (!keyboardDataClient.discover()) return;
    keyboardDataClient.enableNotify();
#endif
    Bluefruit.Connection(conn_handle)->requestConnectionParameter(40, 499, 100);
    bridgeConnectionHandle = conn_handle;
    KeyboardBridge::isUp = true;
}

void KeyboardBridge::BridgeDisconnectedCallback(uint16_t conn_handle, uint8_t reason) {
    isUp = false;
    bridgeConnectionHandle = BLE_CONN_HANDLE_INVALID;
}
