#include "usb_hid.h"

const uint8_t usb_hid_report_descriptor[] = {USB_HID_REPORT_DESCRIPTOR_BYTES};

bool usb_hid_keyboard_send_key(uint8_t keycode) {
  uint8_t keycodes[6] = {keycode};

  if (!tud_mounted() || !tud_hid_ready()) {
    return false;
  }

  return tud_hid_keyboard_report(USB_HID_REPORT_ID, 0, keycodes);
}

bool usb_hid_keyboard_release(void) {
  if (!tud_mounted() || !tud_hid_ready()) {
    return false;
  }

  return tud_hid_keyboard_report(USB_HID_REPORT_ID, 0, NULL);
}

uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance) {
  (void)instance;
  return usb_hid_report_descriptor;
}

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id,
                               hid_report_type_t report_type, uint8_t *buffer,
                               uint16_t reqlen) {
  (void)instance;
  (void)report_id;
  (void)report_type;
  (void)buffer;
  (void)reqlen;

  return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id,
                           hid_report_type_t report_type, uint8_t const *buffer,
                           uint16_t bufsize) {
  (void)instance;
  if (report_id != USB_HID_REPORT_ID && report_type != HID_REPORT_TYPE_OUTPUT) {
    return;
  }
  if (bufsize < 1) {
    return;
  }
  uint8_t leds = buffer[0];

  bool num_lock = leds & KEYBOARD_LED_NUMLOCK;

  if (num_lock) {
    toggle_state(2, true);
  } else {
    toggle_state(2, false);
  }
}
