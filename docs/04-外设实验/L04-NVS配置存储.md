# L04 · NVS 配置存储

## 目标

把「连接参数」存进 NVS，对应需求：

> 固件升级不擦除连接配置，如 IP、端口、网关、掩码等

## 为什么必须学

OTA / 重刷应用分区时，**NVS 分区默认保留**（只要你不故意 erase 整片或抹 NVS）。  
把 SSID、静态 IP、TCP 端口放这里，而不是写死在固件常量里。

文档：[NVS](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/storage/nvs_flash.html)

## 步骤

1. `app_main` 开头：

```c
ESP_ERROR_CHECK(nvs_flash_init());
/* 若 ESP_ERR_NVS_NO_FREE_PAGES 等，按官方示例 erase 再 init —— 仅开发期 */
```

2. 设计一个极简配置结构（学习用）：

```c
typedef struct {
    char sta_ssid[32];
    char sta_pass[64];
    int  use_static_ip; /* 0 DHCP, 1 static */
    char ip[16];
    char mask[16];
    char gw[16];
    uint16_t tcp_port;
} conn_cfg_t;
```

3. 封装：

- `cfg_load(conn_cfg_t *out)`：没有键则填默认值并保存一份  
- `cfg_save(const conn_cfg_t *in)`  

4. 用 `nvs_set_str` / `nvs_set_u16` / `nvs_commit`  
5. 复位后再读，确认还在  

CMake：`REQUIRES nvs_flash`

## 验收标准

- [x] 断电/复位后配置仍在（lab：`L01_uart_log` 的 `bsp/cfg.*`，namespace `conn`）  
- [x] 能区分「连接参数」与「其它恢复默认的参数」（为正式产品划 NVS namespace，如 `conn` / `app`）  
- [x] 笔记写明：量产升级策略里**禁止**无脑 `nvs_flash_erase`  

实操笔记：[labs/L01_uart_log/docs/L01-NVS连接参数笔记.md](../../labs/L01_uart_log/docs/L01-NVS连接参数笔记.md)

## 企业提示

- namespace：`nvs_open("conn", NVS_READWRITE, &h)`  
- 键名短而稳：`ssid` `port` `ip`  
- 结构体版本号：`cfg_ver`，方便以后迁移
