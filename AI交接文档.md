# ESP32_study / VB02 学习路线 — AI 交接文档

> **用途**：新 AI 优先读本文件，再按需打开链接的学习笔记与正式仓。  
> **最后更新**：2026-08-13（`L01_uart_log`：APSTA+NVS+TCP 透传+HTTP 配网+UART2M；文档已同步）  
> **用户**：毛宇文（熟悉 STM32/GD32，**无** ESP32 经验，用本项目学 ESP32-C5）  
> **学习仓**：`e:\wtzn\wt_project\ESP32_study`（本目录）  
> **产品仓**：`e:\wtzn\wt_project\VB02-WIFI-5G` → https://github.com/witrobot/VB02-WIFI-5G  
> **需求书**：`VB02-WIFI-5G/docs/requirements/需求书.md`  
> **相关联调**：轮臂 ROS 侧 TCP 混传 / `joint_state_web`（ESP 只提供单字节流）

---

## 0. AI 交互约定

1. **用中文**回答用户；代码标识符、路径、命令可保留英文。  
2. **不自动 commit/push**，除非用户明确要求。  
3. **学习优先于代劳**：用户目标是「只靠笔记不用 AI 也能搭框架/环境/外设」。  
   - 默认：指向对应笔记章节 + 检查清单，解答卡点；**告诉用户怎么改，不要直接改文件**（除非用户明确说「帮我改 / 直接改」）。  
   - 仅当用户**明确要求代写/改代码**时，才在 `labs/` 或产品仓改代码。  
4. **两仓分离**：学习动作在 `ESP32_study/labs/`；产品发布代码在 `VB02-WIFI-5G/project/`。不要在学习仓写死 32K 性能优化当交付。  
5. **芯片 Target 必须 `esp32c5`**（WiFi6 双频）；不要用普通 ESP32 替代验收。  
6. **框架走 ESP-IDF**（与正式仓一致），不用 Arduino 做最终产品。  
7. 每次会话有进展时：**覆盖更新本文件**的 §4 当前状态、§5 下一步，并改页头「最后更新」日期。  
8. Windows 下写中文 md 用 **UTF-8**（避免 PowerShell 默认 Unicode/管道搞坏编码）。  
9. **禁止写入日报：** `ESP32_study` 学习轨（搭环境、读笔记、labs 实验、本交接文档本身）**一律不进**工作日报 / 「日报用进度」/ 杂项日报。写日报的 AI **跳过本仓**。仅当用户在 **`VB02-WIFI-5G` 产品仓**做出可验收的产品进展时，才按该项目正式进度文件写日报。

---

## 0.5 与日报的关系（强制）

| 内容 | 是否进日报 |
|------|------------|
| 本目录学习笔记 / labs / 环境搭建 | **否** |
| 本 AI 交接文档的进度更新 | **否** |
| `VB02-WIFI-5G` 产品固件、验收、项目进度看板 | **是**（走产品仓自己的进度机制，不读本文件 §4） |

本文件**没有**「日报用进度」小节；§4 仅供 AI 会话交接。

---

## 1. 一句话说明

用户要把 GD32 上的 VB02 能力移到 **ESP32-C5**（产品：WT-VB02-WF-5G）；先在 `ESP32_study` 用笔记自学 IDF，再按 `07` 迁入 `VB02-WIFI-5G` 正式固件仓。

---

## 2. 两仓职责

| 仓 | 职责 | AI 改什么 |
|----|------|-----------|
| `ESP32_study` | 学习笔记 + `labs/` 实验 | 笔记、交接文档；（受请时）实验代码 |
| `VB02-WIFI-5G` | 产品需求/进度/可交付固件 | 仅在学习毕业或用户明令后改产品代码 |

产品仓已有示例：

- `project/hello_world/` — 官方点亮  
- `project/VB02-wifi-5G/main/softap_sta.c` — Espressif SoftAP+STA 示例（**起点不是成品**）

协作规范：`VB02-WIFI-5G/CONTRIBUTING.md`（分支 `feature/*`，commit 前缀 feat/fix/docs/chore，不直推 main）。

---

## 3. 学习笔记目录（已落地）

| 路径 | 内容 |
|------|------|
| `README.md` | 总入口 |
| `AI交接文档.md` | **本文件**（给下一个 AI） |
| `docs/00-学习路线图/` | 阶段勾选看板 |
| `docs/01-GD32到ESP32认知对照/` | 概念翻译表 |
| `docs/02-环境搭建/` | 安装 IDF + 检查清单 |
| `docs/03-项目骨架/` | CMake/组件/最小工程 |
| `docs/04-外设实验/L01–L08` | UART→GPIO→SPI→NVS→AP→STA→TCP→HTTP |
| `docs/05-FreeRTOS与事件驱动/` | 双任务监控 AP/STA |
| `docs/06-企业工程规范/` | 分层、代码规范、Git |
| `docs/07-向VB02正式工程迁移/` | 合入产品仓顺序 |
| `docs/08-ESP-IDF官方examples导读/` | IDF `examples/` 分类与各示例作用；对照 L01–L08 |
| `labs/` | 实验说明 + 用户自建实验工程 |
| `notes/` | 个人踩坑/引脚/环境填空 |

