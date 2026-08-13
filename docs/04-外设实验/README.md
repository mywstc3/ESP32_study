# 04 · 外设实验总览

一实验一目录，统一放在：

```text
ESP32_study/labs/L01_uart_log/
ESP32_study/labs/L02_gpio/
...
```

规则：

1. **先读对应 `Lxx-*.md`，再动手**；把关键串口 log 贴到 `notes/`  
2. 每个 Lab 结束必须满足文内「验收标准」  
3. 不要在一个工程里堆所有实验；复制 skeleton 再改  
4. 引脚以**你的板子原理图**为准；文中引脚仅为示例，需改成实板  

与需求书映射见 [00-学习路线图](../00-学习路线图/)。

| Lab | 纲要文档 | 实操工程 / 笔记 |
|-----|----------|-----------------|
| L01 | [L01-UART日志.md](./L01-UART日志.md) | [`labs/L01_uart_log`](../../labs/L01_uart_log/) · [README](../../labs/L01_uart_log/README.md) · [全过程](../../labs/L01_uart_log/docs/L01-WiFi-TCP-UART调试全过程.md) |
| L02 | [L02-GPIO.md](./L02-GPIO.md) | |
| L03 | [L03-SPI-IIM42652准备.md](./L03-SPI-IIM42652准备.md) | |
| L04 | [L04-NVS配置存储.md](./L04-NVS配置存储.md) | 已合入 L01：`cfg.*` · [NVS 笔记](../../labs/L01_uart_log/docs/L01-NVS连接参数笔记.md) |
| L05 | [L05-WiFi-AP.md](./L05-WiFi-AP.md) | 已合入 L01：APSTA SoftAP |
| L06 | [L06-WiFi-STA.md](./L06-WiFi-STA.md) | 已合入 L01：STA + `got ip`（静态 IP 未做） |
| L07 | [L07-TCP-Socket.md](./L07-TCP-Socket.md) | 已合入 L01：TCP Server 透传；Client 未做 |
| L08 | [L08-HTTP网页雏形.md](./L08-HTTP网页雏形.md) | 已合入 L01：`http_cfg` · [HTTP/IP 笔记](../../labs/L01_uart_log/docs/L01-HTTP配网页与IP发现.md) |

**说明：** `L01_uart_log` 当前是「透传网关」综合工程，覆盖 L01+L04～L08 主路径；L02/L03 与 STA 静态 IP、TCP Client 仍按分册补齐。
