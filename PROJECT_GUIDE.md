# 飞机大战游戏项目学习指南

## 项目概述

这是一个使用C++和SFML库开发的2D射击游戏。玩家控制一架飞机，通过射击敌人来获得分数，同时避免被敌人的子弹击中。

## 项目结构

```
plane_war/
├── assets/                 # 游戏资源文件（图片、音效等）
├── src/                    # 源代码目录
├── dependencies/           # 依赖库（SFML）
├── build/                  # 构建目录
├── CMakeLists.txt          # CMake构建配置文件
├── Makefile               # Make构建文件
├── bar.bat                # Windows构建脚本
├── build_and_run.bat      # Windows构建和运行脚本
└── README.md              # 项目说明文件
```

## 核心源文件说明

### 1. 主要游戏类

#### `src/main.cpp`
- 程序入口点
- 初始化游戏窗口和游戏对象
- 包含主游戏循环

#### `src/Game.h` 和 `src/Game.cpp`
- 游戏核心逻辑类
- 管理游戏状态（菜单、游戏中、游戏结束等）
- 处理游戏更新和渲染

#### `src/Player.h` 和 `src/Player.cpp`
- 玩家飞机类
- 处理玩家输入
- 管理玩家飞机的位置、状态和子弹

#### `src/Enemy.h` 和 `src/Enemy.cpp`
- 敌人类
- 管理敌人的生成、移动和行为
- 不同类型的敌人有不同的行为模式

#### `src/Bullet.h` 和 `src/Bullet.cpp`
- 子弹类
- 处理子弹的移动和渲染

#### `src/Explosion.h` 和 `src/Explosion.cpp`
- 爆炸效果类
- 处理敌人被击中时的爆炸效果

#### `src/PowerUp.h` 和 `src/PowerUp.cpp`
- 道具类
- 管理各种道具（如辅助机、护盾等）的生成和效果

#### `src/SupportPlane.h` 和 `src/SupportPlane.cpp`
- 辅助飞机类
- 玩家获得辅助机后跟随玩家飞机并自动射击

#### `src/Menu.h` 和 `src/Menu.cpp`
- 菜单系统类
- 处理主菜单和飞机选择界面

#### `src/CollisionHandler.h` 和 `src/CollisionHandler.cpp`
- 碰撞检测类
- 处理游戏中所有对象之间的碰撞检测

#### `src/ResourceManager.h`
- 资源管理类
- 管理游戏中的纹理、字体等资源的加载和缓存

#### `src/SoundManager.h` 和 `src/SoundManager.cpp`
- 声音管理类
- 管理游戏中的音效和背景音乐

#### `src/Particle.h` 和 `src/Particle.cpp`
- 粒子系统类
- 处理游戏中的粒子效果

## 游戏机制

### 1. 玩家控制
- 使用方向键或WASD控制飞机移动
- 空格键射击
- ESC键暂停游戏

### 2. 敌人类型
- 普通敌人：直线移动，血量较少
- 精英敌人：更强的火力和血量
- Boss敌人：强大的敌人，有特殊攻击模式

### 3. 道具系统
- 辅助机：跟随玩家并自动射击
- 护盾：提供额外保护
- 武器升级：增强玩家火力

### 4. 得分系统
- 击毁敌人获得分数
- 收集道具获得分数
- 生存时间越长得分越高

## 编译和运行

### Windows系统
1. 使用`build_and_run.bat`脚本自动编译和运行
2. 或者使用Visual Studio打开`PlaneWar.sln`解决方案文件

### Linux系统
1. 运行`./build.sh`编译项目
2. 运行`./run_game.sh`启动游戏

## 代码特点

1. 面向对象设计：每个游戏对象都是一个独立的类
2. 状态管理：使用状态模式管理游戏的不同状态
3. 资源管理：使用单例模式管理游戏资源
4. 碰撞检测：实现了高效的碰撞检测算法
5. 粒子系统：提供视觉效果增强游戏体验

## 学习建议

1. 从`main.cpp`开始，理解程序的入口和主循环
2. 学习`Game`类，理解游戏状态管理
3. 研究`Player`类，理解玩家控制和游戏交互
4. 查看`Enemy`类，理解AI行为和敌人类型
5. 学习`CollisionHandler`，理解碰撞检测原理
6. 探索`ResourceManager`，理解资源管理机制

## 扩展建议

1. 添加新的敌人类型和行为模式
2. 实现更多种类的道具和武器
3. 添加关卡系统和故事模式
4. 实现网络多人游戏功能
5. 添加成就系统和排行榜
6. 优化图形效果和音效