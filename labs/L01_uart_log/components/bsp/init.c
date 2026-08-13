#include "WIFI.h"
#include "cfg.h"
#include "http_cfg.h"
#include "tcp_server.h"
#include "uart.h"

#include <string.h>

#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "nvs_flash.h"

static const char *TAG = "init";
static conn_cfg_t s_cfg;

void app_task(void)
{
    tcp_server_start((uint16_t)s_cfg.tcp_port);
    ESP_ERROR_CHECK(http_cfg_start());
}

void bsp_init(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(cfg_load(&s_cfg));

    if (CONFIG_LOG_MAXIMUM_LEVEL > CONFIG_LOG_DEFAULT_LEVEL) {
        /* If you only want to open more logs in the wifi module, you need to make the max level greater than the default level,
         * and call esp_log_level_set() before esp_wifi_init() to improve the log level of the wifi module. */
        esp_log_level_set("wifi", CONFIG_LOG_MAXIMUM_LEVEL);
    }

    ESP_LOGI(TAG, "net cfg: sta=%s ap=%s ap_ip=%s tcp=%d",
             s_cfg.sta_ssid, s_cfg.ap_ssid, s_cfg.ap_ip, s_cfg.tcp_port);

    /* Rings + UART tasks must exist before TCP may write them. */
    bsp_uart_start();
    wifi_AP_STA_init(&s_cfg);
    app_task();
}
