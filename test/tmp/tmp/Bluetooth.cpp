#include "Defines.h"
#define CFG_MAX_CONNECTIONS MAX_CONNECTED_DEVICES
#include <bluefruit.h>
#include "Bluetooth.h"
#include "KeyboardBridge.h"

BLEDis bledis;
BLEHidAdafruit blehid;
int activeDevice = 0;
bool isOn = true;
int connectedCount = 0;
uint16_t connectedHandles[MAX_CONNECTED_DEVICES];
char connectedDevicesNames[MAX_CONNECTED_DEVICES][64];

void ConnectedCallback(uint16_t conn_handle) {
    BLEConnection *connection = Bluefruit.Connection(conn_handle);
    connectedDevicesNames[connectedCount][connection->getPeerName(connectedDevicesNames[connectedCount], 64)] = 0;
    connectedDevicesNames[connectedCount][63] = 0;

    if (strcmp(connectedDevicesNames[connectedCount], IS_RIGHT_SIDE ? "BLE_Keyboard_L" : "BLE_Keyboard_R") == 0) return;

    connectedHandles[connectedCount] = conn_handle;

    Serial.print("Connected to ");
    Serial.println(connectedDevicesNames[connectedCount]);
    connectedCount++;
}

void DisconnectedCallback(uint16_t conn_handle, uint8_t reason) {
    int removeIndex = -1;
    for (int i = 0; i < connectedCount; i++) {
        if (connectedHandles[i] == conn_handle) {
            removeIndex = i;
            break;
        }
    }
    if (activeDevice > removeIndex) activeDevice--;

    Serial.print("Disconnected from ");
    Serial.println(connectedDevicesNames[removeIndex]);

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
    activeDevice = max(activeDevice, 0);
}

void Bluetooth::Init() {
    Bluefruit.begin(MAX_CONNECTED_DEVICES, 2);
    Bluefruit.setName(IS_RIGHT_SIDE ? "BLE_Keyboard_R" : "BLE_Keyboard_L");
    Bluefruit.setTxPower(0);

    bledis.setManufacturer("Adafruit");
    bledis.begin();
    blehid.begin();

    KeyboardBridge::Init();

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
    Bluefruit.Advertising.addService(KeyboardBridge::keyboardService);
    Bluefruit.Advertising.addService(KeyboardBridge::keyboardServiceClient);
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setFastTimeout(30);
    Bluefruit.Advertising.start(60);
}

void Bluetooth::SendRaport() {
    if (!isOn) return;

    if (isOn && !IsConnected() && !IsAdvertising() &&
        (hid.pressedCount + hid.modifier + hid.consumerKey + hid.buttons != 0))
        Reconnect();

    uint16_t activeHandle = connectedHandles[activeDevice];
    if (!hid.IsKeyboardRaportSame()) blehid.keyboardReport(activeHandle, hid.modifier, hid.keycodes);
    if (!hid.IsConsumerRaportSame()) blehid.consumerReport(activeHandle, hid.consumerKey);
    if (!hid.IsMouseRaportSame()) blehid.mouseReport(activeHandle, hid.buttons, hid.mouseX, hid.mouseY, hid.scroll);
}

void Bluetooth::SetActiveDevice(int id) { activeDevice = id; }

int Bluetooth::GetActiveDevice() { return activeDevice; }

int Bluetooth::GetConnectedDeviceCount() { return Bluefruit.connected(); }

const char (*Bluetooth::GetConnectedDeviceNames())[64] { return connectedDevicesNames; }

void Bluetooth::Advertise(int timeOut) { Bluefruit.Advertising.start(timeOut); }

void Bluetooth::Disconnect() {
    if (isOn) return;
    Bluefruit.Advertising.restartOnDisconnect(false);
    Bluefruit.Advertising.stop();
    KeyboardBridge::SetDown();

    for (int i = 0; i < connectedCount; i++) { Bluefruit.disconnect(connectedHandles[i]); }
}

void Bluetooth::Reconnect() {
    if (!isOn) return;

    Bluefruit.Advertising.restartOnDisconnect(true);
    Advertise();
    KeyboardBridge::SetUp();
}

bool Bluetooth::IsConnected() { return Bluefruit.connected(); }

bool Bluetooth::IsAdvertising() { return Bluefruit.Advertising.isRunning(); }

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
