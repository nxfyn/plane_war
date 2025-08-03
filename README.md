# 雷霆战机游戏

## 安装依赖

### Ubuntu/Debian:
```bash
sudo apt-get install libsfml-dev g++ make
```

### Arch Linux:
```bash
sudo pacman -S sfml gcc make
```

## 编译和运行
```bash
make
make run
```

## 游戏控制
- 鼠标控制飞机移动
- 自动射击
- 躲避敌机和子弹

## 项目结构
- `src/Game.*` - 游戏主循环和管理
- `src/Player.*` - 玩家飞机类
- `src/Enemy.*` - 敌机类
- `src/Bullet.*` - 子弹类
- `assets/` - 游戏资源（图片、音效）