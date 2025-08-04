#include "CollisionHandler.h"
#include "SoundManager.h"
#include <iostream>
#include <random>

// 构造函数实现将在头文件中内联定义
// CollisionHandler::CollisionHandler(ParticleSystem& particleSystemRef) : particleSystem(particleSystemRef) {
// }

bool CollisionHandler::handleAllCollisions(
    std::vector<Bullet>& playerBullets,
    std::vector<Bullet>& enemyBullets,
    std::vector<Enemy>& enemies,
    std::unique_ptr<Player>& player,
    std::vector<Explosion>& explosions,
    std::vector<PowerUp>& powerUps,
    int& score
) {
    bool gameOver = false;

    handlePlayerBulletCollisions(playerBullets, enemies, explosions, score, powerUps);
    handleMissileCollisions(playerBullets, enemyBullets, explosions, score);
    handleEnemyBulletCollisions(enemyBullets, player, explosions);
    handlePlayerEnemyCollisions(enemies, player, explosions);
    handlePowerUpCollisions(powerUps, player);

    // 检查玩家是否存活
    if (player && !player->isAlive()) {
        gameOver = true;
    }

    return gameOver;
}

void CollisionHandler::handlePlayerBulletCollisions(
    std::vector<Bullet>& playerBullets,
    std::vector<Enemy>& enemies,
    std::vector<Explosion>& explosions,
    int& score,
    std::vector<PowerUp>& powerUps
) {
    for (auto& bullet : playerBullets) {
        for (auto& enemy : enemies) {
            if (!bullet.isHit() && !enemy.isDead() && 
                bullet.getBounds().intersects(enemy.getBounds())) {
                bullet.markHit();
                enemy.takeDamage(bullet.getDamage());
                if (enemy.isDead()) {
                    score += enemy.getScore();
                    explosions.emplace_back(enemy.getPosition().x, enemy.getPosition().y, 0.8f);
                    this->particleSystem.addExplosion(enemy.getPosition());  // 添加爆炸粒子
                    SoundManager::getInstance().playSound("explosion");

                    // 15%概率生成道具
                    int randomChance = rand() % 100;
                    if (randomChance < 15) {
                        // 随机选择道具类型
                        PowerUp::Type powerUpType = static_cast<PowerUp::Type>(rand() % 5);
                        powerUps.emplace_back(enemy.getPosition().x, enemy.getPosition().y, powerUpType);
                        std::cout << "生成道具类型: " << powerUpType << std::endl;
                    }
                }
            }
        }
    }
}

void CollisionHandler::handleMissileCollisions(
    std::vector<Bullet>& playerBullets,
    std::vector<Bullet>& enemyBullets,
    std::vector<Explosion>& explosions,
    int& score
) {
    for (auto& bullet : playerBullets) {
        for (auto& missile : enemyBullets) {
            if (missile.isMissile() && !bullet.isHit() && !missile.isHit() &&
                bullet.getBounds().intersects(missile.getBounds())) {
                bullet.markHit();
                missile.markHit();
                explosions.emplace_back(missile.getBounds().left, missile.getBounds().top, 0.3f);
                this->particleSystem.addExplosion(sf::Vector2f(missile.getBounds().left, missile.getBounds().top), 10);
                score += 5; // 打爆导弹得分5分
            }
        }
    }
}

void CollisionHandler::handleEnemyBulletCollisions(
    std::vector<Bullet>& enemyBullets,
    std::unique_ptr<Player>& player,
    std::vector<Explosion>& explosions
) {
    bool gameOver = false;
    if (!player || !player->isAlive()) {
        return;
    }

    for (auto& bullet : enemyBullets) {
        if (!bullet.isHit() && bullet.getBounds().intersects(player->getBounds())) {
            bullet.markHit();
            player->takeDamage();
            SoundManager::getInstance().playSound("hit");

            // 检查玩家是否死亡
            if (!player->isAlive()) {
                // 在玩家位置创建大爆炸
                explosions.emplace_back(player->getPosition().x, player->getPosition().y, 1.5f);
                this->particleSystem.addExplosion(player->getPosition());  // 添加爆炸粒子
                SoundManager::getInstance().playSound("explosion");
                gameOver = true;
            }
        }
    }
}

void CollisionHandler::handlePlayerEnemyCollisions(
    std::vector<Enemy>& enemies,
    std::unique_ptr<Player>& player,
    std::vector<Explosion>& explosions
) {
    bool gameOver = false;
    if (!player || !player->isAlive()) {
        return;
    }

    for (auto& enemy : enemies) {
        if (enemy.getBounds().intersects(player->getBounds())) {
            player->takeDamage();
            enemy.takeDamage();
            if (enemy.isDead()) {
                explosions.emplace_back(enemy.getPosition().x, enemy.getPosition().y, 0.8f);
                SoundManager::getInstance().playSound("explosion");
            }

            // 检查玩家是否死亡
            if (!player->isAlive()) {
                // 在玩家位置创建大爆炸
                explosions.emplace_back(player->getPosition().x, player->getPosition().y, 1.5f);
                this->particleSystem.addExplosion(player->getPosition());  // 添加爆炸粒子
                SoundManager::getInstance().playSound("explosion");
                gameOver = true;
            }
        }
    }
}

void CollisionHandler::handlePowerUpCollisions(
    std::vector<PowerUp>& powerUps,
    std::unique_ptr<Player>& player
) {
    if (!player || !player->isAlive()) {
        return;
    }

    for (auto& powerUp : powerUps) {
        if (powerUp.getBounds().intersects(player->getBounds())) {
            // 播放道具拾取音效
            SoundManager::getInstance().playSound("powerup");
            std::cout << "拾取道具类型: " << powerUp.getType() << std::endl;

            // 标记道具为已拾取（通过移动到屏幕外）
            powerUp = PowerUp(-100, -100, powerUp.getType());

            // 这里只是基础框架，具体效果将在后续实现
            // 根据道具类型执行不同效果
            switch(powerUp.getType()) {
                case PowerUp::HEALTH:
                    // 增加生命值效果
                    break;
                case PowerUp::DAMAGE:
                    // 增加伤害效果
                    break;
                case PowerUp::FIRE_RATE:
                    // 增加射速效果
                    break;
                case PowerUp::SHIELD:
                    // 获得护盾效果
                    break;
                case PowerUp::MULTI_SHOT:
                    // 多重射击效果
                    break;
            }
        }
    }
}