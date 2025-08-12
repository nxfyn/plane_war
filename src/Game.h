#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Explosion.h"
#include "GameState.h"
#include "Menu.h"
#include "Particle.h"
#include "PowerUp.h"
#include "CollisionHandler.h"
#include "SupportPlane.h"

// 道具效果枚举
enum class PowerUpEffect {
    NONE = 0,
    FIRE_RATE_BOOST = 1,        // 射速翻倍
    MISSILE_BURST = 2,          // 发射跟踪导弹
    BULLET_SPREAD = 3,          // 子弹排数翻倍
    DIAGONAL_FIRE = 4,          // 斜方向射击
    PENDING_MISSILE_BURST = 5   // 待处理的导弹爆发效果
};

// 道具效果状态结构体
struct PowerUpEffectState {
    PowerUpEffect effect;
    float duration;             // 剩余持续时间
    float maxDuration;          // 最大持续时间
};

class Game {
public:
    Game();
    void run();

    // 道具效果管理函数
    void updatePowerUpEffects(float deltaTime);
    void applyPowerUpEffect(PowerUpEffect effect);
    bool isEffectActive(PowerUpEffect effect) const;
    float getFireRateMultiplier() const;
    bool shouldFireSpread() const;
    bool shouldFireDiagonal() const;
    void fireMissileBurst();
    
    // 导弹发射队列
    struct MissileLaunch {
        float delay;
    };
    std::vector<MissileLaunch> missileLaunchQueue;
    void updateMissileLaunchQueue(float deltaTime);
    void fireSingleMissile(const sf::Vector2f& position);
    
private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void handleCollisions();
    void startNewGame(PlaneType selectedPlane);
    
    sf::RenderWindow window;
    sf::Clock clock;
    
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<SupportPlane>> supportPlanes;
    std::vector<Enemy> enemies;
    std::vector<Bullet> playerBullets;
    std::vector<Bullet> enemyBullets;
    std::vector<Explosion> explosions;
    ParticleSystem particleSystem;
    std::vector<PowerUp> powerUps;
    CollisionHandler collisionHandler;
    
    // 道具效果管理
    std::vector<PowerUpEffectState> activeEffects;
    
    float enemySpawnTimer = 0.0f;
    float waveTimer = 0.0f;
    int currentWave = 0;
    int enemiesInWave = 0;
    float spawnInterval = 1.0f;
    int score = 0;
    float enemyHealthMultiplier = 1.0f;
    
    sf::Font font;
    sf::Text scoreText;
    sf::Text fpsText;
    sf::Text waveText;
    bool fontLoaded = false;
    
    void drawWaveProgress(sf::RenderWindow& window);
    
    sf::Sprite backgroundSprite;
    float backgroundY = 0.0f;
    
    GameState currentState = GameState::MENU;
    std::unique_ptr<Menu> menu;
};