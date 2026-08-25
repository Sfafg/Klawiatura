#include "Defines.h"
#define CFG_MAX_CONNECTIONS (MAX_CONNECTED_DEVICES)
#include <bluefruit.h>
#include "Bluetooth.h"
#include "KeyboardBridge.h"
#include "Keyboard.h"

void Advertising::UpdateAdvertising() {
    if (bluetoothNeedsAdvertising || bridgeNeedsAdvertising) {
        Bluefruit.Advertising.restartOnDisconnect(true);
        Bluefruit.Advertising.start(15);
    } else {
        Bluefruit.Advertising.restartOnDisconnect(false);
        Bluefruit.Advertising.stop();
    }
}

BLEUart bleuart;
BLEDis bledis;
BLEHidAdafruit blehid;
int activeDevice = 0;
bool isOn = true;
int connectedCount = 0;
uint16_t connectedHandles[MAX_CONNECTED_DEVICES];
char connectedDevicesNames[MAX_CONNECTED_DEVICES][64];
Advertising Bluetooth::advertising;

void Bluetooth::ConnectedCallback(uint16_t conn_handle) {
    if (KeyboardBridge::IsBridgeDevice(conn_handle)) {
        KeyboardBridge::BridgeConnectedCallback(conn_handle);
        return;
    }

    BLEConnection *connection = Bluefruit.Connection(conn_handle);
    connectedDevicesNames[connectedCount][connection->getPeerName(connectedDevicesNames[connectedCount], 64)] = 0;
    connectedDevicesNames[connectedCount][63] = 0;
    connectedHandles[connectedCount] = conn_handle;
    if (connectedCount == activeDevice) connection->requestConnectionParameter(6, 0, 400);
    else connection->requestConnectionParameter(1000, 499, 100);

    connectedCount++;

    if (!KeyboardBridge::IsUp()) Bluetooth::advertising.UpdateAdvertising();
}

void Bluetooth::DisconnectedCallback(uint16_t conn_handle, uint8_t reason) {
    if (KeyboardBridge::IsBridgeDevice(conn_handle)) {
        KeyboardBridge::BridgeDisconnectedCallback(conn_handle, reason);
        return;
    }

    int removeIndex = -1;
    for (int i = 0; i < connectedCount; i++) {
        if (connectedHandles[i] == conn_handle) {
            removeIndex = i;
            break;
        }
    }
    if (removeIndex == -1) return;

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
    activeDevice = max(activeDevice, 0);
}

void Bluetooth::BleUArtCommunicationCallback(uint16_t conn_handle) {
    while (bleuart.available()) {
        char c = bleuart.read();
        if (c >= '0' && c <= '9') Keyboard::currentLayer = (c - '0') * 2;
    }
}

void Bluetooth::Init() {
    Bluefruit.begin(MAX_CONNECTED_DEVICES, 0);
    Bluefruit.setName(IS_RIGHT_SIDE ? "BLE_Keyboard_R" : "BLE_Keyboard_L");
    Bluefruit.setTxPower(0);

    bledis.setManufacturer("Adafruit");
    bledis.begin();
    blehid.begin();

    bleuart.begin();
    bleuart.setRxCallback(Bluetooth::BleUArtCommunicationCallback);

    Bluefruit.Periph.setConnIntervalMS(7.5, 7.5);
    Bluefruit.Periph.setConnSlaveLatency(499);
    Bluefruit.Periph.setConnSupervisionTimeout(100);
    Bluefruit.Periph.setConnectCallback(Bluetooth::ConnectedCallback);
    Bluefruit.Periph.setDisconnectCallback(Bluetooth::DisconnectedCallback);

    Bluefruit.Advertising.addName();
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
    Bluefruit.Advertising.addService(blehid);
    // Bluefruit.Advertising.addService(bleuart);
    KeyboardBridge::InitServices();
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setFastTimeout(30);
    advertising.bluetoothNeedsAdvertising = true;
    advertising.UpdateAdvertising();

    KeyboardBridge::Init();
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

void Bluetooth::SetActiveDevice(int id) {
    Bluefruit.Connection(connectedHandles[activeDevice])->requestConnectionParameter(1000, 499, 100);
    Bluefruit.Connection(connectedHandles[id])->requestConnectionParameter(6, 0, 400);
    activeDevice = id;
}

int Bluetooth::GetActiveDevice() { return activeDevice; }

int Bluetooth::GetConnectedDeviceCount() { return connectedCount; }

const char (*Bluetooth::GetConnectedDeviceNames())[64] { return connectedDevicesNames; }

void Bluetooth::Advertise(int timeOut) {
    advertising.bluetoothNeedsAdvertising = true;
    Bluefruit.Advertising.start(timeOut);
}

void Bluetooth::Disconnect() {
    if (isOn) return;

    advertising.bluetoothNeedsAdvertising = false;
    advertising.UpdateAdvertising();
    KeyboardBridge::SetDown();

    for (int i = connectedCount - 1; i >= 0; i--) { Bluefruit.disconnect(connectedHandles[i]); }
}

void Bluetooth::Reconnect() {
    if (!isOn) return;

    advertising.bluetoothNeedsAdvertising = true;
    advertising.UpdateAdvertising();
    KeyboardBridge::SetUp();
}

bool Bluetooth::IsConnected() { return connectedCount != 0; }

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
