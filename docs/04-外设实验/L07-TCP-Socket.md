# L07 · TCP Socket（Server + Client）

## 目标对照需求

| 模式 | 需求 | 本 Lab |
|------|------|--------|
| AP | 80 端口 HTTP（下节）+ **自定义端口 TCP** | 先做自定义端口 **TCP Server** |
| STA | **TCP Client**，服务器 IP/端口可改 | 做 TCP Client，参数来自 NVS |

## API

BSD socket：`socket` / `bind` / `listen` / `accept` / `connect` / `send` / `recv` / `closesocket`  
头文件：`lwip/sockets.h`

建议每个监听做一个 **独立 task**，避免阻塞 `app_main`。

## Server 最小流程

```text
socket(AF_INET, SOCK_STREAM, IPPROTO_IP)
setsockopt(SO_REUSEADDR)
bind(INADDR_ANY, port)
listen
loop: accept → recv/send → close client
```

测试工具：手机/PC 网络调试助手，连 `192.168.4.1:自定义端口`。

## Client 最小流程

```text
等 STA_GOT_IP
socket → connect(server_ip, port)
循环 send 心跳或传感器假数据
```

## 验收标准

- [ ] AP 下自定义端口：PC 可收发字符串  
- [ ] STA 下作为 Client 连上你电脑上的 TCP 服务端  
- [ ] 端口与 IP 可从 NVS 读取  

## 企业提示（指针与缓冲）

需求：多用指针、少大变量。

- 接收缓冲用静态或堆上单块，`accept` 后把 `fd` 与缓冲指针传给处理函数  
- 避免在任务栈上开巨大数组（易栈溢出）
