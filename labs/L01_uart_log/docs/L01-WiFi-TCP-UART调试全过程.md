# L01 · Wi‑Fi + TCP + UART 透传：完整调试过程

> 来源：本次学习会话实操记录（ESP32-C5 / ESP-IDF v5.5.5）  
> 工程：`ESP32_study/labs/L01_uart_log`  
> 日期：约 2026-08-11  
> 概念速查：[TCP-UART透传.md](./TCP-UART透传.md) · [WiFi-STA事件回调.md](./WiFi-STA事件回调.md) · [L01-NVS连接参数笔记.md](./L01-NVS连接参数笔记.md) · [L01-HTTP配网页与IP发现.md](./L01-HTTP配网页与IP发现.md) · [TCP与Socket基础.md](../../../主题/网络/TCP与Socket基础.md)

本文按**真实踩坑顺序**写：目标是什么 → 每一步怎么验 → 出了什么现象 → 怎么定位 → 怎么改。不是 API 说明书。

---

## 0. 目标定稿（先想清楚再写码）

### 业务目标

```text
电脑 / ROS  --Wi‑Fi TCP-->  ESP32  --UART-->  下位机
                 原样收                 原样发
```

| 角色 | 职责 |
|------|------|
| 电脑 / ROS | 唯一控制端；组帧、约 100 Hz 推送 |
| ESP32 | **透明网关**：TCP Server；字节不解析 |
| 下位机 | 看包头分流、舵机转发、腰/底盘解析 |

中间一度讨论过「ESP 看包头分两路 UART」，后改为：**分流全在下位机**；ESP 通常只要一路到下位机的业务 UART。

### 固件拆成五块（最终形态）

| 层 | 文件 | 职责 |
|----|------|------|
| 配置 | `bsp/cfg.c` | NVS `conn`：SSID/密码/AP IP/信道/TCP 端口 |
| Wi‑Fi | `bsp/WIFI.c` | APSTA；SoftAP 可用配置 IP |
| UART + 双环 | `bsp/uart.c` | UART1 @ 2M + `StreamBuffer` |
| TCP | `app/tcp_server.c` | 透传 listen（自定义端口） |
| HTTP | `app/http_cfg.c` | **:80 配网页**（与 TCP 分离） |

启动顺序（`bsp/init.c`）：

```text
nvs_flash_init → cfg_load → uart → wifi_AP_STA_init
  → tcp_server_start(port) → http_cfg_start()
```

环必须先于 TCP。配网/查 IP 见 [L01-HTTP配网页与IP发现.md](./L01-HTTP配网页与IP发现.md)。

---

## 1. 环境与 IDE（编译红线 ≠ 代码错）

### 现象

- 多根工作区：`ESP32_study` + `L01_uart_log` + 整棵官方 `examples`
- 插件 Build 报笼统错；clang 对 `examples`、`WIFI.c`、`init.c` 报 `file not found` / `fatal_too_many_errors`
- 终端已 `cd` 到 lab，插件仍可能认错工程根

### 结论

| 问题 | 处理 |
|------|------|
| 父目录无 IDF 工程 | `F1` → **ESP-IDF: Pick a Workspace Folder** → 选 **`L01_uart_log`** |
| 整棵 `examples` 不是一个工程 | 只读参考；不要在 examples 根上 Build |
| clang 红线、`idf.py build` 过 | 先信命令行；成功后再 `clangd: Restart`；看 `build/compile_commands.json` 是否含该 `.c` |
| IDF 版本 | 选本机 **v5.5.5**，勿误选旧 v5.4 |

命令行验收：

```powershell
. "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\export.ps1"
cd E:\wtzn\wt_project\ESP32_study\labs\L01_uart_log
idf.py build
```

**原则：clang 红线可参考；是否正确以 `idf.py build` / 烧录日志为准。**

---

## 2. 移植 Wi‑Fi STA（官方 station → `bsp/WIFI.c`）

### 做法

1. 从 `examples/wifi/getting_started/station` 抄 **事件回调 + `wifi_init_sta`**，不要整份 `app_main`。
2. `nvs_flash_init` 放在 `bsp_init`（NVS ≠ 中断向量表；Wi‑Fi 校准等要用）。
3. **去掉** `CONFIG_ESP_WIFI_SSID` 等 Kconfig 依赖，在 `WIFI.h` 写死 SSID/密码。
4. `bsp/CMakeLists.txt`：`REQUIRES esp_wifi esp_event nvs_flash esp_netif`。

### 验收标准

串口出现：

