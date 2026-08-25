#line 1 "/home/slawek/dev/Klawiatura/test/USB.h"
#pragma once
#include "KeyFunction.h"
#include "Hid.h"
#include <bluefruit.h>
#include "Adafruit_TinyUSB.h"

class USB {
    Adafruit_USBD_HID usb_hid;

  public:
    void Begin();
    void SendRaport();
};
USB usb;

void USB::Begin() {
    static uint8_t const desc_hid_report[] = {
        TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(1)), TUD_HID_REPORT_DESC_MOUSE(HID_REPORT_ID(2)),
        TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(3))
    };
    if (!TinyUSBDevice.isInitialized()) { TinyUSBDevice.begin(0); }
    usb_hid.setPollInterval(2);
    usb_hid.setReportDescriptor(desc_hid_report, sizeof(desc_hid_report));
#ifdef LEFT_SIDE
    usb_hid.setStringDescriptor("Keyboard_L");
#else
    usb_hid.setStringDescriptor("Keyboard_R");
#endif
    usb_hid.begin();

    if (TinyUSBDevice.mounted()) {
        TinyUSBDevice.detach();
        delay(100);
        TinyUSBDevice.attach();
    }
}

void USB::SendRaport() {
#ifdef TINYUSB_NEED_POLLING_TASK
    TinyUSBDevice.task();
#endif
    if (!TinyUSBDevice.mounted()) return;
    if (!usb_hid.ready()) return;

    if (!hid.IsKeyboardRaportSame()) usb_hid.keyboardReport(1, hid.modifier, hid.keycodes);
    if (!hid.IsConsumerRaportSame()) usb_hid.sendReport16(3, hid.consumerKey);
    if (!hid.IsMouseRaportSame()) usb_hid.mouseReport(2, hid.buttons, hid.mouseX, hid.mouseY, hid.scroll, 0);
}
