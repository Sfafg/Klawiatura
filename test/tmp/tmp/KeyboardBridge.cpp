#include "KeyboardBridge.h"

bool KeyboardData::operator==(const KeyboardData &o) { return memcmp(this, &o, sizeof(KeyboardData)) == 0; }
bool KeyboardData::operator!=(const KeyboardData &o) { return !(*this == o); }

KeyboardData &KeyboardData::operator=(const KeyboardData &o) {
    if (this == &o) return *this;
    memcpy(this, &o, sizeof(KeyboardData));

    return *this;
}

KeyboardData KeyboardBridge::data;
KeyboardData KeyboardBridge::lastSendData;
uint16_t KeyboardBridge::centralConnectionHandle = BLE_CONN_HANDLE_INVALID;
bool KeyboardBridge::isUp = false;

BLEService KeyboardBridge::keyboardService(SERVICE_UUID);
BLECharacteristic KeyboardBridge::keyboardData(DATA_UUID);

BLEClientService KeyboardBridge::keyboardServiceClient(SERVICE_UUID);
BLEClientCharacteristic KeyboardBridge::keyboardDataClient(DATA_UUID);

void KeyboardBridge::Init() {
    keyboardService.begin();
    keyboardData.setProperties(CHR_PROPS_NOTIFY);
    keyboardData.setPermission(SECMODE_OPEN, SECMODE_NO_ACCESS);
    keyboardData.setFixedLen(sizeof(KeyboardData));
    keyboardData.begin();

    keyboardServiceClient.begin();
    keyboardDataClient.setNotifyCallback(KeyboardBridge::DataReceivedCallback);
    keyboardDataClient.begin();

    Bluefruit.Central.setConnectCallback(KeyboardBridge::CentralConnectedCallback);
    Bluefruit.Central.setDisconnectCallback(CentralDisconnectedCallback);
    Bluefruit.Scanner.setRxCallback(KeyboardBridge::ScanCallback);
    // Bluefruit.Scanner.filterRssi(-80);
    // Bluefruit.Scanner.filterUuid(BLEUuid(SERVICE_UUID));
    Bluefruit.Scanner.setInterval(160, 80);
    Bluefruit.Scanner.useActiveScan(true);
    SetUp();
}

bool KeyboardBridge::IsUp() { return isUp; }

void KeyboardBridge::SetDown() {
    if (!isUp) return;

    isUp = false;
    Bluefruit.Scanner.restartOnDisconnect(0);
    Bluefruit.Scanner.stop();
    Bluefruit.disconnect(centralConnectionHandle);
}

void KeyboardBridge::SetUp() {
    if (isUp) return;

    Bluefruit.Scanner.restartOnDisconnect(true);
    Bluefruit.Scanner.start(0);
}

const KeyboardData &KeyboardBridge::GetData() { return data; }

void KeyboardBridge::SendData(const KeyboardData &data) {
    if (!IsUp()) return;
    if (lastSendData == data) return;
    if (keyboardData.notify(&data, sizeof(KeyboardData))) { lastSendData = data; }
}

void KeyboardBridge::DataReceivedCallback(BLEClientCharacteristic *chr, uint8_t *data, uint16_t len) {
    if (len != sizeof(KeyboardData)) return;
    memcpy(&KeyboardBridge::data, data, sizeof(KeyboardData));
}

void KeyboardBridge::ScanCallback(ble_gap_evt_adv_report_t *report) {
    if (IsUp()) return;

    uint8_t name[32];
    uint8_t len =
        Bluefruit.Scanner.parseReportByType(report, BLE_GAP_AD_TYPE_COMPLETE_LOCAL_NAME, name, sizeof(name) - 1);
    if (len > 0) {
        name[len] = '\0';
        if (strcmp((char *)name, IS_RIGHT_SIDE ? "BLE_Keyboard_L" : "BLE_Keyboard_R") == 0) {
            Serial.println("FOUND");
            if (Bluefruit.Central.connect(report)) { Bluefruit.Scanner.stop(); }
        }
    }
}

void KeyboardBridge::CentralConnectedCallback(uint16_t conn_handle) {
    Serial.println("In central connected callback");
    if (!keyboardServiceClient.discover(conn_handle)) return;
    if (!keyboardDataClient.discover()) return;
    keyboardDataClient.enableNotify();
    centralConnectionHandle = conn_handle;
    KeyboardBridge::isUp = true;
}

void KeyboardBridge::CentralDisconnectedCallback(uint16_t conn_handle, uint8_t reason) {
    isUp = false;
    centralConnectionHandle = BLE_CONN_HANDLE_INVALID;
}
