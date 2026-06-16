#include "sensores.h"

static bool _sensor1 = false;
static bool _sensor2 = false;

// sensor 1 = maniubro sensor 2 = pedal
void toggle_state(uint8_t sensor, bool val) {
  if (sensor == 1) {
    _sensor1 = val;
  }
  if (sensor == 2) {
    _sensor2 = val;
  }
}

uint8_t get_data(uint8_t sensor) {
  if (sensor == 1 && !_sensor1) {
  }
  if (sensor == 2 && !_sensor2) {
    return (uint8_t)read_sensor_2();
  }
  return 0;
}