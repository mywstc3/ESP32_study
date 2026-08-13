# L01 · HTTP 配网页与 IP 发现

> 工程：`labs/L01_uart_log`  
> 日期：2026-08-13  
> 纲要：[L08-HTTP网页雏形.md](../../../docs/04-外设实验/L08-HTTP网页雏形.md)  
> 相关：[L01-NVS连接参数笔记.md](./L01-NVS连接参数笔记.md) · [L01-WiFi-TCP-UART调试全过程.md](./L01-WiFi-TCP-UART调试全过程.md)

---

## 1. 两条通道（不要混）

```text
HTTP :80     → 配网 / 改参数 / 看 STA IP     （浏览器）
TCP  :3333   → 业务透传字节流               （ROS / 网络助手）
UART1 @ 2M   → 下位机唯一汇总口             （ESP 不拆两路）
```

| 通道 | 做什么 | 不做什么 |
|------|--------|----------|
| HTTP | `cfg_save` → 重启；展示 STA/AP IP | 不转发到 UART |
| TCP | 原样 TCP↔UART | 不解析「改 WiFi」命令 |

在 3333 上发配置字符串会**原样进下位机**，不会进 NVS。

---

## 2. 两个 IP（APSTA）

| 角色 | 含义 | 默认/示例 | 谁改 |
|------|------|-----------|------|
| **AP IP** | SoftAP 本机地址 | `192.168.4.1`（NVS `ap_ip` 可改） | 网页可改 |
| **STA IP** | 连路由器后 DHCP 得到 | 如 `192.168.0.105`（会变） | 一般只读「知道」 |

启动日志对照：

```text
SoftAP IP set to 192.168.4.1
got ip:192.168.0.105
HTTP cfg page on :80
TCP bridge started on port 3333
```

---

## 3. 怎么打开配网页

| 你连的网 | 浏览器地址 |
|----------|------------|
| 板子热点 `ESP32-test-wifi` | **`http://192.168.4.1/`**（或你改过的 AP IP） |
| 与板同一路由器（STA） | **`http://<got ip>/`**，如 `http://192.168.0.105/` |

注意：

- 用 **http**，不要 https  
- **同路由时打不开 `192.168.4.1`**（那是 SoftAP 网段）  
- 同路由打不开 STA IP 时：查 AP 隔离、先 `ping`、或改连 SoftAP

### 推荐日常流程（不必先知道 STA IP）

```text
① 手机连 SoftAP「ESP32-test-wifi」
② 打开 http://192.168.4.1/
③ 页面上读 STA IP（只读）；改 SSID/密码/AP IP/TCP 端口
④ 保存并重启
⑤ ROS 填网页上看到的 STA IP + TCP 端口做透传
```

---

## 4. 怎么「知道」STA IP

STA IP **不要背**，用下面任一方式查：

1. **串口**：`got ip:x.x.x.x`  
2. **SoftAP 网页**：连热点 → `http://192.168.4.1/` → 页顶 STA IP  
3. **同路由直接开网页**：若已知大概网段，可用上次 IP；变了再用 1/2  
4. 路由器管理页按 MAC 查（日志里 STA MAC 类似 `10:bd:a3:e0:b2:38`）

尚未做：mDNS（如 `xxx.local`）。

---

## 5. 网页能改什么

| 字段 | 说明 |
|------|------|
| STA SSID / 密码 | 连哪路路由 |
| AP SSID / 密码 | 板子热点叫什么 |
| AP IP | SoftAP 地址（可改，默认 `192.168.4.1`） |
| AP 信道 / TCP 端口 | 写入 NVS |
| STA IP | **只读展示**（DHCP） |

接口（`app/http_cfg.c`）：

| URI | 方法 | 作用 |
|-----|------|------|
| `/` | GET | 配网表单 |
| `/api/cfg` | GET | JSON（含 `sta_ip`） |
| `/save` | POST | 表单 → `cfg_save` → 约 0.8s 后 `esp_restart` |

NVS namespace：`conn`；键含 `ap_ip` 等。详见 NVS 笔记。

---

## 6. 和 ROS / `joint_state_web` 的关系

| 网页 | 跑在哪 | 用途 |
|------|--------|------|
| ESP `:80` | 板子 | 配 WiFi、查 STA IP |
| ROS `:8765` | 工控机/板端 ROS | 关节监视；选 serial/TCP、填 ESP IP:端口 |

**不是同一个页。** ROS 不负责给 ESP 配网；ESP 不拆两路串口——混传帧合成/拆分在 ROS（`wtzn_serial_pkg`）。

---

## 7. 文件与启动顺序

| 文件 | 职责 |
|------|------|
| `bsp/cfg.c` | NVS；含 `ap_ip` |
| `bsp/WIFI.c` | APSTA；SoftAP 应用 `ap_ip` |
| `app/http_cfg.c` | HTTP:80 |
| `app/tcp_server.c` | TCP 透传（端口来自 NVS） |
| `bsp/uart.c` | UART1 @ 2M + 双环 |

```text
nvs_flash_init → cfg_load → uart → wifi_AP_STA_init
  → tcp_server_start(port) → http_cfg_start()
```

---

## 8. 验收清单

- [ ] 日志有 `HTTP cfg page on :80`  
- [ ] SoftAP：`http://192.168.4.1/` 能开表单  
- [ ] 同路由：`http://<got ip>/` 能开（无隔离时）  
- [ ] 保存后重启，SSID/端口/AP IP 仍在  
- [ ] TCP `:3333` 透传不受配网页影响  

---

## 9. 一句话

**配网用 SoftAP 的固定/可配 AP IP 开 HTTP；透传用串口或网页上读到的 STA IP + TCP 端口；两条路永远分开。**
