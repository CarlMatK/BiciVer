idf_component_register(
    SRCS "usb_core.c" "usb_hid.c"
    INCLUDE_DIRS "."
    REQUIRES espressif__esp_tinyusb espressif__tinyusb esp_driver_gpio input_devices
)