```text
got ip:x.x.x.x
connected to ap SSID:...
```

没有 → 仍在 `retry to connect to the AP` / `connect to the AP fail`。

---

## 3. STA 联调：连不上、日志刷屏、5G 不稳

### 3.1 模式认错

| 误解 | 实际 |
|------|------|
| 「现在是 AP，我连 ESP」 | 烧的是 **STA**：ESP 去连外面的 AP |
| 日志里的 `connect to the AP` | AP = 路由器/手机热点，不是「ESP 当热点」 |

要「手机搜 ESP 热点」→ SoftAP / 后来的 APSTA，不是改 STA 的 SSID 当客户端。

### 3.2 SSID/密码不一致

首次失败常见原因：宏里仍是示例名（如 `ESP32-test-wifi`），真实热点名不同。  
改 `WIFI.h` 后必须 **build + flash**，只改文件板子仍跑旧固件。

### 3.3 能关联却拿不到稳定 IP（家用 5G 路由）

现象（`WIT-RDK-5G`）：

- 日志有 `auth → assoc → run`，rssi 尚可  
- 约数秒后 `run → init`，反复重试  
- 驱动打出大量 `vht` / `he`、**BSS bandwidth:160MHz** 等  
- **没有**稳定的 `got ip`

定位：

- SSID/密码大体对（否则进不了 assoc）  
- 问题在 **5G / 宽信道 / 11ax 等与板子兼容**，不是「没抄官方」

处理顺序：

1. **优先改路由器**：5G 信道宽度 160 → 80 → 40/20；必要时关「仅 Wi‑Fi 6」  
2. 可选：ESP 侧 `esp_wifi_set_bandwidths` 设本机 20MHz（**不能**单靠它把 AP 的 160MHz BSS 改掉）  
3. 学习阶段：**换 2.4G 手机热点**最快验证

### 3.4 第一次真正成功

热点改为 **Xiaomi 15 · 2.4G**：

```text
connected with Xiaomi 15 ... channel 6, BW20 ... band:2G
got ip:10.212.6.66
```

电脑同连该热点后 `ping 10.212.6.66`：

- 丢包 0% → 链路通  
- 平均延迟约两百多 ms、抖动大 → **经手机热点常见**，学透传够用；100 Hz 控机应换同路由或 SoftAP 直连再测

### 3.5 热点改成 5G 又挂

`Destination host unreachable`、偶发超高延迟：与 5G 路由同类。  
**学习阶段固定 2.4G**；IP 每次 DHCP 可能变，勿死 ping 旧地址。

---

## 4. APSTA：有路由走 STA IP，没路由走 SoftAP

### 需求

- 有网：PC → STA 的 DHCP IP → TCP  
- 没网：PC 连 SoftAP → 通常 `192.168.4.1` → **同一套** TCP  
- 应用字节流不变，只换 IP

### 错误做法

- 分别调 `wifi_init_sta()` + `wifi_init_softap()`（各自 `netif_init` / `wifi_init` / `set_mode`，互相覆盖）  
- 只把两处 `set_mode` 改成 `WIFI_MODE_APSTA`  
- 粘贴 softAP 示例却不改名：`wifi_event_handler`、`CONFIG_*`、`TAG`、SSID 宏不一致 → clang 爆错

### 正确做法

合成一次 `wifi_AP_STA_init()`：

1. 双 netif：`create_default_wifi_sta` + `create_default_wifi_ap`  
2. 一次 `esp_wifi_init`、一套事件回调（STA + AP）  
3. `WIFI_MODE_APSTA`  
4. STA / AP 各 `set_config`  
5. 一次 `esp_wifi_start`  
6. `init.c` **只调这一个**

SoftAP SSID 示例：`ESP32-test-wifi`；AP IP 常见 `192.168.4.1`。

---

## 5. TCP Server（先 Echo，再透传）

### 5.1 放哪

| 层 | 放什么 |
|----|--------|
| bsp | Wi‑Fi、UART、板级 init |
| app | `tcp_server.c`（业务桥） |

官方示例在 `examples/protocols/sockets/tcp_server`，常塞在 `main`；本仓放 `components/app`。

### 5.2 去掉官方示例依赖（必踩）

抄官方后常见红线 / 编不过：

| 依赖 | 处理 |
|------|------|
| `protocol_examples_common.h` / `example_connect()` | **删掉**；Wi‑Fi 已用自己的 APSTA |
| `CONFIG_EXAMPLE_PORT` 等 | 改成普通宏：`PORT 3333`、`KEEPALIVE_*` |
| `#ifdef CONFIG_EXAMPLE_IPV4` 包住 `inet_ntoa_r` | 宏不存在 → 接受客户端后 IP 打印乱码；去掉 ifdef，保留 IPv4 打印 |

