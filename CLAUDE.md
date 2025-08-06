# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Commands

## 重要说明
用中文交互
项目代码的注释用中文编写

### Build
```bash
./build.sh
```

### Run (Windows)
```cmd
build\\bin\\Debug\\plane_war.exe
```

## Architecture

2D shoot 'em up game built with SFML:
- `src/main.cpp`: Entry point and game loop
- `src/Game.cpp`: State management (menu, gameplay, game over)
- Entity classes: `Player`, `Enemy`, `Bullet`, `PowerUp`
- `CollisionHandler.cpp`: Manages collision detection/resolution
- Assets in `/assets` and `/picture` automatically copied to build directory