---

## 4. 当前状态（仅 AI 交接，不进日报）

| 项 | 状态 | 备注 |
|----|------|------|
| 学习笔记 | ✅ | `docs/00`～`08`；L04/L08 验收勾选已与 L01 对齐 |
| AI 交接文档 | ✅ | 本文件；学习轨不进日报 |
| IDF 安装/版本 | ✅ | 本机 **v5.5.5**；Target **esp32c5** |
| hello_world 烧录 | ✅ | 早期已验通 |
| L00_skeleton | ⬜ | 可跳过；直接用 L01 |
| **L01_uart_log（综合）** | ✅ | APSTA + NVS + TCP 透传 + HTTP:80 + UART1@2M |
| L02 / L03 | ⬜ | GPIO / SPI |
| L04～L08 分册能力 | ✅ 主路径 | 合入 L01；缺：STA 静态 IP、TCP Client、mDNS、901WIFI UI |
| 板级引脚表 | 部分 | UART1 TX4/RX5；完善见 `notes/` |
| 产品仓组件化合入 | ⬜ | 见 `07` |

**最近一次会话要点（2026-08-13）**

- `L01_uart_log`：透明网关形态落地。  
  - TCP↔UART1 透传（默认 :3333，端口 NVS）；UART **2M**；双环加大。  
  - NVS `conn`：STA/AP SSID 密码、`ap_ip`、信道、`tcp_port`。  
  - HTTP:80 配网页（`http_cfg`）：`GET /`、`/api/cfg`、`POST /save`→重启；**与 TCP 分离**。  
- IP 发现：SoftAP → `http://192.168.4.1/`；同路由 → `http://<got ip>/`（勿混用 4.1）。  
- 文档：  
  - `labs/L01_uart_log/README.md`  
  - `docs/L01-HTTP配网页与IP发现.md` / NVS 笔记 / 全过程  
  - `docs/00`、`04/README`、`L04`/`L08` 勾选更新  
- ROS：ESP 单字节流；混传拆帧在 ROS；配网用 ESP 网页不是 8765。

**更早（2026-08-10 / 08-06）**

- `docs/08` examples 导读；多根工作区需 Pick `L01_uart_log`。  
- 讲义迁入 `docs/`；学习轨不进日报。

---

## 5. 下一步（给下一个 AI）

若用户未另有指令，默认：

1. 工作区 Pick **`L01_uart_log`**；先读 [`labs/L01_uart_log/README.md`](./labs/L01_uart_log/README.md)。  
2. 验收配网页两条路径（SoftAP `192.168.4.1` / STA `got ip`）。  
3. 协助 ROS TCP 联调约定：单 socket、断线重连；**不要**在 TCP 口配网。  
4. 可选：mDNS、STA 静态 IP、TCP Client、L02/L03。  
5. 迁入 `VB02-WIFI-5G` 前走 `docs/07`；未明令勿改产品主干。

用户若说「更新 ESP32 交接」：覆盖 §4 / §5 与页头日期。

---

## 6. 产品需求要点（移植时不要忘）

来自需求书：

- 主控 **ESP32-C5**；传感器 **IIM42652**；调试口 TX0/GND  
- WiFi6，**AP + Station**；**两个线程/任务**分别监控  
- AP：**80** HTTP 网页 + **自定义端口** TCP（给客户）  
- STA：DHCP 默认 / 静态 IP（掩码、网关）；TCP **客户端**  
- 升级**不擦**连接配置 → 必用 **NVS**  
- 高速模式 **32K** 三轴加速度原始数据（正式验收）  
- 内置网页（参考 901WIFI / VB02 上位机）  
- 层级不要深；多用指针，少大堆栈上大数组  

交期：**2026-08-20**，样机 2 台。

---

## 7. 明确不要做的事

- 不要一上来把整份 GD32 VB02 工程硬粘贴进 ESP  
- 不要跳过 NVS 把 IP/端口写死在代码里当长期方案  
- 不要在 HTTP 回调里直接做 32K SPI 暴读  
- 不要未经用户同意改 `VB02-WIFI-5G` 主干道并推送  
- 不要用普通 ESP32 教程引脚号盲目套到 C5 板（必查原理图）  
- **不要把本学习轨写进工作日报**（含「今日完成」「明日计划」「杂项」）

---

## 8. 如何维护本交接文档

每次会话结束前（或用户说「更新交接」）：

1. 改页头 **最后更新** 日期  
2. 更新 §4 状态表（会话进度，**非日报**）  
3. 改写 §5 下一步  
4. 若有长会话结论，可另存 `notes/会话-YYYYMMDD.md`，本文只留链接  
5. **不要**为本仓新建或更新任何「日报用进度」文件  

用户一句话触发例：「更新 ESP32 交接」。

---

## 9. 关键命令速查（Windows IDF 终端）

```text
idf.py --version
idf.py set-target esp32c5
idf.py build
idf.py -p COMx flash monitor
# 退出 monitor: Ctrl+]
```

官方：https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/get-started/index.html
