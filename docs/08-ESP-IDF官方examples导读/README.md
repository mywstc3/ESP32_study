# 08 · ESP-IDF 官方 examples 导读

> 对应本机路径：`D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\examples`  
> IDF 版本：v5.5.5（以你本机安装为准）  
> 用途：对照阅读 / 抄 API 用法；**不是**本学习仓的 `labs/` 作业目录。

## 怎么用这份导读

1. 先看下面「与本学习路线的对应」，按 L01～L08 去翻对应示例。  
2. 左侧工作区里的 `idf-examples（只读参考）` 可直接打开源码对照；红线诊断已按路径屏蔽。  
3. 想**编译跑通**某个官方示例：`F1` → `ESP-IDF: Show Examples Projects`，或把**单个**示例目录加进工作区后 Pick 再 Build。不要在整棵 `examples` 根上点 Build。  
4. Target 一律 `esp32c5`；个别示例若不支持 C5，README 里会写 Supported Targets，那时再换芯片或跳过。

---

## 与本学习路线的对应（优先看这些）

| 你的 Lab / 目标 | 优先对照的官方示例 |
|-----------------|-------------------|
| A3 能烧录 | `get-started/hello_world` |
| L01 日志 / UART | `peripherals/uart/uart_echo`、`uart_events`；系统日志本身看 L01 讲义即可 |
| L02 GPIO | `peripherals/gpio/generic_gpio`；PWM 灯可看 `ledc/ledc_basic` |
| L03 SPI 传感器 | `peripherals/spi_master/hd_eeprom`、`spi_master/lcd`；I2C 传感器看 `i2c/i2c_basic` |
| L04 NVS | `storage/nvs/nvs_rw_value`、`nvs_rw_blob` |
| L05 SoftAP | `wifi/getting_started/softAP`；AP+STA 看 `wifi/softap_sta` |
| L06 Station | `wifi/getting_started/station`；扫描看 `wifi/scan` |
| L07 TCP | `protocols/sockets/tcp_server`、`tcp_client` |
| L08 HTTP 雏形 | `protocols/http_server/simple`；客户端看 `esp_http_client` / `http_request` |
| 配网（后续） | `provisioning/wifi_prov_mgr`、`wifi/smart_config`、`bluetooth/blufi` |
| OTA（后续） | `system/ota/simple_ota_example` |
| ESP-NOW 设备间 | `wifi/espnow`（你已打开过） |

---

## 顶层目录一览（每个分类干什么）

| 目录 | 作用（一句话） | 现阶段优先级 |
|------|----------------|--------------|
| `get-started/` | 入门：Hello World、闪灯 | ★★★ 必做 |
| `wifi/` | Wi-Fi STA/AP/扫描/省电/漫游/企业认证/ESP-NOW 等 | ★★★ 核心 |
| `protocols/` | TCP/UDP、HTTP(S)、MQTT、SNTP、Modbus 等应用层 | ★★★ 核心 |
| `storage/` | NVS、SPIFFS、FatFS、LittleFS、分区、SD 卡 | ★★★（先 NVS） |
| `peripherals/` | GPIO/UART/SPI/I2C/ADC/定时器/USB/LCD… 外设驱动 | ★★★ 按实验取 |
| `system/` | FreeRTOS、事件、定时器、休眠、OTA、Console、ULP… | ★★ 中后期 |
| `network/` | 网桥、嗅探、Wi-Fi↔有线转发等偏组网 | ★ 按需 |
| `ethernet/` | 有线以太网 | ★ 板子有网口再看 |
| `provisioning/` | 手机/蓝牙配网进 Wi-Fi | ★★ 产品向 |
| `security/` | Flash 加密、NVS 加密、TEE 等 | ★ 量产前 |
| `build_system/` | CMake、组件管理、第三方库接入 | ★★ 工程变复杂时 |
| `custom_bootloader/` | 自定义/挂钩二级 bootloader | ★ 高级 |
| `cxx/` | C++ 异常 / RTTI / pthread 包装是否可用 | ★ 写 C++ 时 |
| `bluetooth/` | BLE（Bluedroid/NimBLE）、经典蓝牙、Mesh、HID… | ★★ 若产品要 BLE |
| `phy/` | 天线切换、认证测试 | ★ 射频/认证 |
| `lowpower/` | 电源管理锁、VBAT | ★★ 要省电时 |
| `mesh/` | ESP-WIFI-MESH 自组网 | ★ 多设备组网 |
| `openthread/` / `ieee802154/` / `zigbee/` | Thread / 802.15.4 / Zigbee | ☆ 本路线默认跳过 |
| `common_components/` | 多个示例共用的组件，不是独立工程 | 只读引用 |

