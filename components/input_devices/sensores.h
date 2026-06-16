#pragma once
#include "maniubro.h"
#include "pedales.h"
#include <stdint.h>


// [0,1] 0: locked , 1: read_data_function
static bool _sensor1;
static bool _sensor2;

void toggle_state(uint8_t, bool);

uint8_t get_data(uint8_t);