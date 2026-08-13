# L06 · WiFi Station（DHCP + 静态 IP）

## 目标

满足需求：

> Station 连接时支持 DHCP 自动分配、静态 IP（掩码、网关）修改；默认 DHCP

## 步骤 A：DHCP

1. `esp_netif_create_default_wifi_sta`  
2. `WIFI_MODE_STA` 或后续 `APSTA`  
3. 事件：`WIFI_EVENT_STA_START` → `esp_wifi_connect`  
4. `IP_EVENT_STA_GOT_IP` → 打印 IP  

用 EventGroup 等待 `WIFI_CONNECTED_BIT`（对照 `softap_sta.c`）。

## 步骤 B：静态 IP

逻辑顺序：

1. `esp_netif_dhcpc_stop(sta_netif)`  
2. 填 `esp_netif_ip_info_t`（ip/netmask/gw）  
3. `esp_netif_set_ip_info(sta_netif, &info)`  
4. 再 `esp_wifi_connect`  

地址字符串解析可用 `esp_netif_str_to_ip4`。

把「是否静态 / 三元组」存 NVS（接 L04）。

## 验收标准

- [ ] DHCP 能拿到 IP 并访问局域网  
- [ ] 切静态 IP 后与电脑同网段可 ping 通  
- [ ] 复位后从 NVS 恢复模式  

## 与 AP 并存预告

产品要 AP+STA：模式设 `WIFI_MODE_APSTA`，**两个 netif**，两个监控任务（见 05）。  
本 Lab 先把 STA 单独做稳。
