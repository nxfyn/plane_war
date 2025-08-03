#include "Game.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(nullptr));  // 初始化随机数种子
    Game game;
    game.run();
    return 0;
}