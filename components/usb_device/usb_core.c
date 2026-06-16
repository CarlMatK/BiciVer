#include "usb_core.h"

#include <stdint.h>
#include <stdio.h>

#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "tinyusb_default_config.h"
#include "usb_hid.h"

#define USB_DEVICE_DESC_TOTAL_LEN (TUD_CONFIG_DESC_LEN + TUD_HID_DESC_LEN)

static const char *TAG = "usb_core";

static const char *usb_string_descriptors[] = {
    (char[]){0x09, 0x04}, // 0: supported language = English (0x0409)
    "TinyUSB",            // 1: Manufacturer
    "TinyUSB Device",     // 2: Product
    "123456",             // 3: Serial
    "HID keyboard",       // 4: HID interface
};

static const uint8_t usb_configuration_descriptor[] = {
    TUD_CONFIG_DESCRIPTOR(1, 1, 0, USB_DEVICE_DESC_TOTAL_LEN,
                          TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 100),
    TUD_HID_DESCRIPTOR(USB_HID_INTERFACE_NUMBER, USB_HID_STRING_INDEX, false,
                       sizeof((uint8_t[]){USB_HID_REPORT_DESCRIPTOR_BYTES}),
                       USB_HID_ENDPOINT_ADDRESS, USB_HID_ENDPOINT_SIZE,
                       USB_HID_POLL_INTERVAL_MS),
};

esp_err_t usb_core_init(void) {
  tinyusb_config_t config = TINYUSB_DEFAULT_CONFIG();

  ESP_RETURN_ON_ERROR(usb_core_apply_descriptor_config(&config), TAG,
                      "No se pudo configurar TinyUSB");
  // ESP_RETURN_ON_ERROR(usb_core_apply_task_config(&config), TAG,
  //                     "No se pudo configurar la tarea de TinyUSB");

  ESP_ERROR_CHECK(tinyusb_driver_install(&config));
  ESP_LOGI(TAG, "TinyUSB inicializado");
  return ESP_OK;
}

esp_err_t usb_core_apply_descriptor_config(tinyusb_config_t *config) {
  if (config == NULL) {
    return ESP_ERR_INVALID_ARG;
  }

  config->descriptor.device = NULL;
  config->descriptor.full_speed_config = usb_configuration_descriptor;
  config->descriptor.string = usb_string_descriptors;
  config->descriptor.string_count =
      sizeof(usb_string_descriptors) / sizeof(usb_string_descriptors[0]);

  return ESP_OK;
}

//todo: aprender como aplicar una task correctamente
esp_err_t usb_core_apply_task_config(tinyusb_config_t *config) {
  if (config == NULL) {
    return ESP_ERR_INVALID_ARG;
  }

  printf("portNUM_PROCESSORS=%d\n", portNUM_PROCESSORS);
  config->task.size = 4096;
  config->task.priority = 5;
  config->task.xCoreID = 1;
  return ESP_OK;
}
