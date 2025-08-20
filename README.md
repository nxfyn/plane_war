# 飞机大战游戏 (Plane War)

一个使用C++和SFML库开发的2D射击游戏。

## 项目简介

这是一个经典的飞机射击游戏，玩家控制一架飞机，通过射击敌人来获得分数，同时避免被敌人的子弹击中。游戏中包含多种敌人类型、道具系统和辅助机功能。

## 功能特点

- 多种敌人类型和行为模式
- 道具系统（辅助机、护盾等）
- 粒子效果和爆炸动画
- 音效和背景音乐
- 分数和生存时间统计
- 多种飞机类型选择

## 系统要求

### Windows
- Windows 7或更高版本
- Visual Studio 2019或更高版本（可选，用于开发）
- CMake 3.10或更高版本

### Linux
- 支持C++17的GCC或Clang编译器
- CMake 3.10或更高版本
- SFML 2.5或更高版本

## 构建和运行

### Windows

#### 方法1：使用构建脚本（推荐）
```cmd
build_and_run.bat
```

#### 方法2：使用Visual Studio
1. 打开`PlaneWar.sln`解决方案文件
2. 选择"Release"配置
3. 构建并运行项目

#### 方法3：使用CMake命令行
```cmd
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Linux

#### 安装依赖
```bash
./install_dependencies.sh
```

#### 构建项目
```bash
./build.sh
```

#### 运行游戏
```bash
./run_game.sh
```

## 游戏控制

- 方向键或WASD：移动飞机
- 空格键：射击
- ESC键：暂停游戏

## 项目结构

请查看[PROJECT_GUIDE.md](PROJECT_GUIDE.md)了解详细的项目结构和代码说明。

## 学习资源

- [SFML官方文档](https://www.sfml-dev.org/documentation.php)
- [C++参考](https://zh.cppreference.com/)