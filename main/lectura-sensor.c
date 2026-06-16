#include "class/hid/hid.h"
#include "esp_err.h"
#include "freertos/idf_additions.h"
#include "portmacro.h"
#include "usb_core.h"
#include "usb_hid.h"
#include "sensores.h"

void app_main(void) {
  ESP_ERROR_CHECK(init_sensor());

  ESP_ERROR_CHECK(usb_core_init()); //* Abortara error si hay problemas al
                                    //* iniciar el stack del usb
  while (1) {
    if (get_data(2)) {
      usb_hid_keyboard_send_key(HID_KEY_H);
      vTaskDelay(10 / portTICK_PERIOD_MS);
      usb_hid_keyboard_send_key(HID_KEY_O);
      vTaskDelay(10 / portTICK_PERIOD_MS);
      usb_hid_keyboard_send_key(HID_KEY_L);
      vTaskDelay(10 / portTICK_PERIOD_MS);
      usb_hid_keyboard_send_key(HID_KEY_A);
      vTaskDelay(10 / portTICK_PERIOD_MS);
      usb_hid_keyboard_send_key(HID_KEY_SPACE);
      vTaskDelay(10 / portTICK_PERIOD_MS);
      usb_hid_keyboard_release();
      vTaskDelay(100 / portTICK_PERIOD_MS); // Esperar 1 segundo 
    }
  }
}
