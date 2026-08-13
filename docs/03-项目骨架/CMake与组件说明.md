# CMake 与组件 · 速查卡

## 根 CMake 固定套路

```cmake
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(你的工程名)
```

可选（正式仓已用）：

```cmake
idf_build_set_property(MINIMAL_BUILD ON)
```

作用：裁剪未依赖组件，加快编译、减小体积。初学阶段若找不到头文件，可先关掉再查依赖。

## 组件注册常用字段

```cmake
idf_component_register(
    SRCS "a.c" "b.c"
    INCLUDE_DIRS "include" "."
    REQUIRES driver esp_wifi          # 对外传递的依赖
    PRIV_REQUIRES nvs_flash           # 仅本组件私有依赖
)
```

## 常用命令

| 命令 | 用途 |
|------|------|
| `idf.py set-target esp32c5` | 选定芯片（改完建议 fullclean） |
| `idf.py menuconfig` | 图形配置 |
| `idf.py build` | 编译 |
| `idf.py -p COMx flash` | 烧录 |
| `idf.py -p COMx monitor` | 串口 |
| `idf.py -p COMx flash monitor` | 烧录并监视 |
| `idf.py fullclean` | 清构建 |
| `idf.py size` | 看 Flash/RAM 占用 |

## 头文件找不到时

1. 看是否 `REQUIRES` 漏了组件  
2. `#include` 路径是否在 `INCLUDE_DIRS`  
3. Target 是否错误导致组件未编进  

## 和 GD32 工程文件心智对照

| Keil | IDF |
|------|-----|
| Groups 里加 .c | `SRCS` |
| Include Path | `INCLUDE_DIRS` |
| 链上 library | `REQUIRES` |
| Option → C/C++ Define | `menuconfig` / `compile_options` |
