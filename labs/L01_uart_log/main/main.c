#include "esp_log.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "../components/bsp/init.h"
static const char *TAG = "L01";

void app_main(void)
{
    ESP_LOGI(TAG, "info level");
    ESP_LOGW(TAG, "warn level");
    ESP_LOGE(TAG, "error level");
    for (int i = 0; i < 5; ++i) {
        ESP_LOGI(TAG, "tick %d", i);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    bsp_init();
}
