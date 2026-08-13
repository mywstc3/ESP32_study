# L08 · 内置网页雏形（端口 80）

## 目标

需求：AP 时 **80 端口与网页通讯**；网页可参考 901WIFI / VB02 上位机。  
本 Lab 只做：**能打开的最小 HTML 页 + 一个只读 API**，不追求完整产品 UI。

## 推荐组件

`esp_http_server`  
文档：[HTTP Server](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/protocols/esp_http_server.html)

## 步骤

1. SoftAP 起来且有 IP  
2. `httpd_start` 监听 80  
3. 注册 URI：

| URI | 方法 | 作用 |
|-----|------|------|
| `/` | GET | 返回简单 HTML（设备名、IP、链到设置） |
| `/api/cfg` | GET | 返回当前 NVS 配置 JSON（可手写拼接） |

4. 手机连 AP → 浏览器打开 `http://192.168.4.1/`  

后续（正式仓再做）：

- POST 改参数写 NVS  
- 升级包上传  
- 数据曲线 / 记录（参考 901WIFI）

## 验收标准

- [ ] 浏览器能打开自写页面  
- [ ] 至少展示：SSID、本机 IP、TCP 端口  
- [ ] 代码结构：HTTP 与 WiFi 初始化分离（便于合入 `net_svc` 组件）  

## 注意

- HTML 可 `embed` 进固件或放 LittleFS；学习期字符串字面量即可  
- 不要在 HTTP 回调里做长时间 SPI 读 32K 数据；用队列交给发送任务
