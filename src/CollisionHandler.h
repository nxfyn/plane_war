#pragma once
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Explosion.h"
#include "PowerUp.h"
#include "Particle.h"
#include "SupportPlane.h"

// 前向声明Game类
class Game;

class CollisionHandler {
public:
    CollisionHandler(ParticleSystem& particleSystemRef, Game& gameRef) : particleSystem(particleSystemRef), game(gameRef) {}

    bool handleAllCollisions(
        std::vector<Bullet>& playerBullets,
        std::vector<Bullet>& enemyBullets,
        std::vector<Enemy>& enemies,
        std::unique_ptr<Player>& player,
        std::vector<Explosion>& explosions,
        std::vector<PowerUp>& powerUps,
        int& score,
        std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
    );

private:
    ParticleSystem& particleSystem;  // 引用Game类中的粒子系统
    Game& game;  // 引用Game类

    void handlePlayerBulletCollisions(
        std::vector<Bullet>& playerBullets,
        std::vector<Enemy>& enemies,
        std::vector<Explosion>& explosions,
        int& score,
        std::vector<PowerUp>& powerUps
    );

    void handleMissileCollisions(
        std::vector<Bullet>& playerBullets,
        std::vector<Bullet>& enemyBullets,
        std::vector<Explosion>& explosions,
        int& score
    );

    void handleEnemyBulletCollisions(
        std::vector<Bullet>& enemyBullets,
        std::unique_ptr<Player>& player,
        std::vector<Explosion>& explosions,
        std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
    );

    void handlePlayerEnemyCollisions(
        std::vector<Enemy>& enemies,
        std::unique_ptr<Player>& player,
        std::vector<Explosion>& explosions
    );

    void handlePowerUpCollisions(
        std::vector<PowerUp>& powerUps,
        std::unique_ptr<Player>& player,
        std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
    );

};