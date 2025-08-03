# Windows 开发环境配置指南

本指南将帮助你在 Windows 上配置飞机大战游戏的开发环境。

## 方法一：使用 Visual Studio（推荐）

### 1. 安装必需软件
1. **Visual Studio 2022**（社区版免费）
   - 下载地址：https://visualstudio.microsoft.com/
   - 安装时选择"使用 C++ 的桌面开发"工作负载

2. **CMake**
   - 下载地址：https://cmake.org/download/
   - 安装时选择"Add CMake to the system PATH"

3. **Git**（可选，用于版本控制）
   - 下载地址：https://git-scm.com/download/win

### 2. 安装 SFML
1. 下载 SFML 2.6.1：https://www.sfml-dev.org/download/sfml/2.6.1/
   - 选择对应 Visual Studio 版本的预编译包（如 Visual C++ 17 (2022) - 64-bit）
   
2. 解压到项目目录下的 `dependencies` 文件夹：
   ```
   plane_war/
   ├── dependencies/
   │   └── SFML-2.6.1/
   │       ├── bin/
   │       ├── include/
   │       └── lib/
   ```

### 3. 构建项目
1. 双击运行 `build_windows.bat`
2. 或手动执行：
   ```cmd
   mkdir build
   cd build
   cmake -G "Visual Studio 17 2022" -A x64 ..
   cmake --build . --config Release
   ```

### 4. 运行游戏
- 可执行文件位于：`build\bin\Release\plane_war.exe`
- 确保 assets 文件夹被正确复制到可执行文件所在目录

## 方法二：使用 MinGW

### 1. 安装 MinGW-w64
1. 下载 MSYS2：https://www.msys2.org/
2. 安装后，在 MSYS2 终端运行：
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S mingw-w64-x86_64-cmake
   pacman -S mingw-w64-x86_64-make
   pacman -S mingw-w64-x86_64-sfml
   ```

### 2. 构建项目
1. 双击运行 `build_windows_mingw.bat`
2. 或在 MSYS2 MinGW64 终端中：
   ```bash
   mkdir build-mingw
   cd build-mingw
   cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
   mingw32-make -j4
   ```

## 方法三：使用 vcpkg（高级）

### 1. 安装 vcpkg
```cmd
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
```

### 2. 安装 SFML
```cmd
.\vcpkg install sfml:x64-windows
```

### 3. 构建项目
```cmd
mkdir build
cd build
cmake -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]\scripts\buildsystems\vcpkg.cmake ..
cmake --build . --config Release
```

## 常见问题解决

### 1. 找不到 SFML
- 确保 SFML 路径正确设置在 CMakeLists.txt 中
- 可以手动设置 SFML_DIR 环境变量

### 2. DLL 缺失错误
- 确保 SFML 的 DLL 文件被复制到可执行文件目录
- 或将 SFML/bin 目录添加到系统 PATH

### 3. 中文路径问题
- 避免在包含中文的目录路径下构建项目
- 使用英文路径避免编码问题

### 4. 资源加载失败
- 确保 assets 和 picture 文件夹在可执行文件的同一目录
- 检查文件路径分隔符（使用正斜杠 `/` 而不是反斜杠 `\`）

## Visual Studio 调试技巧

1. **设置工作目录**
   - 右键项目 → 属性 → 调试
   - 工作目录设置为 `$(TargetDir)`

2. **查看控制台输出**
   - 属性 → 链接器 → 系统 → 子系统：控制台(/SUBSYSTEM:CONSOLE)

3. **断点调试**
   - F9 设置断点
   - F5 开始调试
   - F10 单步执行

## 性能优化建议

1. 使用 Release 配置进行最终构建
2. 启用编译器优化选项（已在 CMakeLists.txt 中配置）
3. 使用静态链接减少 DLL 依赖（设置 SFML_STATIC_LIBRARIES=TRUE）