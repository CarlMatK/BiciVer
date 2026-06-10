idf_component_register(
    SRCS "usb_device.c"
    INCLUDE_DIRS "."
    REQUIRES espressif__esp_tinyusb esp_driver_gpio
)
