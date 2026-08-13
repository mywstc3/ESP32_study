idf_component_register(
    SRCS "tcp_server.c" "http_cfg.c"
    INCLUDE_DIRS "."
    REQUIRES lwip bsp esp_http_server
)
