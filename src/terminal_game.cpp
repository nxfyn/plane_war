#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

const int WIDTH = 40;
const int HEIGHT = 20;

struct Position {
    int x, y;
};

class Game {
private:
    Position player;
    std::vector<Position> enemies;
    std::vector<Position> bullets;
    int score = 0;
    int lives = 3;
    char screen[HEIGHT][WIDTH];
    
public:
    Game() {
        player = {WIDTH/2, HEIGHT-2};
        srand(time(NULL));
    }
    
    void clearScreen() {
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                screen[i][j] = ' ';
            }
        }
    }
    
    void draw() {
        clearScreen();
        
        // Draw player
        if (player.y >= 0 && player.y < HEIGHT && player.x >= 0 && player.x < WIDTH) {
            screen[player.y][player.x] = 'A';
        }
        
        // Draw enemies
        for (auto& enemy : enemies) {
            if (enemy.y >= 0 && enemy.y < HEIGHT && enemy.x >= 0 && enemy.x < WIDTH) {
                screen[enemy.y][enemy.x] = 'V';
            }
        }
        
        // Draw bullets
        for (auto& bullet : bullets) {
            if (bullet.y >= 0 && bullet.y < HEIGHT && bullet.x >= 0 && bullet.x < WIDTH) {
                screen[bullet.y][bullet.x] = '|';
            }
        }
        
        // Display
        system("clear");
        std::cout << "Score: " << score << "  Lives: " << lives << "\n";
        std::cout << "+";
        for (int i = 0; i < WIDTH; i++) std::cout << "-";
        std::cout << "+\n";
        
        for (int i = 0; i < HEIGHT; i++) {
            std::cout << "|";
            for (int j = 0; j < WIDTH; j++) {
                std::cout << screen[i][j];
            }
            std::cout << "|\n";
        }
        
        std::cout << "+";
        for (int i = 0; i < WIDTH; i++) std::cout << "-";
        std::cout << "+\n";
        std::cout << "Controls: A/D to move, SPACE to shoot, Q to quit\n";
    }
    
    void update() {
        // Move bullets
        for (auto& bullet : bullets) {
            bullet.y--;
        }
        
        // Move enemies
        for (auto& enemy : enemies) {
            enemy.y++;
        }
        
        // Spawn enemies
        if (rand() % 10 == 0) {
            enemies.push_back({rand() % WIDTH, 0});
        }
        
        // Check collisions
        for (int i = bullets.size() - 1; i >= 0; i--) {
            for (int j = enemies.size() - 1; j >= 0; j--) {
                if (bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                    bullets.erase(bullets.begin() + i);
                    enemies.erase(enemies.begin() + j);
                    score += 10;
                    break;
                }
            }
        }
        
        // Check player collision
        for (auto& enemy : enemies) {
            if (enemy.x == player.x && enemy.y == player.y) {
                lives--;
                enemy.y = HEIGHT + 1; // Remove enemy
            }
        }
        
        // Remove off-screen objects
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
            [](Position& b) { return b.y < 0; }), bullets.end());
        enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
            [](Position& e) { return e.y >= HEIGHT; }), enemies.end());
    }
    
    void movePlayer(int dx) {
        player.x += dx;
        if (player.x < 0) player.x = 0;
        if (player.x >= WIDTH) player.x = WIDTH - 1;
    }
    
    void shoot() {
        bullets.push_back({player.x, player.y - 1});
    }
    
    bool isGameOver() {
        return lives <= 0;
    }
};

// Non-blocking keyboard input
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

int main() {
    Game game;
    
    std::cout << "PLANE WAR - Terminal Edition\n";
    std::cout << "Press any key to start...\n";
    getchar();
    
    while (!game.isGameOver()) {
        game.draw();
        game.update();
        
        if (kbhit()) {
            char key = getchar();
            switch(key) {
                case 'a':
                case 'A':
                    game.movePlayer(-1);
                    break;
                case 'd':
                case 'D':
                    game.movePlayer(1);
                    break;
                case ' ':
                    game.shoot();
                    break;
                case 'q':
                case 'Q':
                    std::cout << "Thanks for playing!\n";
                    return 0;
            }
        }
        
        usleep(100000); // 100ms delay
    }
    
    std::cout << "GAME OVER! Final Score: " << game.score << "\n";
    return 0;
}