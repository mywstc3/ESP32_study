# L01_uart_log · 实验工程说明

> Target：**esp32c5** · ESP-IDF v5.5.x  
> 工程路径：`labs/L01_uart_log`

本 lab 已把多阶段能力合在同一工程里验证（UART + APSTA + NVS + TCP 透传 + HTTP 配网），不拆成 L04～L08 多个空目录。

## 笔记索引（先读这些）

| 文档 | 内容 |
|------|------|
| [docs/L01-WiFi-TCP-UART调试全过程.md](./docs/L01-WiFi-TCP-UART调试全过程.md) | 透传联调踩坑全过程 |
| [docs/L01-NVS连接参数笔记.md](./docs/L01-NVS连接参数笔记.md) | NVS / `cfg_load` / `cfg_save` |
| [docs/L01-HTTP配网页与IP发现.md](./docs/L01-HTTP配网页与IP发现.md) | HTTP:80 配网、双 IP、怎么查 STA IP |

课程纲要（对照验收）：`docs/04-外设实验/L01`～`L08`。

## 当前能力一览

```text
HTTP :80     配网页（改 SSID/密码/AP IP/TCP 端口 → NVS → 重启）
TCP  :3333   透传（默认端口，可 NVS 改）← ROS / 网络助手
UART1 @ 2M   TX=GPIO4 RX=GPIO5 ← 下位机唯一汇总口（不拆两路）
WiFi         APSTA：SoftAP + STA
```

| 项 | 说明 |
|----|------|
| SoftAP 默认 | SSID `ESP32-test-wifi`，IP `192.168.4.1`，密码见 NVS/默认 |
| STA | 连路由器后看串口 `got ip:`（例 `192.168.0.105`） |
| 配网页 | SoftAP → `http://192.168.4.1/`；同路由 → `http://<got ip>/` |
| 透传 | `IP:tcp_port`，与 HTTP **分开** |

## 启动顺序

```text
nvs_flash_init → cfg_load → uart → wifi_AP_STA_init
  → tcp_server_start → http_cfg_start
```

## 组件

| 路径 | 职责 |
|------|------|
| `components/bsp/cfg.*` | NVS `conn` |
| `components/bsp/WIFI.*` | APSTA + SoftAP IP |
| `components/bsp/uart.*` | UART + StreamBuffer 双环 |
| `components/bsp/init.*` | 启动 |
| `components/app/tcp_server.*` | TCP 桥 |
| `components/app/http_cfg.*` | HTTP 配网页 |

## 编译烧录

工作区选 **`L01_uart_log`**，Target=`esp32c5`：

```powershell
idf.py build
idf.py -p COMx flash monitor
```

退出 Monitor：`Ctrl+]`。烧录前先停 Monitor。

## 与 ROS

- ESP：**一条** TCP 字节流；不拆两路串口  
- ROS：`transport=TCP`，填 STA IP + 端口；帧合成/拆分在 ROS  
- 配网用 ESP `:80`，不是 `joint_state_web:8765`
