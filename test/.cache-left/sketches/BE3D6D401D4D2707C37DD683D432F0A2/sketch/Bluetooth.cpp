#line 1 "/home/slawek/dev/Klawiatura/test/Bluetooth.cpp"
#include "Defines.h"
#define CFG_MAX_CONNECTIONS MAX_CONNECTED_DEVICES
#include <bluefruit.h>
#include "Bluetooth.h"

BLEDis bledis;
BLEHidAdafruit blehid;
int activeDevice = 0;
bool isOn = true;
uint8_t connectedCount = 0;
uint16_t connectedHandles[MAX_CONNECTED_DEVICES];
char connectedDevicesNames[MAX_CONNECTED_DEVICES][64];
const char *connectedDevicesNamesPointers[MAX_CONNECTED_DEVICES];

#ifdef RIGHT_SIDE
BLEService keyboardService("12345678-1234-5678-1234-56789abcdef0");
BLECharacteristic keyboardData("12345678-1234-5678-1234-56789abcdef1");
#else
BLEClientService keyboardServiceClient("12345678-1234-5678-1234-56789abcdef0");
BLEClientCharacteristic keyboardDataClient("12345678-1234-5678-1234-56789abcdef1");
#endif

void ConnectedCallback(uint16_t conn_handle) {
    Serial.println("connected ");
    BLEConnection *connection = Bluefruit.Connection(conn_handle);
    connectedDevicesNames[connectedCount][connection->getPeerName(connectedDevicesNames[connectedCount], 64)] = 0;
    connectedDevicesNames[connectedCount][63] = 0;
    connectedHandles[connectedCount] = conn_handle;

    Serial.print(connectedDevicesNames[connectedCount]);
    connectedCount++;
}
void DisconnectedCallback(uint16_t conn_handle, uint8_t reason) {
    Serial.println("disconnected ");
    int removeIndex = 0;
    for (int i = 0; i < connectedCount; i++) {
        if (connectedHandles[i] == conn_handle) {
            removeIndex = i;
            Serial.print(connectedDevicesNames[i]);
            break;
        }
    }
    if (activeDevice > removeIndex) activeDevice--;

    if (removeIndex != connectedCount - 1) {
        memcpy(
            &connectedHandles[removeIndex], &connectedHandles[removeIndex + 1],
            sizeof(connectedHandles[0]) * (connectedCount - removeIndex - 1)
        );
        memcpy(
            &connectedDevicesNames[removeIndex], &connectedDevicesNames[removeIndex + 1],
            sizeof(connectedDevicesNames[0]) * (connectedCount - removeIndex - 1)
        );
    }

    connectedCount--;
    activeDevice = min(activeDevice, connectedCount - 1);
}

void DataReceivedCallback(BLEClientCharacteristic *chr, uint8_t *data, uint16_t len) {
    Serial.print("Received: ");
    for (uint16_t i = 0; i < len; i++) { Serial.printf("%02X ", data[i]); }
    Serial.println();
}

void ScanCallback(ble_gap_evt_adv_report_t *report) {
    uint8_t name[32];
    uint8_t len =
        Bluefruit.Scanner.parseReportByType(report, BLE_GAP_AD_TYPE_COMPLETE_LOCAL_NAME, name, sizeof(name) - 1);
    if (len > 0) {
        name[len] = '\0';
        Serial.println((char *)name);
        if (strcmp((char *)name, IS_RIGHT_SIDE ? "BLE_Keyboard_L" : "BLE_Keyboard_R") == 0) {
            if (Bluefruit.Central.connect(report)) {
                Serial.println("Connected with other keyboard");
                Bluefruit.Scanner.stop();
            }
        }
    }
}
#ifndef RIGHT_SIDE
void CentralConnectedCallback(uint16_t conn_handle) {
    Serial.println("Discovering service");
    if (!keyboardServiceClient.discover(conn_handle)) {
        Serial.println("Service discovery FAILED");
        return;
    }
    Serial.println("Discovering data service");
    if (!keyboardDataClient.discover()) return;

    Serial.println("Set callback");
    keyboardDataClient.setNotifyCallback(DataReceivedCallback);
    keyboardDataClient.enableNotify();
}
#endif

