# 05 · FreeRTOS 与事件驱动

需求原话：

> 2 个不同线程监控 AP、station。层级不要搞太深，多用指针，少定义变量。

## 1. 和裸机的关键差异

`app_main` 本身跑在一个任务里。你再 `xTaskCreate` 出来的才是「另一个线程」。

常见优先级：

- WiFi/协议栈：系统已占用若干优先级  
- 你的监控任务：中等  
- 采样任务：较高（但不要饿死协议栈）  
- 日志/网页：较低  

先保证**正确**，再谈优先级调优。

## 2. 推荐的产品级任务拆分（浅层）

```text
app_main
  ├─ 初始化 NVS / netif / wifi
  ├─ task_wifi_ap_monitor      // 盯 AP 事件、维系 AP 侧服务
  ├─ task_wifi_sta_monitor     // 盯 STA 连接/重连/IP
  ├─ task_tcp_server           // 自定义端口（AP）
  ├─ task_http_server          // 80（也可在 httpd 内部线程）
  ├─ task_tcp_client           // STA 模式客户端
  └─ task_sensor_sample        // SPI 采样 → 队列指针交给发送
```

不要再包一层 `XxxManagerFactory`。

## 3. 同步原语怎么选

| 场景 | 用什么 |
|------|--------|
| WiFi 已连接 / 已获 IP | **EventGroup** 位图（官方示例同款） |
| 采样数据交给发送 | **Queue** 传指针（或 ringbuffer） |
| 配置结构多任务读写 | **Mutex** 保护一份 `conn_cfg_t` |
| 关中断极短保护 | critical section（少用，别拖时间） |

队列传指针示例思路：

```c
accel_frame_t *frame = malloc(...); /* 或静态池 alloc */
fill(frame);
xQueueSend(q, &frame, 0);   /* 传指针 */
/* 消费方 free 或归还池 */
```

## 4. 事件回调里能做什么

`esp_event` 回调：**短、快、可重入风险意识**。

允许：置 EventGroup 位、发队列、计数  
禁止：长时间 SPI 暴读、大块 `printf`、死等 socket

## 5. 练习作业（改 L05+L06）

- [ ] 两个任务分别打印 AP / STA 状态摘要，1s 一次  
- [ ] STA 断线自动 `esp_wifi_connect` 限次重试  
- [ ] 用一份 `conn_cfg_t *` 全局指针（或单例获取函数），避免到处拷贝结构体  

## 出门检查

- [ ] 能画出自己的任务图（一张纸）  
- [ ] 能解释为何 HTTP 回调不直接做 32K 采样  
- [ ] 读过 `softap_sta.c` 的 EventGroup 用法