Keepalive 含义（空闲探测，与业务 payload 无关）：

| 宏 | 作用 |
|----|------|
| `KEEPALIVE_IDLE` | 多久无数据后开始探测 |
| `KEEPALIVE_INTERVAL` | 探测间隔 |
| `KEEPALIVE_COUNT` | 几次无应答判死连接 |

### 5.3 任务必须真正创建

仅写 `tcp_server_task` 会报 unused；需：

```c
void tcp_server_start(void)
{
    xTaskCreate(tcp_server_task, "tcp_server", 4096, (void *)AF_INET, 5, NULL);
}
```

`xTaskCreate` 第 4 参只传一次（如 `AF_INET`），**不是**业务数据通道；业务走 `recv`/`send`。

### 5.4 链接错误：`undefined reference to tcp_server_start`

现象：头文件能编过，链接失败。

原因：`bsp/init.c` 调用了 app 符号，但 CMake 未 `REQUIRES app`；或改了 CMake 却只跑**裸 ninja**，未 reconfigure。

处理：

1. `bsp/CMakeLists.txt`：`REQUIRES ... app`  
2. `app/CMakeLists.txt`：`REQUIRES lwip`（及后来的 `bsp`）  
3. 用 **`idf.py reconfigure` / `idf.py build`**，不要只点只跑 ninja 的任务  
4. 成功日志里应出现编译 `tcp_server.c`、链上 `libapp`

### 5.5 烧录：`PermissionError` / 拒绝访问

```text
Could not open COMxx ... 拒绝访问
```

先停 **Monitor / 其它串口占用**，确认设备管理器端口号（曾用 COM33/COM34），再 `idf.py -p COMxx flash`。

### 5.6 Echo 验收

日志应有：

```text
Socket bound, port 3333
Socket listening
Socket accepted ...
Received N bytes: ...
```

PC 工具：

- 优先：**裸 TCP / nc**（少用 Telnet：会发协商二进制，日志 `%s` 花屏）  
- MobaXterm 可用 Telnet 会话改端口 3333 做简易文本测，正式联调仍建议 nc/网络调试助手「TCP Client」

连法：

| 路径 | PC 动作 | 目标 |
|------|---------|------|
| STA | PC 与板同 Wi‑Fi | `got ip` 的地址 `:3333` |
| SoftAP | PC 连 `ESP32-test-wifi` | 通常 `192.168.4.1:3333` |

---

## 6. 业务 UART（UART1，避开控制台脚）

### 约束

日志：`GPIO 12 and 11 are used as console UART I/O pins` → **业务勿用 11/12**。  
本实验：`UART_NUM_1`，**TX=GPIO4，RX=GPIO5**，**2M（2000000）** 8N1（与下位机汇总口对齐）；RTS/CTS 不用则 `UART_PIN_NO_CHANGE`。驱动 RX/TX 缓冲与 StreamBuffer 已按 2M 加大。

### 移植坑（同 TCP）

- 去掉 `CONFIG_EXAMPLE_UART_*`，自写宏  
- CMake：`REQUIRES esp_driver_uart esp_driver_gpio`（或工程对应驱动组件名）  
- 新文件未进 `compile_commands` → clang 报 `driver/uart.h` not found；**先完整 build**

### 先单测串口

USB‑TTL 交叉接：ESP TX↔TTL RX，ESP RX↔TTL TX，共 GND。  
确认收发字节正确后再接 TCP。

### 坑：发 `0x56`，助手显示 `05 06`

多半是 **串口助手 hex 输入方式**把一字节拆成两个半字节显示/发送，不是 UART 驱动把 `0x56` 拆成两字节。  
核对：单字节 hex、两边「十六进制」模式一致。

---

## 7. TCP ↔ UART 双环透传

### 为何不要「四任务硬绑」却无环

可以有四个角色，但 **必须用缓冲解耦**：

- `recv` 会阻塞；若同一任务里又等 UART，易卡死  
- 速率/突发不同，需要背压

最终：

| 任务 | 行为 |
|------|------|
| TCP 会话循环 | `recv` → `bridge_net2uart_send`（写入 `s_net2uart`） |
| `tcp_tx` | `bridge_uart2net_receive` → `send`（从 `s_uart2net`） |
| `uart_tx` | 环 → `uart_write_bytes` |
| `uart_rx` | `uart_read_bytes` → 环 |

