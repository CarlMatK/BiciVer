#pragma once
#include <stdio.h>
#include "driver/gpio.h"

static const gpio_num_t sensor_pin = 7;
esp_err_t init_sensor(void);
bool read_sensor_2(void);