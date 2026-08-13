# L02 · GPIO

## 目标

会配置输入/输出；为后续「状态灯 / 按键」打底。  
可把 GPIO 放在 `components/bsp`（≈ 旧工程 BSP），`main` 只调用。

## 关键 API

- `driver/gpio.h`：`gpio_config` / `gpio_set_level` / `gpio_get_level`  
- 文档：[GPIO](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/peripherals/gpio.html)

---

## 配置流程（组件版，推荐）

以工程 `VB02-WIFI-5G/project/test` 为例。

### 1. 目录

```text
test/
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   └── main.c
└── components/
    └── bsp/
        ├── CMakeLists.txt      ← 必须有，否则不会编进工程
        ├── include/
        │   └── bsp_gpio.h
        └── bsp_gpio.c            ← 建议小写；若已有 GPIO.c 也可，但 CMake 里 SRCS 要写对文件名
```

### 2. `components/bsp/CMakeLists.txt`（自己新建）

```cmake
idf_component_register(
    SRCS "bsp_gpio.c"
    INCLUDE_DIRS "include"
    REQUIRES driver
)
```

若源文件叫 `GPIO.c`，则写成：`SRCS "GPIO.c"`。

### 3. `components/bsp/include/bsp_gpio.h`

```c
#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 初始化板载 LED 所用 GPIO 为推挽输出。led_gpio：原理图脚号 */
esp_err_t bsp_gpio_led_init(int led_gpio);

/** 设置 LED 电平：1=亮或高电平（视硬件），0=相反 */
void bsp_gpio_led_set(int led_gpio, int level);

#ifdef __cplusplus
}
#endif
```

### 4. `components/bsp/bsp_gpio.c`（示例实现）

```c
#include "bsp_gpio.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "bsp_gpio";

esp_err_t bsp_gpio_led_init(int led_gpio)
{
    if (led_gpio < 0) {
        return ESP_ERR_INVALID_ARG;
    }

    gpio_config_t io = {
        .pin_bit_mask = 1ULL << led_gpio,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&io);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "gpio_config failed: %s", esp_err_to_name(err));
        return err;
    }
    gpio_set_level(led_gpio, 0);
    return ESP_OK;
}

void bsp_gpio_led_set(int led_gpio, int level)
{
    gpio_set_level(led_gpio, level ? 1 : 0);
}
```

### 5. `main/CMakeLists.txt` 声明依赖

```cmake
idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES bsp
)
```

（用到 FreeRTOS API 时 IDF 一般会传递依赖；若报错再补 `REQUIRES bsp freertos`。）

### 6. `main/main.c` 调用示例

```c
#include "bsp_gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* TODO: 改成你板子原理图上的 LED 脚，禁止照抄 */
#define LED_GPIO 8

static const char *TAG = "app";

void app_main(void)
{
    ESP_ERROR_CHECK(bsp_gpio_led_init(LED_GPIO));

    while (1) {
        bsp_gpio_led_set(LED_GPIO, 1);
        ESP_LOGI(TAG, "LED on");
        vTaskDelay(pdMS_TO_TICKS(500));
        bsp_gpio_led_set(LED_GPIO, 0);
        ESP_LOGI(TAG, "LED off");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
```

### 7. 编译烧录

```powershell
. "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\export.ps1"
cd E:\wtzn\wt_project\VB02-WIFI-5G\project\test
idf.py build
idf.py -p COM29 flash monitor
```

---

## 若暂时全放在 main（最小练习）

见下方「示例骨架」；`main/CMakeLists.txt` 写：`REQUIRES driver`。

```c
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define LED_GPIO 8  /* TODO: 改成原理图真实脚 */

static const char *TAG = "L02";

void app_main(void)
{
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << LED_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io);

    while (1) {
        gpio_set_level(LED_GPIO, 1);
        ESP_LOGI(TAG, "LED on");
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(LED_GPIO, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
```

---

## 验收标准

- [ ] LED 按预期闪（或示波器看到脚电平）  
- [ ] `notes/` 记录：LED_GPIO = ?  
- [ ] 理解 `pin_bit_mask` 用 `1ULL << n`  
- [ ]（组件版）无 `CMakeLists.txt` 的 `components/bsp` **不会**被编进工程  

## 故障排查

- 能编译但灯不闪：脚号错、低电平点亮（试反转 0/1）、灯接的不是你操作的那颗 GPIO  
- 找不到 `bsp_gpio.h`：`INCLUDE_DIRS` 或 `main` 的 `REQUIRES bsp` 没写  
- 找不到 `gpio_config`：组件 `REQUIRES driver` 漏了  
