#pragma once

#include "esp_err.h"
#include "tinyusb.h"

esp_err_t usb_core_init(void);
esp_err_t usb_core_apply_descriptor_config(tinyusb_config_t *config);
esp_err_t usb_core_apply_task_config(tinyusb_config_t *config);
