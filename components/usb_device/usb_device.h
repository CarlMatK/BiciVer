#pragma once
#include "class/hid/hid_device.h"
#include "device/usbd.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "tinyusb.h"
#include "tinyusb_default_config.h"
#include <stdint.h>
#include <tusb_config.h>

#define TUSB_DESC_TOTAL_LEN \
    (TUD_CONFIG_DESC_LEN + TUD_HID_DESC_LEN)
static const gpio_num_t pin_dp = 20;
static const gpio_num_t pin_dm = 19;
static const char *TAG = "usb_device";
extern const char *hid_string_descriptor[5];
extern const uint8_t tusb_report_descriptor[];
extern const uint8_t tusb_configuration_descriptor[];
//* funciones para el controlador tinyusb
esp_err_t set_new_tiny_desc_config(tinyusb_config_t *desc_config);
esp_err_t set_new_tiny_task_config(tinyusb_config_t *task_config);
void init_tiny_usbdriver(void);

//* funciones que responden a callbacks
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance);
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id,
                               hid_report_type_t report_type, uint8_t *buffer,
                               uint16_t reqlen);
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id,
                           hid_report_type_t report_type, uint8_t const *buffer,
                           uint16_t bufsize);
void tud_suspend_cb(bool remote_wakeup_en);

//* funciones para el dispositivo hid
esp_err_t usb_init_hid_device(void); // todo: implementar despues