---

## 1. `get-started/` — 入门

| 路径 | 作用 |
|------|------|
| `hello_world` | 最小任务打印 Hello；验证工具链 / 烧录 / 监视 |
| `blink` | GPIO 或灯带闪烁；验证 GPIO/LED 通路 |

---

## 2. `wifi/` — Wi-Fi

| 路径 | 作用 |
|------|------|
| `getting_started/station` | 作为 STA 连路由器（L06 首选对照） |
| `getting_started/softAP` | 开 SoftAP 当热点（L05 首选对照） |
| `softap_sta` | 同时 AP + STA |
| `scan` | 扫描周围 AP 列表 |
| `fast_scan` | 快速扫描并连接 |
| `espnow` | ESP-NOW：设备间无路由器短包通信 |
| `iperf` | Wi-Fi 吞吐测试（兼容 iperf 2.x） |
| `power_save` | Wi-Fi 省电模式 |
| `itwt` | iTWT（目标唤醒时间，省电相关） |
| `ftm` | FTM / RTT 测距相关 |
| `roaming/roaming_11kvr` | 802.11k/v/r 漫游 |
| `roaming/roaming_app` | Roaming App 方式漫游 |
| `smart_config` | SmartConfig / ESPTOUCH 配网 |
| `wifi_easy_connect/dpp-enrollee` | Wi-Fi Easy Connect（DPP）Enrollee |
| `wifi_enterprise` | WPA2/WPA3 Enterprise 企业认证 |
| `wifi_eap_fast` | EAP-FAST 企业认证 |
| `wifi_nvs_config` | Wi-Fi 配置落 NVS（若目录存在） |
| `wps` | WPS Enrollee 简易入网 |
| `wps_softap_registrar` | SoftAP 作 WPS Registrar |
| `wifi_aware/nan_*` | NAN（邻居感知网络）发布/订阅/控制台 |

---

## 3. `protocols/` — 网络协议与应用

### Socket / 基础网络

| 路径 | 作用 |
|------|------|
| `sockets/tcp_server` | TCP 服务端（L07） |
| `sockets/tcp_client` | TCP 客户端 |
| `sockets/tcp_transport_client` | 用 `tcp_transport` 组件连 TCP |
| `sockets/tcp_client_multi_net` | 多网卡（如 Wi-Fi + Ethernet）客户端 |
| `sockets/udp_server` / `udp_client` | UDP 收发 |
| `sockets/udp_multicast` | UDP 组播 |
| `sockets/non_blocking` | 非阻塞 TCP |
| `sockets/icmpv6_ping` | IPv6 ping |
| `icmp_echo` | ICMP ping |
| `static_ip` | 静态 IP |
| `l2tap` | L2 TAP：用户态碰以太网帧 |
| `dns_over_https` | DoH 安全解析域名 |
| `sntp` | 网络对时 |
| `smtp_client` | 发邮件（演示） |

### HTTP / HTTPS

| 路径 | 作用 |
|------|------|
| `http_request` | 最简 POSIX socket HTTP 请求 |
| `https_request` | HTTPS（esp-tls） |
| `https_mbedtls` | 直接用 mbedTLS 做 HTTPS |
| `https_x509_bundle` | 证书包校验 |
| `esp_http_client` | 官方 HTTP 客户端组件（推荐日常用） |
| `http_server/simple` | 简易 HTTP 服务（L08） |
| `http_server/restful_server` | REST API + 前端页 |
| `http_server/file_serving` | 文件上传下载 |
| `http_server/ws_echo_server` | WebSocket echo |
| `http_server/captive_portal` | 强制门户（配网常见） |
| `http_server/async_handlers` 等 | 长请求 / 持久连接 / 高级测试 |
| `https_server/simple` | HTTPS 服务 |
| `https_server/wss_server` | 安全 WebSocket |
| `esp_local_ctrl` | 局域网安全控制服务 |

