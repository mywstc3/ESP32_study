# Git 协作

依据正式仓 `CONTRIBUTING.md`：

## 分支

| 分支 | 用途 |
|------|------|
| `main` | 稳定文档与发布固件 |
| `feature/*` | 功能开发，如 `feature/wifi-ap-station` |
| `docs/*` | 纯文档 |

不直接向 `main` 推未 Review 的固件（按团队执行 PR）。

## Commit 前缀

- `feat:` 新功能  
- `fix:` 缺陷  
- `docs:` 文档  
- `chore:` 构建/工具  

例：`feat: add NVS connection config load/save`

## 学习仓建议

`ESP32_study` 若单独 git：

- 笔记与 `labs` 可同仓  
- **不要把** `build/` `sdkconfig` 敏感本机路径强行污染正式仓  
- 正式合入时只挑「组件源码 + CMake」，不整目录糊过去  

## 合入前自检

- [ ] `idf.py build` 通过，Target=esp32c5  
- [ ] 无密钥/密码写死在源码（演示 SSID 也要可配置）  
- [ ] 变更说明可写进正式仓 `CHANGELOG.md`  
- [ ] 需求相关项能在验收清单找到对应勾选
