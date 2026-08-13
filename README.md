# ESP32_study · 从 GD32 到 ESP32-C5（对准 VB02-WIFI-5G）

本目录是**自学笔记工程**：目标是你合上 AI 后，只靠这里的文档，也能：

1. 搭好 ESP-IDF 编译 / 烧录 / 监视环境
2. 从零拉起标准工程骨架
3. 完成 VB02 所需的基础外设与 WiFi 能力
4. 理解并遵守企业项目目录、分层与 Git 规范

正式产品代码在：`../VB02-WIFI-5G/`  
需求书：`../VB02-WIFI-5G/docs/requirements/需求书.md`

---

## 你已有的基础 → 本路线要补的

| 你熟悉（STM32/GD32） | ESP32-C5 / ESP-IDF 对应 |
|---|---|
| Keil / CubeMX / 启动文件 | ESP-IDF + CMake + `idf.py` |
| `main()` + 死循环 | `app_main()` + FreeRTOS 任务 |
| HAL/LL 寄存器、外设时钟 | 驱动组件（`driver`、`esp_wifi`…）+ `menuconfig` |
| 中断回调 | 事件循环 `esp_event` + 任务通知 |
| Flash 参数区 / EEPROM | **NVS**（键值存储） |
| lwIP / W5500 等外置网卡 | 片上 WiFi6（AP+STA） |

芯片选型：**ESP32-C5**（需求：WiFi6、2.4G/5G 双频）。不要用「随便一块 ESP32」代替验收板。

---

## 怎么用这套笔记（强制习惯）

1. **按阶段顺序**走：`00 → 01 → 02 → …`，不要跳到写正式固件。
2. 每篇末尾有 **「出门检查」**：全部勾上再进下一篇。
3. 动手工程放在 `labs/` 下，**一实验一目录**，命名与笔记编号一致。
4. 个人踩坑写进 `notes/`，不要改讲义正文（方便以后复盘）。
5. 卡住时：先看该篇「故障排查」，再查官方文档链接；仍不行再问人/AI。
6. **ESP-IDF 插件编译：** 打开 [`ESP32_study.code-workspace`](./ESP32_study.code-workspace)（多根），再 `ESP-IDF: Pick a Workspace Folder` → 选当前 lab（如 `L01_uart_log`）。不要只开本文件夹当工程根。

官方文档入口（建议收藏）：

- [ESP32-C5 Get Started](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/get-started/index.html)
- [API Guides · Build System](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-guides/build-system.html)
- [API Reference](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/index.html)

---

## AI / 下一会话交接

**新 AI 必读：** [`AI交接文档.md`](./AI交接文档.md)

有进展时覆盖更新该文档的 §4 / §5。用户可说「更新 ESP32 交接」触发。**学习轨不写入工作日报。**

## 目录地图

| 路径 | 内容 |
|------|------|
| [docs/00-学习路线图/](./docs/00-学习路线图/) | 阶段目标、与需求书功能映射、预计工时 |
| [docs/01-GD32到ESP32认知对照/](./docs/01-GD32到ESP32认知对照/) | 概念翻译表，减少「不知道该搜什么」 |
| [docs/02-环境搭建/](./docs/02-环境搭建/) | Windows + Cursor/VS Code + IDF 安装与验通 |
| [docs/03-项目骨架/](./docs/03-项目骨架/) | CMake、组件、`sdkconfig`、最小可运行工程 |
| [docs/04-外设实验/](./docs/04-外设实验/) | UART / GPIO / SPI / NVS / WiFi / TCP / HTTP |
| [docs/05-FreeRTOS与事件驱动/](./docs/05-FreeRTOS与事件驱动/) | 任务、队列、事件组（需求：双线程监控 AP/STA） |
| [docs/06-企业工程规范/](./docs/06-企业工程规范/) | 分层、命名、日志、Git、对照正式仓 |
| [docs/07-向VB02正式工程迁移/](./docs/07-向VB02正式工程迁移/) | 学习仓 → 产品仓的交接清单 |
| [labs/](./labs/) | 实验说明 + 动手工程（一实验一目录） |
| [labs/L01_uart_log/](./labs/L01_uart_log/) | **当前主实验**：透传网关 + HTTP 配网页（见其 README） |
| [notes/](./notes/) | 个人笔记与踩坑记录 |

---

## 与需求书的能力映射（学完应能独立做）

| 需求要点 | 对应学习阶段 |
|----------|--------------|
| 主控 ESP32-C5，串口调试 TX0 | 02 环境 + L01 UART |
| WiFi6，AP + Station 双模式 | L05 / L06 + 05 双任务 |
| AP：80 网页 + 自定义 TCP 端口 | L07 + L08 |
| STA：DHCP / 静态 IP、TCP 客户端 | L06 + L07 |
| 配置掉电保存、升级不擦连接参数 | L04 NVS |
| IIM42652 + 最高 32K 原始数据 | L03 SPI（传感器驱动进正式仓） |
| 内置网页参数/升级/记录 | L08 雏形 → 正式仓参考 901WIFI |
| 层级浅、多用指针 | 06 规范 |

---

## 建议节奏（有 STM32/GD32 经验）

| 阶段 | 建议天数 | 完成标志 |
|------|----------|----------|
| 环境 + hello_world | 0.5～1 | 串口看到芯片信息 |
| 骨架 + UART/GPIO | 1 | 能改引脚、能打日志 |
| SPI + NVS | 1～2 | 能读写 Flash 配置、能与假传感器通信 |
| WiFi AP/STA + TCP | 2～3 | 手机连上 AP，TCP 收发通 |
| HTTP 最小页 | 1 | 浏览器打开设备 IP 看到页 |
| 规范 + 迁入正式仓 | 1 | 按 07 清单合入 `VB02-WIFI-5G` |

合计大约 **1～1.5 周** 纯学习；之后才在产品仓写算法与 32K 吞吐。

开始请打开 → [docs/00-学习路线图/](./docs/00-学习路线图/)
