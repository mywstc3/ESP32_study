# L08 · 内置网页雏形（端口 80）

## 目标

需求：AP 时 **80 端口与网页通讯**；网页可参考 901WIFI / VB02 上位机。  
本 Lab：**最小 HTML 配网页 + 只读 API + POST 写 NVS**，与 TCP 透传端口分离。

## 推荐组件

`esp_http_server`  
文档：[HTTP Server](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/protocols/esp_http_server.html)

## 步骤（L01 已落地）

1. SoftAP / APSTA 起来  
2. `httpd_start` 监听 **80**（`app/http_cfg.c`）  
3. 注册 URI：

| URI | 方法 | 作用 |
|-----|------|------|
| `/` | GET | 配网 HTML（展示 STA IP、表单） |
| `/api/cfg` | GET | 当前配置 JSON |
| `/save` | POST | 写 NVS → 重启 |

4. 打开方式：

| 场景 | URL |
|------|-----|
| 连 SoftAP | `http://192.168.4.1/`（或已改的 AP IP） |
| 同路由器 | `http://<STA got ip>/` |

## 验收标准

- [x] 浏览器能打开自写页面  
- [x] 至少展示：SSID、本机 IP、TCP 端口  
- [x] HTTP 与 WiFi/TCP 分离（`http_cfg` vs `tcp_server`）  
- [x] POST 保存进 NVS 并重启  

实操笔记：[L01-HTTP配网页与IP发现.md](../../labs/L01_uart_log/docs/L01-HTTP配网页与IP发现.md)

## 注意

- 学习期 HTML 字符串即可；产品可再 embed / LittleFS / 对齐 901WIFI  
- **不要**在 TCP 透传口改 WiFi  
- 同路由不要用 `192.168.4.1`（那是 SoftAP 网段）  
- 不要在 HTTP 回调里做长时间阻塞业务  
