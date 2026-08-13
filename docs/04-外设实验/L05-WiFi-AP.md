# L05 · WiFi SoftAP

## 目标

设备发出热点，手机可连接；为「AP 被连接 + 开两个 socket」打底。

## 必读对照

正式仓示例：`../../VB02-WIFI-5G/project/VB02-wifi-5G/main/softap_sta.c`  
先**阅读**事件回调与 `wifi_init_softap`，再自己在 `labs/L05_wifi_ap` 写一版「仅 AP」。

## 最小初始化顺序（记住）

1. `nvs_flash_init`  
2. `esp_netif_init`  
3. `esp_event_loop_create_default`  
4. `esp_netif_create_default_wifi_ap`  
5. `esp_wifi_init` → `esp_wifi_set_mode(WIFI_MODE_AP)` → `esp_wifi_set_config` → `esp_wifi_start`  

## 步骤

1. SSID/密码先写死；跑通后再改 NVS（L04）  
2. 注册 `WIFI_EVENT_AP_STACONNECTED / DISCONNECTED` 打日志  
3. 手机连接后，记下车机端默认网关 IP（常见 `192.168.4.1`，以实测为准）  

CMake 参考正式仓：`PRIV_REQUIRES esp_wifi nvs_flash`（按你用到的组件增减）

## 验收标准

- [ ] 手机能搜到并连上热点  
- [ ] 串口打印 station join/leave  
- [ ] 笔记记录：AP IP = __________  

## 注意（C5 / 双频）

- menuconfig 里关注国家码、频段（2.4G/5G）能力  
- 学习阶段先固定一个信道跑通；双频验收放到产品测试文档  

## 故障排查

- 手机连上无 IP：DHCP server 未起（用 default netif 一般会带）  
- 无热点：模式/启动顺序错、天线未接（外置天线板特别注意）
