#include <stdint.h>
#include <stdio.h>
#include "class/hid/hid.h"
#include "freertos/idf_additions.h"
#include "pedales.h"
#include "portmacro.h"
#include "usb_device.h"
#include "class/hid/hid_device.h"

void app_main(void)
{
    // init_usbdriver(&config);
    init_sensor(); // Inicializar el sensor
    printf("Arranque OK\n");
    init_tiny_usbdriver();
    printf("TinyUSB instalado\n");
    while(1){
        if(read_sensor()){
            uint8_t keycode1[6] = {HID_KEY_H};
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode1);
            vTaskDelay(10 / portTICK_PERIOD_MS);
            uint8_t keycode2[6] = {HID_KEY_O};
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode2);
            vTaskDelay(10 / portTICK_PERIOD_MS);
            uint8_t keycode3[6] = {HID_KEY_L};
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode3);
            vTaskDelay(10 / portTICK_PERIOD_MS);
            uint8_t keycode4[6] = {HID_KEY_A};
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode4);
            vTaskDelay(10 / portTICK_PERIOD_MS);
            uint8_t keycode[6] = {HID_KEY_ENTER};
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode);
            vTaskDelay(10 / portTICK_PERIOD_MS);
            tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, NULL);
        }; // Leer el sensor continuamente
        vTaskDelay(100 / portTICK_PERIOD_MS); // Esperar 1 segundo antes de la siguiente lectura
    }
}