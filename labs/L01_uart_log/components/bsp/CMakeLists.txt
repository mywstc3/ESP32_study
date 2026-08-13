idf_component_register(
    SRCS "cfg.c" "uart.c" "init.c" "WIFI.c"
    INCLUDE_DIRS "."
    REQUIRES esp_wifi esp_event nvs_flash esp_netif app esp_driver_uart esp_driver_gpio
    )
