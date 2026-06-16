idf_component_register(
    SRCS "lectura-sensor.c"
    INCLUDE_DIRS "."
    REQUIRES input_devices usb_device
)
