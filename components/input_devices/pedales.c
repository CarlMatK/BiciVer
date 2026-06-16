#include "pedales.h"
#include "esp_err.h"

esp_err_t init_sensor(void) {
  gpio_reset_pin(sensor_pin);
  gpio_set_direction(sensor_pin, GPIO_MODE_INPUT);
  return ESP_OK;
}

bool read_sensor_2(void) {
  int sensor_value = gpio_get_level(sensor_pin);
  printf("Valor del sensor: %d\n", sensor_value);
  return sensor_value; // Retornar 1 si escondido 0 si visible
}

