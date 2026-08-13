# L01 · UART 日志（调试口）

## 目标

掌握 IDF 默认控制台日志；理解需求书「TX0/GND 打印调试」在软件侧意味着什么。

## GD32 对照

| GD32 | ESP-IDF |
|------|---------|
| 初始化 USART + `printf` 重定向 | 启动时已挂好 console；直接 `ESP_LOGI` |
| 自己设波特率 | `menuconfig` → Component config → ESP System Settings → Channel for console |

## 步骤

1. 复制 `L00_skeleton` → `labs/L01_uart_log`  
2. 在 `app_main` 中：

```c
#include "esp_log.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep（须在 task.h 前；clangd 否则报 unused-includes）
#include "freertos/task.h"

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
}
```

3. `idf.py -p COMx flash monitor`  
4. 菜单里找到日志等级，试着把默认 level 改为 Warn，确认 Info 消失  

## 验收标准

- [ ] Monitor 能按 TAG 过滤看到输出  
- [ ] 知道波特率默认 115200  
- [ ] 笔记中写下：本板调试口实际丝印 / 原理图网络名  

## 故障排查

- 无输出：COM 口错、线序 TX/RX 反、未共地  
- 只有复位无 log：Target 错、程序没跑到 `app_main`
