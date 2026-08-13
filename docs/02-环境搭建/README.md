# 02 · 环境搭建（Windows + Cursor/VS Code）

目标：在本机得到一条**可重复**的编译烧录链路。正式仓与学习仓都用同一套工具。

官方入口：[ESP32-C5 Get Started](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/get-started/index.html)

---

## 0. 你需要准备的硬件

| 物品 | 说明 |
|------|------|
| ESP32-C5 开发板或 VB02 样机 | Target 必须选 `esp32c5` |
| USB 线（能传数据） | 仅充电线会导致「找不到串口」 |
| 若板子只有 TTL：USB-TTL | TX0↔RX，GND↔GND；**不要接 5V 乱供电** |

---

## 1. 安装 Cursor 或 VS Code

两者都用 **ESP-IDF 扩展**（Espressif）。Cursor 基于 VS Code，扩展市场同样可用。

1. 安装 [VS Code](https://code.visualstudio.com/) 或使用已有 Cursor  
2. 扩展市场搜索：`ESP-IDF` → 发布者 **Espressif Systems** → Install  

---

## 2. 用 Installation Manager 安装 ESP-IDF

1. `F1`（或 Ctrl+Shift+P）  
2. 运行：`ESP-IDF: Open ESP-IDF Installation Manager`  
3. 选择镜像（国内网络不稳可换 Espressif 镜像）  
4. 安装 **稳定版 IDF**（建议 **5.x 或 6.x 当前 stable**，与团队统一；安装后把版本号记到 `notes/`）  
5. 确认工具链、Python env、OpenOCD 一并装上  

安装结束后：

```text
F1 → ESP-IDF: Select Current ESP-IDF Version
```

选中刚装的版本。

再跑：

```text
F1 → ESP-IDF: Doctor Command
```

把报告里的 **Error** 消掉；Warning 可先记在 `notes/`。

Windows 默认工具路径常见：

- `C:\Espressif\`
- `C:\Espressif\tools\eim_idf.json`

---

## 3. 命令行方式（建议也学会）

图形按钮坏了时，命令行是救命绳。

1. 开始菜单打开 **ESP-IDF PowerShell** 或 **ESP-IDF CMD**（安装器会放快捷方式）  
2. 或在**普通 PowerShell**里先激活（路径按你本机安装改；与扩展里 `idf.currentSetup` 一致）：

```powershell
# 推荐：直接 source 对应版本的 export.ps1（本机示例为 v5.5.5）
. "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\export.ps1"

# 然后再进工程目录编译
cd e:\wtzn\wt_project\ESP32_study\labs\L01_uart_log
idf.py set-target esp32c5
idf.py build
```

**不要**在工程目录下直接跑 `Initialize-Idf.ps1` 却不设 `IDF_PATH`：  
该脚本在未设置 `IDF_PATH` 时会把**当前目录**当成 IDF 根目录，于是出现 `...\L01_uart_log\null`、Python 为 `null`、甚至去加载另一套旧版本（如 v5.4）的 `export.ps1`。

若坚持用 `Initialize-Idf.ps1`，先指定路径：

```powershell
$env:IDF_PATH = "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5"
. "D:\51\esp32\5.5\Espressif\Initialize-Idf.ps1"
```

3. 验证：

```powershell
idf.py --version
# ESP32-C5 实际工具链名以 Doctor / 官方为准，常见为 riscv32-esp-elf-gcc
riscv32-esp-elf-gcc --version
```

ESP32-C5 是 **RISC-V**，不是经典 ESP32 的 Xtensa。若提示找不到 `riscv32-esp-elf-gcc`，说明工具链未进 PATH：请用 IDF 专用终端或先执行上面的 `export.ps1`，不要用未激活的「裸」PowerShell。

日常更省事：`F1` → **ESP-IDF: Open ESP-IDF Terminal**，或直接用扩展 **Build**（前提：工作区打开的是 **lab 工程根**，不是整个 `e:\wtzn`）。

### 大仓 `e:\wtzn` 打开时：固定用命令行

工作区根若是大仓，插件 Build 常不可用，在已激活终端里：

```powershell
. "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\export.ps1"
cd e:\wtzn\wt_project\ESP32_study\labs\L01_uart_log   # 换成当前 lab
idf.py set-target esp32c5    # 仅首次需要
idf.py build
idf.py -p COMx flash monitor
```

更完整的说明与对照表见 [`../../labs/大仓与插件.md`](../../labs/大仓与插件.md)。

---

## 4. 第一次验通：官方 hello_world

### 方式 A：扩展创建

1. `F1` → `ESP-IDF: Show Examples Projects`  
2. 选当前 IDF → `get-started` → `hello_world`  
3. 选存放路径：建议  
   `e:\wtzn\wt_project\ESP32_study\labs\L00_hello_world`  
4. 打开工程后：  
   - Set Espressif Device Target → **esp32c5**  
   - Select Port → 选你的 COMx  
5. Build → Flash → Monitor  

### 方式 B：命令行（与正式仓一致）

```powershell
cd e:\wtzn\wt_project\ESP32_study\labs
# 若已有 IDF examples，可拷贝；或：
idf.py create-project -p .\L00_hello_world hello_world
cd L00_hello_world
idf.py set-target esp32c5
idf.py build
idf.py -p COMx flash monitor
```

退出监视器：`Ctrl + ]`

### 也可用正式仓里已有样例

仓库里已有：`../../VB02-WIFI-5G/project/hello_world`  
在 IDF 终端里进入该目录，同样 `set-target` / `build` / `flash monitor`。  
**学习阶段优先在 `ESP32_study/labs` 自己建一份**，避免误改产品仓。

---

## 5. 串口常见问题（先看这里）

| 现象 | 排查 |
|------|------|
| 设备管理器无 COM | 换线；装 CP210x / CH340 / 板载 USB 驱动 |
| 权限 / 占用 | 关掉其它串口助手；杀毒拦截 |
| 烧录失败 stub | 按住 BOOT 再点 Flash；检查波特率；换 USB 口 |
| Monitor 乱码 | 波特率应为 115200（默认）；确认 Target 是 C5 |
| 扩展找不到 IDF | 再跑 Select Current ESP-IDF Version；检查 `idf.eimIdfJsonPath` |

---

## 6. 与 Keil 习惯的心理建设

- 没有「工程文件双击即开」的唯一入口；**目录 + CMakeLists** 就是工程  
- 第一次 `build` 会很慢（编整个 IDF 组件），之后增量很快  
- `sdkconfig` 是生成物+配置；团队常用 `sdkconfig.defaults` 固化默认项  
- 改 Target 后通常要清构建：`idf.py fullclean` 再 `set-target`

---

## 出门检查

做完后打开 [检查清单.md](./检查清单.md) 逐项打勾。

下一步 → [03-项目骨架/README.md](../03-项目骨架/README.md)
