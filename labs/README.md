# labs · 动手工程目录

**要用 ESP-IDF 插件编译：** 不要只打开 `ESP32_study` 文件夹。请用  
`文件 → 从文件打开工作区…` → 选仓库根的 [`../ESP32_study.code-workspace`](../ESP32_study.code-workspace)，  
再 `F1` → **`ESP-IDF: Pick a Workspace Folder`** → 选 **`L01_uart_log`**。  
否则侧栏「命令」会显示「没有可提供视图数据的已注册数据提供程序」。

在此创建实验工程（本文件之外由你生成）：

```text
L00_hello_world/
L00_skeleton/
L01_uart_log/
L02_gpio/
L03_spi_whoami/
L04_nvs_cfg/
L05_wifi_ap/
L06_wifi_sta/
L07_tcp_socket/
L08_http_min/
```

## 创建方式

### 方式 A：ESP-IDF 扩展（Cursor / VS Code 插件，推荐日常用）

前提：已装好扩展，并完成 `ESP-IDF: Select Current ESP-IDF Version`（见 `../docs/02-环境搭建/`）。

**从空白模板新建（对应命令行 `create-project`）：**

1. `F1`（或 `Ctrl+Shift+P`）→ 输入并选择 **`ESP-IDF: New Project`**
2. 按提示填写：
   - **Project Name**：如 `L01_uart_log`
   - **Directory**：选到  
     `e:\wtzn\wt_project\ESP32_study\labs`  
     （最终目录会是 `labs\L01_uart_log`）
   - **Espressif Board / Choose Template**：选空白 template（或 `sample_project`）即可
3. 用扩展打开刚生成的工程文件夹
4. 底部状态栏（或再 `F1`）依次确认：
   - **`ESP-IDF: Set Espressif Device Target`** → **`esp32c5`**
   - **`ESP-IDF: Select Port to Use`** → 你的 `COMx`
5. 点状态栏 **Build**（扳手）→ **Flash** → **Monitor**  
   等价命令：`idf.py build` / `flash` / `monitor`

**从官方示例复制（适合 L00_hello_world、WiFi 示例）：**

1. `F1` → **`ESP-IDF: Show Examples Projects`**（有的版本叫 *Show Examples*）
2. 选当前 IDF 版本 → 例如 `get-started` → `hello_world`
3. 存放路径仍选到本目录 `labs\`，工程名如 `L00_hello_world`
4. 同样设置 Target=`esp32c5`、串口，再 Build / Flash / Monitor

**插件里常用命令速查：**

| 你想做的事 | 命令面板搜 |
|------------|------------|
| 新建工程 | `ESP-IDF: New Project` |
| 打开示例 | `ESP-IDF: Show Examples Projects` |
| 选芯片 | `ESP-IDF: Set Espressif Device Target` |
| 选串口 | `ESP-IDF: Select Port to Use` |
| 配置 menuconfig | `ESP-IDF: SDK Configuration Editor`（或 `Ctrl+E G`） |
| 编译 | `ESP-IDF: Build your Project` |
| 烧录 | `ESP-IDF: Flash your Project` |
| 串口监视 | `ESP-IDF: Monitor your Device` |
| 环境自检 | `ESP-IDF: Doctor Command` |

左侧点 **Espressif** 图标也能点到上述大部分操作。

大仓工作区 / 多根插件 / `tasks.json` → **[大仓与插件.md](./大仓与插件.md)**  
日志与断点调试 → **[调试指南.md](./调试指南.md)**

### 方式 B：命令行创建工程（插件坏了或脚本化时用）

在已 `export.ps1` 激活的终端中：

```powershell
cd e:\wtzn\wt_project\ESP32_study\labs
idf.py create-project -p .\L01_uart_log L01_uart_log
cd L01_uart_log
idf.py set-target esp32c5
idf.py build
idf.py -p COMx flash monitor
```

### 方式 C：像 Keil 一样复制文件夹当新工程

可以。ESP-IDF **没有** `.uvprojx`，**整个目录就是工程**。复制后按下面清单自检，再编译。  
（AI / 同事默认只讲步骤，由你自己改文件，除非你明确说「帮我改」。）

#### 复制时带什么

| 要 | 不要（或复制后删掉） |
|----|----------------------|
| `CMakeLists.txt`、`main/`、`sdkconfig`（可选） | `build/`（体积大，且绑死旧路径） |
| `sdkconfig.defaults`（若有） | `.cache/` |
| `.gitignore` | 误装进工程的巨型 `components/Espressif/`（整套工具链） |
| 你自己的 `components/你的驱动` | |
| `.vscode/`（可带，但见步骤 3） | |

#### 复制后自检清单（按顺序做）

**步骤 1 — 复制并改文件夹名**

资源管理器复制，或 PowerShell：

```powershell
# 例：从学习仓 L01 拷到产品仓旁的 test
Copy-Item -Recurse `
  E:\wtzn\wt_project\ESP32_study\labs\L01_uart_log `
  E:\wtzn\wt_project\VB02-WIFI-5G\project\test