`StreamBuffer` 创建时 trigger 用小值（如 1），避免等满 256 才唤醒导致延迟大。  
`s_client_sock`：accept 后置位，断开置 `-1`，避免 `tcp_tx` 往无效 fd 写。

Echo 任务逻辑改为透传后，**不要**再开 UART 自回环 echo，避免抢同一口。

### 编译与启动

`app` 依赖 `bsp`（环 API）；`init` 中先 `bsp_uart_start()` 再 Wi‑Fi/TCP。  
本仓 `idf.py build` 已通过；运行日志曾见 `UART bridge started`、`Socket listening`。

---

## 8. 透传联调：TCP 连不上（旧 IP）

### 现象

网络调试助手反复：

```text
connecting 10.212.6.66:3333 ...
TCP client can't connect to 10.212.6.66:3333
```

同时串口可能已是：

```text
got ip:10.212.6.58
Socket listening
```

### 原因

手机热点 **DHCP 换 IP**（`.66` → `.58`），客户端仍连旧地址。  
板子监听正常，错在 PC 侧目标 IP。

### 处理

1. 每次以 monitor 当前 `got ip:` 为准  
2. PC 与板同一热点/路由，关访客隔离  
3. SoftAP 路径改连 `192.168.4.1:3333`  
4. 完整验收：`nc <IP> 3333` ↔ USB‑TTL（UART1）双向字节一致；日志有 `Socket accepted`

---

## 9. 过程总表（按时间）

| 阶段 | 目标 | 关键现象 / 结论 |
|------|------|------------------|
| IDE | 能编 lab | Pick `L01_uart_log`；examples 只读；信 `idf.py build` |
| STA 移植 | 联网 | 去 Kconfig；NVS 在 init |
| STA 失败 | 定位 | 模式认错、SSID 错、5G/160MHz 不稳 |
| STA 成功 | 2.4G 热点 | `got ip:10.212.6.66`；ping 通但热点延迟高 |
| APSTA | 双入口 | 合并一次 init，勿叠两个单模式函数 |
| TCP Echo | 网络字节 | 去 `protocol_examples`；`REQUIRES app` + reconfigure |
| 烧录 | Flash | 停 Monitor；对 COM 口 |
| UART | 业务口 | UART1 TX4/RX5；先单测；注意 hex 显示 |
| 透传 | 双环 | 多任务 + StreamBuffer；先起 UART |
| TCP 失败 | 旧 IP | 以最新 `got ip` 连接 |
| NVS 配置 | SSID/端口可改 | `cfg_load`/`cfg_save`；APSTA 分 sta/ap 两份 `wifi_config_t` |
| HTTP 配网 | :80 与 TCP 分离 | SoftAP→`192.168.4.1`；同路由→`got ip`；同网勿用 4.1 |
| UART 2M | 对齐下位机 | `BRIDGE_UART_BAUD_RATE=2000000`；加大 ring |

---

## 10. 当前状态与未做完

**已完成：**

- APSTA + TCP 透传（端口 NVS，默认 3333）+ UART1 @ 2M 双环  
- NVS `conn`（含可配 `ap_ip`）  
- HTTP:80 配网页：`GET /`、`GET /api/cfg`、`POST /save`→重启  

**建议下次：**

1. SoftAP / STA 两条路径各打开一次配网页验收  
2. ROS：`transport=TCP`，填 STA IP:端口；单 socket 混传拆帧 + 重连  
3. 可选 mDNS；正式仓再对齐 901WIFI UI  

---

## 11. 相关文件一览

| 路径 | 说明 |
|------|------|
| `components/bsp/cfg.c` / `cfg.h` | NVS 连接参数 |
| `components/bsp/WIFI.c` | APSTA + SoftAP IP |
| `components/bsp/uart.c` | UART + 环 |
| `components/bsp/init.c` | 启动顺序 |
| `components/app/tcp_server.c` | TCP 桥 |
| `components/app/http_cfg.c` | HTTP 配网页 |
| `docs/L01-NVS连接参数笔记.md` | NVS 概念 |
| `docs/L01-HTTP配网页与IP发现.md` | 配网 / 查 IP |

---

## 12. 一句话回顾

**透明网关 = APSTA + TCP 透传 + UART2M 双环；配网走 HTTP:80，业务走 TCP；STA IP 用串口 `got ip` 或 SoftAP 网页查看，勿与 `192.168.4.1` 搞混。**
