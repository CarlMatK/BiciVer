#pragma once

#include "class/hid/hid.h"
#include "class/hid/hid_device.h"
#include "sensores.h"
#include "tusb.h"
#include <stdbool.h>
#include <stdint.h>

#define USB_HID_REPORT_ID 1
#define USB_HID_INTERFACE_NUMBER 0
#define USB_HID_ENDPOINT_ADDRESS 0x81
#define USB_HID_ENDPOINT_SIZE 16
#define USB_HID_POLL_INTERVAL_MS 10
#define USB_HID_STRING_INDEX 4

#define USB_HID_REPORT_DESCRIPTOR_BYTES                                        \
  TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(USB_HID_REPORT_ID))

extern const uint8_t usb_hid_report_descriptor[];

bool usb_hid_keyboard_send_key(uint8_t keycode);
bool usb_hid_keyboard_release(void);

uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance);
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id,
                               hid_report_type_t report_type, uint8_t *buffer,
                               uint16_t reqlen);
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id,
                           hid_report_type_t report_type, uint8_t const *buffer,
                           uint16_t bufsize);