```

目标路径按你实际需要改（也可以拷到 `labs\L02_gpio` 等）。

**步骤 2 — 删构建缓存（有就删，必做）**

删掉新工程目录下的：

- `build\`
- `.cache\`（有的话）

```powershell
# 把路径换成你的新工程根
Remove-Item -Recurse -Force E:\wtzn\wt_project\VB02-WIFI-5G\project\test\build -ErrorAction SilentlyContinue
Remove-Item -Recurse -Force E:\wtzn\wt_project\VB02-WIFI-5G\project\test\.cache -ErrorAction SilentlyContinue
```

带着旧 `build` 硬编，容易踩路径/缓存问题。

**步骤 3 — 改拷贝残留的绝对路径**

打开新工程里的 `.vscode\settings.json`，查找例如：

```text
"clangd.arguments" → "--compile-commands-dir=...."
```

把路径改成**本工程**的 `build`，例如拷到 `project\test` 后应为：

```text
e:\\wtzn\\wt_project\\VB02-WIFI-5G\\project\\test\\build
```

不要再指向旧工程（如 `...\ESP32_study\labs\L01_uart_log\build`）。  
也可先删掉整行 `compile-commands-dir`，等本地 `idf.py build` 成功后再加。

同文件里 `idf.portWin`、`idf.currentSetup` 一般可保留（本机 COM / IDF 安装路径）。

**步骤 4 —（可选）改工程名**

打开新工程根目录 `CMakeLists.txt`，找到类似：

```cmake
project(L01_uart_log)
```

改成新名字，例如：

```cmake
project(test)
```

不改也能编译，只是 CMake 工程名仍叫旧的。

**步骤 5 —（可选）干净配置**

- 想沿用旧 menuconfig：保留 `sdkconfig`  
- 想重新配置：删 `sdkconfig`，再执行 `idf.py set-target esp32c5`

**步骤 6 — 激活 IDF 并编译**

```powershell
. "D:\51\esp32\5.5\Espressif\frameworks\esp-idf-v5.5.5\export.ps1"
cd E:\wtzn\wt_project\VB02-WIFI-5G\project\test
idf.py build
idf.py -p COM29 flash monitor
```

把 `cd` 路径和 `COMx` 换成你的。大仓终端激活说明见 [大仓与插件.md](./大仓与插件.md) 及 [`../docs/02-环境搭建/README.md`](../docs/02-环境搭建/README.md) §3。

#### 与 Keil 的差别

- 不依赖「工程文件里的绝对路径列表」；源码用 `main/CMakeLists.txt` 的 `SRCS` 登记  
- 换电脑只要本机装好同一套 IDF，拷文件夹就能编（仍建议删 `build/` 再编）  
- `.vscode` 里容易残留**本机绝对路径**，复制后务必按步骤 3 检查  

---

## Git 建议

`build/`、`.vscode` 本机绝对路径等按 IDF 默认 `.gitignore` 忽略。  
可参考 `../VB02-WIFI-5G/project/hello_world/.gitignore`。