### MQTT / 其它工业协议

| 路径 | 作用 |
|------|------|
| `mqtt/tcp` | MQTT over TCP |
| `mqtt/ssl` / `ssl_mutual_auth` / `ssl_psk` / `ssl_ds` | 各种 TLS 鉴权 |
| `mqtt/ws` / `wss` | MQTT over WebSocket |
| `mqtt/custom_outbox` | 自定义 outbox |
| `mqtt5` | MQTT 5 |
| `modbus/serial/*` | 串口 Modbus 主从 |
| `modbus/tcp/*` | TCP Modbus 主从 |

---

## 4. `storage/` — 存储

| 路径 | 作用 |
|------|------|
| `nvs/nvs_rw_value` | NVS 读写整型（L04 首选） |
| `nvs/nvs_rw_blob` | NVS 读写二进制块 |
| `nvs/nvs_rw_value_cxx` | C++ 版 NVS |
| `nvs/nvs_iteration` | 遍历 NVS 项 |
| `nvs/nvs_statistics` | NVS 分区统计 |
| `nvs/nvs_console` | 控制台操作 NVS |
| `nvs/nvsgen` | 构建时生成 NVS 镜像 |
| `nvs/nvs_bootloader` | Bootloader 里只读 NVS |
| `spiffs` / `spiffsgen` | SPIFFS 文件系统 / 镜像生成 |
| `littlefs` | LittleFS |
| `fatfs/getting_started` | Flash 上 FatFS 最小例 |
| `fatfs/fs_operations` | FatFS POSIX 操作 |
| `fatfs/fatfsgen` / `ext_flash` | 镜像生成 / 外挂 Flash |
| `wear_levelling` | 磨损均衡 + FatFS |
| `sd_card/sdmmc` / `sdspi` | SD 卡（SDMMC / SPI） |
| `emmc` | eMMC |
| `partition_api/*` | 查分区、mmap、读写擦 |
| `parttool` | `parttool.py` 分区工具演示 |
| `perf_benchmark` | 存储性能基准（会格式化！） |
| `custom_flash_driver` | 覆盖默认 Flash 芯片驱动 |
| `semihost_vfs` | 主机半主机 VFS（调试用） |

---

## 5. `peripherals/` — 外设（按子目录）

> 很多子示例依赖特定芯片外设；以该示例 README 的 Supported Targets 为准。C5 常用：GPIO / UART / SPI / I2C / ADC / LEDC / GPTimer / RMT / TWAI / USB-Serial-JTAG 等。

| 子目录 | 典型作用 |
|--------|----------|
| `gpio/` | GPIO 中断；矩阵键盘 |
| `uart/` | echo、事件、异步双任务、RS485、NMEA、select、REPL、UART OTA |
| `spi_master/` / `spi_slave*` | SPI 主机（LCD/EEPROM）与从机模式 |
| `i2c/` | 主机读传感器、EEPROM、从机“网络传感器”、i2c_tools |
| `adc/` | 单次 / DMA 连续采样 |
| `ledc/` | PWM、渐变、伽马校正调光 |
| `timer_group/` | GPTimer 周期报警、捕获测距、Wiegand |
| `rmt/` | 灯带、红外 NEC、蜂鸣器、舵机步进、1-Wire、DShot |
| `mcpwm/` | 有刷/无刷电机、舵机、超声波捕获、FOC 开环 |
| `pcnt/` | 旋转编码器计数 |
| `i2s/` | 标准/PDM/TDM、编解码器、录音、USB 音响 |
| `temperature_sensor/` | 片上温度传感器 |
| `twai/` | CAN（TWAI）收发 / Bus-Off 恢复 |
| `dac/` / `sigma_delta/` / `analog_comparator/` | 模拟输出与比较（看芯片是否支持） |
| `lcd/` / `camera/` / `jpeg/` / `isp/` / `ppa/` | 显示、摄像头、图像通路（偏 S3/P4 等） |
| `touch_sensor/` | 电容触摸按键/滑条/休眠唤醒 |
| `usb/` | USB Device/Host（CDC、HID、MSC、UVC…） |
| `usb_serial_jtag/` | USB-Serial-JTAG echo（C5 板载调试口相关） |
| `sdio/` | SDIO host/slave |
| `parlio/` / `bitscrambler/` / `dedicated_gpio/` | 并行 IO、位搅碎、软模拟总线 |

