idf_component_register(
    SRCS "sensores.c" "maniubro.c" "pedales.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio
)
