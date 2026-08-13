# 01 · GD32 / STM32 → ESP32-C5 认知对照

读完本篇，你应能：**换关键词去搜文档**，而不是用 Keil 思路硬套。

---

## 1. 开发模型对照

| 维度 | GD32 / STM32 典型习惯 | ESP-IDF |
|------|----------------------|---------|
| IDE | Keil MDK、IAR、CubeIDE | VS Code / Cursor + **ESP-IDF 扩展**；或命令行 |
| 工程生成 | CubeMX / GD32 配置工具 | `idf.py create-project` / 扩展 New Project / 拷贝 example |
| 构建 | 工程文件 + 编译器插件 | **CMake + Ninja**，入口 `idf.py build` |
| 烧录 | J-Link / ST-Link / 串口 ISP | `idf.py flash`（USB-UART 或板载 USB） |
| 调试 | SWD 单步为主 | 日志为主 + 可选 OpenOCD/JTAG |
| 入口函数 | `main()` | **`app_main()`**（已在 IDF 启动后进入） |
| 操作系统 | 常裸机；或自带 FreeRTOS | **默认跑 FreeRTOS**，不要假设「只有 main 循环」 |
| 配置 | 头文件宏、Cube 勾选 | **`menuconfig` → `sdkconfig`** |

记忆口令：

> GD32 是「你掌控启动到死循环」；ESP 是「系统先起来，再把 `app_main` 交给你，外设用组件 API」。

---

## 2. 时钟 / 引脚 / 外设

| GD32 | ESP-IDF |
|------|---------|
| 开时钟：`rcu_periph_clock_enable` | 多数驱动 `xxx_driver_install` 时内部处理；你主要配 GPIO 号 |
| GPIO 复用 AF | `gpio_set_direction` / 外设 `*_config` 里填 `gpio_num` |
| 查数据手册复用表 | 查 **ESP32-C5 Datasheet + TRM**，以及板级原理图 |
| 中断优先级 NVIC | FreeRTOS 优先级 + `esp_intr_alloc`（多数场景用驱动回调即可） |

**VB02 硬件提醒（需求书）：**

- 调试：板上 **UART TX0 / GND**
- 传感器：**IIM42652**（SPI 或 I2C，以原理图为准；学习阶段先掌握 SPI 主机）
- USB：Type-C D+/D-（常用于供电 + USB-Serial/JTAG，视硬件设计）

---

## 3. 存储对照

| 用途 | GD32 常见做法 | ESP-IDF |
|------|---------------|---------|
| 用户参数 | Flash 自划扇区 / EEPROM 模拟 | **NVS**（推荐） |
| 大块资源（网页） | 外部 Flash / 内嵌数组 | **SPIFFS / LittleFS / embed** |
| 固件升级 | 自写 Bootloader IAP | **OTA**（`esp_https_ota` 等）+ 分区表 |
| 升级不擦连接配置 | 自己分区隔离 | NVS 单独 namespace；OTA 不格式化该分区 |

需求硬条件：「固件升级不擦除连接配置」→ 学习阶段就必须把 **IP/端口/网关** 放进 NVS，而不是写死在代码里。

---

## 4. 网络协议栈对照

| GD32 + 外置 WiFi/以太网 | ESP32-C5 |
|-------------------------|----------|
| AT 模组 / SPI 网卡驱动 | `esp_wifi` + `esp_netif` |
| 自己 init lwIP | IDF 已集成，事件驱动拿 IP |
| socket API | **BSD socket**（`lwip/sockets.h`）几乎同款 |
| 双网卡逻辑自己拼 | SoftAP + STA **并存**，注意 netif 与路由 |

需求：

- AP：两个 socket —— **80 = HTTP 服务**；**自定义端口 = TCP（给客户）**
- STA：DHCP 默认；支持静态 IP（掩码、网关）；一个 TCP **客户端**

---

## 5. 任务与「线程」用词

需求写「2 个不同线程」→ 在 IDF 里就是 **两个 FreeRTOS Task**。

| 裸机 GD32 | ESP-IDF |
|-----------|---------|
| `while(1)` + 标志位 | `xTaskCreate` + `EventGroup` / `Queue` |
| 关中断保护临界区 | `portENTER_CRITICAL` / 互斥量 |
| 延时 `delay_ms` | `vTaskDelay(pdMS_TO_TICKS(ms))` |

---

## 6. 日志与断言

| GD32 | ESP-IDF |
|------|---------|
| `printf` / 自研 log | `ESP_LOGI/W/E(TAG, "fmt", ...)` |
| `assert` | `ESP_ERROR_CHECK(esp_err_t)`（开发期直接重启暴露问题） |

养成习惯：每个模块一个 `static const char *TAG = "wifi_ap";`

---

## 7. 搜索关键词速查（卡壳时用）

| 你想做的事 | 搜这些 |
|------------|--------|
| 换芯片目标 | `idf.py set-target esp32c5` |
| 配 WiFi | `esp_wifi_set_mode` `WIFI_MODE_APSTA` |
| 等拿到 IP | `IP_EVENT_STA_GOT_IP` |
| 静态 IP | `esp_netif_dhcpc_stop` `esp_netif_set_ip_info` |
| TCP | `socket` `bind` `listen` `accept` / `connect` |
| HTTP 服务 | `esp_http_server` |
| 存配置 | `nvs_open` `nvs_set_str` `nvs_commit` |
| SPI | `spi_bus_initialize` `spi_device_transmit` |
| 分区 / OTA | `partitions.csv` `esp_ota` |

---

## 出门检查

- [ ] 能说出 `app_main` 与 `main` 的差别
- [ ] 知道参数该进 NVS，而不是全局写死
- [ ] 知道 AP+STA、80 端口、自定义 TCP、STA TCP 客户端分别对应哪类 API
- [ ] 愿意用 `ESP_LOGx` 而不是满屏 `printf`

下一步 → [02-环境搭建/README.md](../02-环境搭建/README.md)