UART 细目（L01 相关多翻这里）：

| 路径 | 作用 |
|------|------|
| `uart/uart_echo` | 收到什么回什么 |
| `uart/uart_events` | UART 事件队列 + 读数据 |
| `uart/uart_async_rxtxtasks` | 收发分属两个任务 |
| `uart/uart_echo_rs485` | RS485 回显 |
| `uart/uart_select` | `select()` 多路复用 |
| `uart/uart_repl` | 非默认 UART 上开 REPL |
| `uart/nmea0183_parser` | GPS NMEA 解析 |
| `uart/uart_dma_ota` | 经 UART 做 OTA |

---

## 6. `system/` — 系统与运行时

| 子类 | 路径要点 | 作用 |
|------|----------|------|
| 事件 | `esp_event/default_event_loop`、`user_event_loops` | 默认/自定义事件循环（Wi-Fi 事件模型基础） |
| 定时 | `esp_timer` | 高分辨率软件定时器 |
| 任务 | `freertos/basic_freertos_smp_usage`、`real_time_stats` | FreeRTOS API / CPU 占用统计 |
| 休眠 | `light_sleep`、`deep_sleep`、`deep_sleep_wake_stub` | 浅睡 / 深睡 / wake stub |
| OTA | `ota/simple_ota_example`、`native_ota_example`、`advanced_https_ota`、`partitions_ota`、`otatool` | 各种 OTA 升级路径 |
| 控制台 | `console/basic`、`advanced` | REPL 命令行 |
| 调试 | `gdbstub`、`app_trace_*`、`sysview_tracing*`、`gcov`、`perfmon` | 调试与性能分析 |
| 内存 | `heap_task_tracking/*`、`himem` | 堆追踪 / 高位内存 |
| 看门狗 | `task_watchdog` | 任务看门狗 |
| 其它 | `base_mac_address`、`efuse`、`pthread`、`unit_test`、`startup_time`、`flash_suspend`、`xip_from_psram` | MAC、eFuse、POSIX、单测、启动耗时等 |
| ULP | `ulp/lp_core/*`、`ulp_riscv/*`、`ulp_fsm/*` | 低功耗协处理器（芯片支持时） |

---

## 7. `network/` / `ethernet/` / `provisioning/` / `phy/` / `lowpower/`

| 路径 | 作用 |
|------|------|
| `network/bridge` | LwIP 网桥，两网段看起来像一个 |
| `network/eth2ap` | 以太网 ↔ SoftAP 转发 |
| `network/sta2eth` | STA ↔ 有线口 L2 转发 |
| `network/simple_sniffer` | 抓包存 pcap |
| `network/vlan_support` | VLAN |
| `ethernet/basic` | 以太网 + esp_netif 基础 |
| `ethernet/iperf` | 以太网吞吐 |
| `ethernet/ptp` | PTP 精确对时 |
| `provisioning/wifi_prov_mgr` | Wi-Fi Provisioning Manager（产品配网常用） |
| `phy/antenna` | 多天线软件切换 |
| `phy/cert_test` | 认证测试 API |
| `lowpower/power_management` | PM lock 示例 |
| `lowpower/vbat` | 备用电池 / 主电关断场景 |

---

## 8. `security/` / `build_system/` / `custom_bootloader/` / `cxx/`

| 路径 | 作用 |
|------|------|
| `security/flash_encryption` | Flash 加密场景下的 FatFS/NVS |
| `security/nvs_encryption_hmac` | HMAC 方案 NVS 加密 |
| `security/hmac_soft_jtag` | 用 HMAC 软恢复 JTAG |
| `security/security_features_app` | 一次打开多项安全特性 |
| `security/tee/*` | TEE 安全世界（支持的芯片） |
| `build_system/cmake/component_manager` | 组件管理器拉依赖 |
| `build_system/cmake/import_lib` | 引入第三方 CMake 库 |
| `build_system/cmake/import_prebuilt` | 引入预编译静态库 |
| `build_system/cmake/idf_as_lib` | 把 IDF 当库嵌进自定义 CMake |
| `build_system/cmake/multi_config` | 多配置构建 |
| `build_system/cmake/plugins` | 链接期插件注册 |
| `build_system/wrappers` | linker wrap 重定义 IDF 函数 |
| `custom_bootloader/bootloader_hooks` | bootloader 钩子 |
| `custom_bootloader/bootloader_override` / `multiboot` | 覆盖 / 多启动 bootloader |
| `custom_bootloader/bootloader_extra_dir` | 额外 bootloader 组件目录 |
| `cxx/exceptions` / `rtti` / `pthread` | C++ 特性是否可用 |

