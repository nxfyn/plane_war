# 飞机大战 - Windows 快速开始

## 快速开始（使用预编译的 SFML）

1. **下载 SFML**
   - 从 https://www.sfml-dev.org/download/sfml/2.6.1/ 下载对应你的编译器的版本
   - 解压到 `dependencies/SFML-2.6.1/` 目录

2. **构建游戏**
   - 双击运行 `build_windows.bat`（Visual Studio）
   - 或运行 `build_windows_mingw.bat`（MinGW）

3. **运行游戏**
   - 双击运行 `run_windows.bat`
   - 或直接运行 `build/bin/Release/plane_war.exe`

## 开发环境

- **推荐 IDE**: Visual Studio 2022 Community（免费）
- **生成解决方案**: 运行 `generate_vs_solution.bat`
- **详细说明**: 查看 `WINDOWS_SETUP.md`

## 项目结构
```
plane_war/
├── src/              # 源代码
├── assets/           # 游戏资源（图片、声音等）
├── build/            # 构建输出目录（自动生成）
├── dependencies/     # 第三方库（SFML）
└── *.bat            # Windows 脚本文件
```

## 故障排除

### 缺少 DLL 错误
- 确保 SFML 的 bin 目录下的 DLL 文件被复制到 exe 所在目录
- 或将 SFML/bin 添加到系统 PATH 环境变量

### 找不到资源文件
- 确保 assets 文件夹在 exe 文件的同一目录
- 检查工作目录是否正确（在 IDE 中调试时）

### 编译错误
- 确保使用 C++17 或更高版本
- 检查 SFML 版本是否与编译器匹配