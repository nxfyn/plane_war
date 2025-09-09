#include "Game.h"
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    srand(time(nullptr));  // 初始化随机数种子
    Game game;
    game.run();
    return 0;
}
#else
int main() {
    srand(time(nullptr));  // 初始化随机数种子
    Game game;
    game.run();
    return 0;
}
#endif