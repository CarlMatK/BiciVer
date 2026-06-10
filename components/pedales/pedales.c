#include "pedales.h"

esp_err_t init_sensor(void) {
    gpio_reset_pin(sensor_pin); // Reiniciar el pin para asegurarse de que esté en un estado conocido
    gpio_set_direction(sensor_pin, GPIO_MODE_INPUT); // Configurar el pin como entrada
    return ESP_OK; // Configurar el pin y retornar el resultado
}

bool read_sensor(void) {
    int sensor_value = gpio_get_level(sensor_pin);
    printf("Valor del sensor: %d\n", sensor_value); 
    return sensor_value; // Retornar 1 si escondido 0 si visible
}