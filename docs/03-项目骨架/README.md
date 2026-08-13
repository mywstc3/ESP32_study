# 03 · 项目骨架（企业工程的空壳）

目标：不复制粘贴「神秘工程」，你能**手写最小可编译结构**，并看懂正式仓每一层。

对照正式工程：

```text
VB02-WIFI-5G/project/VB02-wifi-5G/
├── CMakeLists.txt          # 工程入口
├── sdkconfig / sdkconfig.defaults
├── main/
│   ├── CMakeLists.txt      # 组件注册
│   ├── softap_sta.c        # 当前示例主逻辑
│   ├── Kconfig.projbuild   # menuconfig 里「Example Configuration」
│   └── idf_component.yml   # 组件依赖（可选）
└── .vscode/ ...
```

---

## 1. 最小目录（请自己创建）

在 IDF 终端：

```powershell
cd e:\wtzn\wt_project\ESP32_study\labs
mkdir L00_skeleton\main
```

### 根目录 `L00_skeleton/CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(L00_skeleton)
```

说明：

- 必须先 `include(project.cmake)` 再 `project(...)`
- 工程名随意，但建议与目录名一致

### `main/CMakeLists.txt`

```cmake
idf_component_register(
    SRCS "app_main.c"
    INCLUDE_DIRS "."
)
```

### `main/app_main.c`

```c
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "skeleton";

void app_main(void)
{
    ESP_LOGI(TAG, "L00_skeleton running on %s", CONFIG_IDF_TARGET);
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

需要 `sdkconfig.h` 宏时加：`#include "sdkconfig.h"`。

构建：

```powershell
cd L00_skeleton
idf.py set-target esp32c5
idf.py build
idf.py -p COMx flash monitor
```

---

## 2. 三个必懂概念

### 2.1 Component（组件）

IDF 工程 = 多个组件。`main` 是默认组件。

以后传感器驱动建议独立组件，例如：

```text
components/
  iim42652/
    CMakeLists.txt
    iim42652.c
    include/iim42652.h
```

`main` 里：

```cmake
idf_component_register(
    SRCS "app_main.c"
    INCLUDE_DIRS "."
    REQUIRES iim42652 nvs_flash esp_wifi
)
```

`REQUIRES` ≈ Keil 里「把别的库加入依赖」。

### 2.2 `sdkconfig` vs `sdkconfig.defaults`

| 文件 | 作用 |
|------|------|
| `sdkconfig` | 本机当前配置（常被改，可进 git 也可不进，团队自行约定） |
| `sdkconfig.defaults` | **推荐提交**：新环境默认值（如默认开哪项 WiFi） |

改配置：

```powershell
idf.py menuconfig
```

或扩展：`ESP-IDF: SDK Configuration Editor`。

### 2.3 Kconfig.projbuild

正式仓 `main/Kconfig.projbuild` 给 menuconfig 增加「SSID/密码」等项。  
学习阶段：先硬编码字符串跑通，再改成 Kconfig，最后改成 **NVS 可改**。

---

## 3. 推荐的学习仓分层（提前对齐企业风格）

等你做完 L01 后，逐步把 `app_main.c` 拆薄：

```text
labs/Lxx_xxx/
  main/
    app_main.c          # 只做：init 顺序 + 拉起任务
    app_config.h        # 引脚、默认端口等编译期常量
  components/           # 可选，L03 以后再拆
```

正式产品建议（见 06）：

```text
main/           # 启动、组装
components/
  board/        # 引脚与板级
  sensor/       # IIM42652
  net_wifi/     # AP/STA
  net_svc/      # TCP/HTTP
  storage/      # NVS 封装
  algo_vb02/    # 振动算法
```

需求强调：**层级不要搞太深** → 上面这层已经够用，不要再套 5 层「manager/service/provider」。

---

## 4. 对照阅读作业（不改代码）

打开正式仓并回答（写到 `notes/`）：

1. 根 `CMakeLists.txt` 里 `MINIMAL_BUILD` 是干什么的？  
2. `main/CMakeLists.txt` 的 `PRIV_REQUIRES` 列了哪些组件？为什么需要它们？  
3. `softap_sta.c` 里 AP 与 STA 的 TAG、事件回调入口在哪？

参考文件：

- `../../VB02-WIFI-5G/project/VB02-wifi-5G/CMakeLists.txt`
- `../../VB02-WIFI-5G/project/VB02-wifi-5G/main/CMakeLists.txt`
- `../../VB02-WIFI-5G/project/VB02-wifi-5G/main/softap_sta.c`

---

## 出门检查

- [ ] `labs/L00_skeleton` 自己写的文件能 build/flash
- [ ] 能解释 `idf_component_register` 三个常见字段
- [ ] 会 `menuconfig` 并知道改动落在 `sdkconfig`
- [ ] 对照笔记写进 `notes/`（上面 3 个问题）

下一步 → [04-外设实验/README.md](../04-外设实验/README.md)
