#pragma once

enum class GameState {
    MENU,
    PLANE_SELECT,
    PLAYING,
    GAME_OVER
};

enum class PlaneType {
    HEAVY_INTERCEPTOR, // 重型拦截机
    INTERCEPTOR        // 拦截机
};