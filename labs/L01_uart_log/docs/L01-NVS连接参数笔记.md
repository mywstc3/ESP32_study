# L01 · NVS 连接参数笔记

> 工程：`labs/L01_uart_log`  
> 日期：2026-08-13  
> 对应实验纲要：[L04-NVS配置存储.md](../../../docs/04-外设实验/L04-NVS配置存储.md)  
> 相关过程：[L01-WiFi-TCP-UART调试全过程.md](./L01-WiFi-TCP-UART调试全过程.md)

---

## 1. 为什么要做

硬编码 SSID / 密码 / TCP 端口的问题：

- 换路由器或换端口就要改源码、重编译
- OTA / 重刷 app 分区时，写死在固件里的值会跟着变；**NVS 分区默认保留**（不要无脑 `erase-flash` / `nvs_flash_erase`）

目标：连接参数进 NVS，启动时读出来再启 WiFi / TCP。

---

## 2. 哪些该可改、哪些一般不用

| 建议可改（进 NVS） | 一般不动 |
|--------------------|----------|
| STA SSID / 密码 | Server 绑定地址用 `INADDR_ANY` |
| AP SSID / 密码 / 信道 | Keepalive、重试次数（可写死或 menuconfig） |
| TCP Server 端口 | UART 引脚（硬件相关） |
| 以后：TCP Client 目标 IP+端口 | STA 本机 IP（默认 DHCP） |

学习期先做：`sta_*`、`ap_*`、`ap_channel`、`tcp_port`。

---

## 3. 工程落点

| 文件 | 职责 |
|------|------|
| `bsp/cfg.h` / `cfg.c` | `conn_cfg_t` + `cfg_load` / `cfg_save` / `cfg_set_default` |
| `bsp/WIFI.c` | 启动时吃 `const conn_cfg_t *` |
| `app/tcp_server.c` | `tcp_server_start(uint16_t port)` |
| `bsp/init.c` | `cfg_load` → UART → WiFi → TCP |

启动顺序：

```text
nvs_flash_init
  → cfg_load(&s_cfg)
  → bsp_uart_start
  → wifi_AP_STA_init(&s_cfg)
  → tcp_server_start(s_cfg.tcp_port)
```

NVS namespace：`"conn"`  
键名：`sta_ssid` `sta_pass` `ap_ssid` `ap_pass` `ap_channel` `tcp_port`（读写必须同名）。

---

## 4. 核心类型与 API（速记）

### `esp_err_t`

- 本质多为 `int32_t`，ESP-IDF 统一返回码
- `ESP_OK` = 成功；其它如 `ESP_ERR_NVS_NOT_FOUND`
- 打印用 `esp_err_to_name(err)`，不要只打数字

### `nvs_handle_t`

- `typedef uint32_t nvs_handle_t`：打开 NVS 后的「门票」
- 流程：`nvs_open` → `get/set` →（写则）`nvs_commit` → `nvs_close`

### `nvs_open(ns, mode, &h)`

| 参数 | 含义 |
|------|------|
| `"conn"` | 命名空间（配置隔间） |
| `NVS_READONLY` / `NVS_READWRITE` | 只读 load / 可写 save |
| `&h` | 输出句柄 |

### `nvs_get_str` / `nvs_set_str`

- `str` = string
- `get` 前：`length` 设为缓冲区大小；成功后库可能改写该长度

同类：`nvs_get_u8` / `nvs_set_u8`、`nvs_get_u16` / `nvs_set_u16`。

### `static`（本文件用法）

- 文件顶层 `static` 函数/变量：**仅本 `.c` 可见**（如 `get_str_or_def`、`TAG`）
- 对外接口（`cfg_load`）不要加 `static`，并在 `.h` 声明

---

## 5. `cfg_load` / `cfg_save` 逻辑

### save

1. `nvs_open(..., NVS_READWRITE, &h)`
2. 逐键 `nvs_set_*`（一步失败则后面不再写，保留首个错误码）
3. `nvs_commit` → `nvs_close`

链式 `if (err == ESP_OK)` 或 `goto fail` 都是为了：**失败短路 + 不半套配置**。

### load

1. `cfg_set_default(out)` 先填默认
2. 只读打开；namespace 不存在则直接 `cfg_save` 默认值
3. 每个键三种结果：
   - `ESP_OK` → 用 NVS 值覆盖 `out`
   - `ESP_ERR_NVS_NOT_FOUND` → 保留默认，`need_save = true`
   - 其它错误 → `goto fail`（统一 `nvs_close`）
4. 若 `need_save` → `cfg_save(out)` 把缺键补齐（含固件升级新加字段）

外层 `{ uint16_t port = ...; ... }` 的大括号只是**缩小局部变量作用域**，不是语法必须。

---

## 6. 接到 WiFi / TCP 时注意

### 变量名别撞车

```c
void wifi_init_sta(const conn_cfg_t *cfg)
{
    wifi_init_config_t wifi_cfg = WIFI_INIT_CONFIG_DEFAULT(); // 勿再叫 cfg
}
```

参数叫 `cfg` 时，局部 `WIFI_INIT_CONFIG_DEFAULT` 请用 `wifi_cfg`。

### `wifi_config_t` 是 union

STA 与 AP **不能**填在同一份结构里再 `set_config` 两次。应：

```c
wifi_config_t sta_config;
wifi_config_t ap_config;
fill_sta_config(&sta_config, cfg);
fill_ap_config(&ap_config, cfg);
esp_wifi_set_config(WIFI_IF_STA, &sta_config);
esp_wifi_set_config(WIFI_IF_AP, &ap_config);
```

### init 必须先有变量

```c
static conn_cfg_t s_cfg;
cfg_load(&s_cfg);
wifi_AP_STA_init(&s_cfg);   // 不是未定义的 &cfg
```

### TCP 端口

任务参数用 `(void *)(uintptr_t)port` 传入；`bind` 用 `htons(port)`。

---

## 7. 怎么改参数、怎么验收

| 方法 | 做法 |
|------|------|
| 改默认宏 | 改 `cfg.c` 的 `DEF_*`；若 NVS 已有旧值需擦 NVS 或再 save |
| 代码测一次 | load 后改 `s_cfg.tcp_port` → `cfg_save` → 复位，确认仍是新值 |
| 以后 | 串口命令或 L08 网页 POST → `cfg_save` |

验收：

- 日志有 `cfg: loaded: ...` / `init: net cfg: ...` / `TCP bridge started on port ...`
- 复位后 SSID、端口不变
- 重烧 app（不擦 NVS）后配置仍在

---

## 8. 和课程实验的对应

| 纲要 | 本 lab 现状 |
|------|-------------|
| L04 NVS | 已做 `conn` namespace + load/save |
| L07 端口/IP 可改 | Server 端口已可改；Client 目标 IP 尚未做 |
| L08 网页改参 | 已做：`app/http_cfg.c` HTTP:80；`GET /` 表单、`POST /save`→NVS→重启；与 TCP 透传分离 |

量产注意：**禁止**升级流程里无脑 `nvs_flash_erase`。

配网用法：手机连 SoftAP → 浏览器 `http://<ap_ip>/`（默认 `192.168.4.1`）→ 改 STA/AP/端口/AP IP → 保存重启。  
查 STA IP / 同路由开网页细节：[L01-HTTP配网页与IP发现.md](./L01-HTTP配网页与IP发现.md)。

---

## 9. 一句话

**默认值宏只负责「出厂底稿」；运行真相在 NVS 的 `conn` 命名空间；启动 `cfg_load` 后再启 WiFi/TCP，升级不擦连接配置。**
