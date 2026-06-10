
#include <usb_device.h>


const char *hid_string_descriptor[5] = {
    // array of pointer to string descriptors
    (char[]){0x09, 0x04},    // 0: is supported language is English (0x0409)
    "TinyUSB",               // 1: Manufacturer
    "TinyUSB Device",        // 2: Product
    "123456",                // 3: Serials, should use chip ID
    "Example HID interface", // 4: HID
};
const uint8_t tusb_report_descriptor[] = {
    TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(1))};
const uint8_t tusb_configuration_descriptor[] = {
    // Configuration number, interface count, string index, total length,
    // attribute, power in mA
    TUD_CONFIG_DESCRIPTOR(1, 1, 0, TUSB_DESC_TOTAL_LEN,
                          TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 100),
    // Interface number, string index, boot protocol, report descriptor len, EP
    // In address, size & polling interval
    TUD_HID_DESCRIPTOR(0, 4, false, sizeof(tusb_report_descriptor), 0x81, 16,
                       10),
};


//* configuraciones tinyusb
void init_tiny_usbdriver() {

  //* uso de configuraciones default para no andarnos quemando la cabeza con
  //todos los parametros del tinyusb config, solo se modifican 2

  tinyusb_config_t config = TINYUSB_DEFAULT_CONFIG();
  set_new_tiny_desc_config(&config);
  //set_new_tiny_task_config(&config);

  ESP_ERROR_CHECK(tinyusb_driver_install(&config));
  ESP_LOGI(TAG, "USB CARGADO CORRECTAMENTE");
}

esp_err_t set_new_tiny_desc_config(tinyusb_config_t *config) {

  if (config == NULL) {
    return ESP_ERR_INVALID_ARG;
  }

  //* Nueva configuracion de descriptores USB
  config->descriptor.device =
      NULL; // Usar descriptor de dispositivo predeterminado
  config->descriptor.full_speed_config = tusb_configuration_descriptor;
  config->descriptor.string = hid_string_descriptor;
  config->descriptor.string_count =
      sizeof(hid_string_descriptor) / sizeof(hid_string_descriptor[0]);
#if (TUD_OPT_HIGH_SPEED)
  config->descriptor.high_speed_config = tusb_configuration_descriptor;
#endif

  return ESP_OK;
}

esp_err_t set_new_tiny_task_config(tinyusb_config_t *config) {
  if (config == NULL) {
    return ESP_ERR_INVALID_ARG;
  }
  printf("portNUM_PROCESSORS=%d\n", portNUM_PROCESSORS);
  // Todo: checar porque del esto y si es suficiente con los valores generados
  config->task.size = 4096;  // Tamaño de pila recomendado para TinyUSB
  config->task.priority = 5; // Prioridad recomendada para tareas USB
  config->task.xCoreID = 1; 
  return ESP_OK;
}

//* funciones que responden a callbacks 
//todo: entender mas a profundidad, a que responden, etc
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance) {
  return tusb_report_descriptor;
}

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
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
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize){}

//* funciones que reciben y activan movimientos