---

## 9. `bluetooth/` — 蓝牙（量大，按组理解）

ESP32-C5 侧重 **BLE**；经典蓝牙（A2DP/HFP/SPP BR/EDR）多在经典 ESP32 上，以各示例 Supported Targets 为准。

| 分组 | 作用 |
|------|------|
| `ble_get_started/bluedroid/*` | Bluedroid 入门：Beacon → 连接 → GATT Server |
| `ble_get_started/nimble/*` | NimBLE 入门：Beacon → 连接 → GATT → Security |
| `ble_uart_service` | BLE 串口透传（NimBLE/Bluedroid） |
| `bluedroid/ble/gatt_*` | GATT 客户端/服务端、安全、多连接、吞吐、HID、iBeacon、Eddystone、SPP-over-GATT 等 |
| `bluedroid/ble_50/*` | BLE 5.0：周期广播、CTE 测向、功率控制、PAwR、Subrating… |
| `bluedroid/classic_bt/*` | 经典蓝牙：发现、SPP、A2DP、AVRCP、HFP、HID… |
| `bluedroid/coex/*` | 经典音频 / GATT 共存 |
| `nimble/*` | NimBLE 侧对应能力（外设/中心、Mesh、吞吐、省电、各类 Profile） |
| `esp_ble_mesh/*` | BLE Mesh 配网、开关、传感器、厂家模型、与 Wi-Fi 共存 |
| `esp_hid_device` / `esp_hid_host` | HID 设备 / 主机 |
| `blufi` | 用 BLE 给设备配 Wi-Fi |
| `hci/*` | 控制器 HCI / VHCI 底层实验 |

入门建议：先 `ble_get_started` 一条线走完，再按产品需求钻 GATT 或 Blufi。

---

## 10. `mesh/` / `openthread/` / `ieee802154/` / `zigbee/`

| 目录 | 作用 | 本路线 |
|------|------|--------|
| `mesh/*` | ESP-WIFI-MESH 自组网与内部通信 | 多节点 Wi-Fi 网再看 |
| `openthread/*` | Thread 边界路由 / CLI / RCP / Sleepy | 默认跳过 |
| `ieee802154/ieee802154_cli` | 802.15.4 命令行 | 默认跳过 |
| `zigbee/*` | Zigbee 灯/开关/网关 | 默认跳过 |

---

## 阅读与拷贝代码时的注意

1. **示例默认 SSID/密码、引脚、Target** 都要改成你的板子；对照原理图，不要照抄 GPIO 号。  
2. 示例常写在 `app_main` 里「一条龙」；正式工程应拆成组件（见 `03`、`06`）。  
3. 从示例抄到 `labs/` 时：只抄需要的 API 调用与错误处理，不要整目录复制后改名糊弄。  
4. `common_components/` 里是共享代码，打开某个示例若 `#include` 到那里，属于正常依赖。  
5. 官方总说明：各分类下的 `README.md`，以及  
   [ESP-IDF Examples](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32c5/api-guides/index.html)（选你的芯片与版本）。

---

## 建议的翻阅顺序（结合 VB02 / C5）

```text
get-started/hello_world
  → peripherals/gpio + uart
  → wifi/getting_started/{softAP,station} + scan
  → storage/nvs/nvs_rw_value
  → peripherals/spi_master 或 i2c（按传感器接口）
  → protocols/sockets/tcp_*
  → protocols/http_server/simple + esp_http_client
  → provisioning/wifi_prov_mgr 或 wifi/espnow（按产品形态）
  → system/ota/simple_ota_example
  → system/esp_event + freertos（回头补扎实）
```

文档维护：IDF 大版本升级后，用「Show Examples」核对是否增删目录；本页按 **v5.5.5** 树整理，蓝牙等子项做了归类，未逐文件罗列全部 BLE5 变体。