void Bluetooth::Init() {
    Bluefruit.begin(MAX_CONNECTED_DEVICES, 2);
    Bluefruit.setName(IS_RIGHT_SIDE ? "BLE_Keyboard_R" : "BLE_Keyboard_L");
    Bluefruit.setTxPower(0);

    bledis.setManufacturer("Adafruit");
    bledis.begin();
    blehid.begin();

    Bluefruit.Periph.setConnInterval(6, 9);
    Bluefruit.Periph.setConnSlaveLatency(1);
    Bluefruit.Periph.setConnSupervisionTimeout(100);
    Bluefruit.Periph.setConnectCallback(ConnectedCallback);
    Bluefruit.Periph.setDisconnectCallback(DisconnectedCallback);

    Bluefruit.Advertising.addName();
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
    Bluefruit.Advertising.addService(blehid);
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setFastTimeout(30);
    Bluefruit.Advertising.start(60);

#ifdef RIGHT_SIDE
    keyboardService.begin();
    keyboardData.setProperties(CHR_PROPS_NOTIFY);
    keyboardData.setPermission(SECMODE_OPEN, SECMODE_NO_ACCESS);
    keyboardData.setFixedLen(8);
    keyboardData.begin();
#else
    Bluefruit.Central.setConnectCallback(CentralConnectedCallback);
    Bluefruit.Scanner.setRxCallback(ScanCallback);
    Bluefruit.Scanner.restartOnDisconnect(true);
    // Bluefruit.Scanner.filterRssi(-80);
    Bluefruit.Scanner.setInterval(160, 80);
    Bluefruit.Scanner.useActiveScan(true);
    Bluefruit.Scanner.start(0);
#endif

    for (int i = 0; i < MAX_CONNECTED_DEVICES; i++) connectedDevicesNamesPointers[i] = connectedDevicesNames[i];
}

void Bluetooth::SendRaport() {
    if (!isOn) return;

    if (isOn && !IsConnected() && !IsSearching() &&
        (hid.pressedCount + hid.modifier + hid.consumerKey + hid.buttons != 0))
        Reconnect();

    uint16_t activeHandle = connectedHandles[activeDevice];
    if (!hid.IsKeyboardRaportSame()) blehid.keyboardReport(activeHandle, hid.modifier, hid.keycodes);
    if (!hid.IsConsumerRaportSame()) blehid.consumerReport(activeHandle, hid.consumerKey);
    if (!hid.IsMouseRaportSame()) blehid.mouseReport(activeHandle, hid.buttons, hid.mouseX, hid.mouseY, hid.scroll);

#ifdef RIGHT_SIDE
    uint8_t report[8] = {hid.modifier,    0,
                         hid.keycodes[0], hid.keycodes[1],
                         hid.keycodes[2], hid.keycodes[3],
                         hid.keycodes[4], hid.keycodes[5]};

    keyboardData.notify(report, sizeof(report));
#endif
}

void Bluetooth::SetActiveDevice(int id) { activeDevice = id; }

int Bluetooth::GetActiveDevice() { return activeDevice; }

int Bluetooth::GetConnectedDeviceCount() { return Bluefruit.connected(); }

const char *const *Bluetooth::GetConnectedDeviceNames() { return connectedDevicesNamesPointers; }

void Bluetooth::Advertise(int timeOut) { Bluefruit.Advertising.start(60); }

void Bluetooth::Disconnect() {
    if (isOn) return;
    Bluefruit.Advertising.restartOnDisconnect(false);
    Bluefruit.Advertising.stop();
    Bluefruit.Scanner.restartOnDisconnect(false);
    Bluefruit.Scanner.stop();

    uint8_t c = Bluefruit.connected();
    uint16_t handles[6];
    Bluefruit.getConnectedHandles(handles, c);
    for (int i = 0; i < c; i++) { Bluefruit.disconnect(handles[i]); }
}

void Bluetooth::Reconnect() {
    if (!isOn) return;

    Bluefruit.Advertising.restartOnDisconnect(true);
    Advertise();

    if (IS_LEFT_SIDE) {
        Bluefruit.Scanner.restartOnDisconnect(true);
        Bluefruit.Scanner.start(0);
    }
}

bool Bluetooth::IsConnected() { return Bluefruit.connected(); }

bool Bluetooth::IsSearching() { return Bluefruit.Advertising.isRunning(); }

bool Bluetooth::IsScanning() { return Bluefruit.Scanner.isRunning(); }

void Bluetooth::TurnOff() {
    isOn = false;
    Disconnect();
}

void Bluetooth::TurnOn() {
    isOn = true;
    Reconnect();
}

bool Bluetooth::IsOn() { return isOn; }
