#include "CollisionHandler.h"
#include "SoundManager.h"
#include "SupportPlane.h"
#include <iostream>
#include <random>

// 构造函数实现将在头文件中内联定义
// CollisionHandler::CollisionHandler(ParticleSystem& particleSystemRef) : particleSystem(particleSystemRef) {
// }

// 文件结束，删除所有冗余代码

bool CollisionHandler::handleAllCollisions(
    std::vector<Bullet>& playerBullets,
    std::vector<Bullet>& enemyBullets,
    std::vector<Enemy>& enemies,
    std::unique_ptr<Player>& player,
    std::vector<Explosion>& explosions,
    std::vector<PowerUp>& powerUps,
    int& score,
    std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
) {
    bool gameOver = false;

    handlePlayerBulletCollisions(playerBullets, enemies, explosions, score, powerUps);
    handleMissileCollisions(playerBullets, enemyBullets, explosions, score);
    handleEnemyBulletCollisions(enemyBullets, player, explosions, supportPlanes);
    handlePlayerEnemyCollisions(enemies, player, explosions);
    handlePowerUpCollisions(powerUps, player, supportPlanes);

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

                    // 20%概率生成道具
                    int randomChance = rand() % 100;
                    if (randomChance < 20) {
                        // 只生成辅助机道具
                        PowerUp::Type powerUpType = PowerUp::SUPPORT_PLANE;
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
    std::vector<Explosion>& explosions,
    std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
) {
    if (!player || !player->isAlive()) {
        return;
    }

    // 检查僚机碰撞
    for (auto& support : supportPlanes) {
        if (!support || !support->isAlive()) continue;
        for (auto& bullet : enemyBullets) {
            if (!bullet.isHit() && bullet.getBounds().intersects(support->getBounds())) {
                bullet.markHit();
                support->takeDamage();
                if (!support->isAlive()) {
                    explosions.emplace_back(support->getPosition().x, support->getPosition().y, 0.5f);
                    this->particleSystem.addExplosion(support->getPosition());
                    SoundManager::getInstance().playSound("explosion");
                }
            }
        }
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
            }
        }
    }
}

void CollisionHandler::handlePlayerEnemyCollisions(
    std::vector<Enemy>& enemies,
    std::unique_ptr<Player>& player,
    std::vector<Explosion>& explosions
) {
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
            }
        }
    }
}

void CollisionHandler::handlePowerUpCollisions(
    std::vector<PowerUp>& powerUps,
    std::unique_ptr<Player>& player,
    std::vector<std::unique_ptr<SupportPlane>>& supportPlanes
) {
    if (!player || !player->isAlive()) {
        return;
    }

    // 使用erase-remove_if模式移除已拾取的道具
    powerUps.erase(
        std::remove_if(powerUps.begin(), powerUps.end(),
            [&player, &supportPlanes](PowerUp& powerUp) {
                if (powerUp.getBounds().intersects(player->getBounds())) {
                    // 播放道具拾取音效
                    SoundManager::getInstance().playSound("powerup");
                    std::cout << "拾取道具类型: " << powerUp.getType() << std::endl;

                    // 根据道具类型执行不同效果
                    switch(powerUp.getType()) {
                        case PowerUp::SUPPORT_PLANE: {
                            // 生成辅助机效果
                            std::cout << "获得辅助机!" << std::endl;
                            // 在玩家两侧生成辅助机
                            float playerX = player->getPosition().x;
                            float playerY = player->getPosition().y;
                            
                            // 检查左侧是否已有辅助机
                            bool hasLeftSupport = false;
                            bool hasRightSupport = false;
                            for (const auto& support : supportPlanes) {
                                if (support->isAlive()) {
                                    if (support->getBounds().left < playerX) {
                                        hasLeftSupport = true;
                                    } else {
                                        hasRightSupport = true;
                                    }
                                }
                            }
                            
                            // 如果左侧没有辅助机，生成左侧辅助机
                            if (!hasLeftSupport) {
                                supportPlanes.push_back(std::make_unique<SupportPlane>(playerX - 60, playerY - 20, SupportPlane::Type::LEFT));
                                std::cout << "生成左侧辅助机" << std::endl;
                            }
                            
                            // 如果右侧没有辅助机，生成右侧辅助机
                            if (!hasRightSupport) {
                                supportPlanes.push_back(std::make_unique<SupportPlane>(playerX + 60, playerY - 20, SupportPlane::Type::RIGHT));
                                std::cout << "生成右侧辅助机" << std::endl;
                            }
                            break;
                        }
                            break;
                    }

                    // 返回true表示需要移除该道具
                    return true;
                }
                // 不需要移除
                return false;
            }
        ),
        powerUps.end());

        // 道具效果处理完毕，已通过erase-remove_if移除拾取的道具
}