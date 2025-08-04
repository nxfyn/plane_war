#include "Bullet.h"
#include "ResourceManager.h"
#include "Player.h"
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Bullet::Bullet(float x, float y, float speedY, bool isPlayerBullet) 
    : speedY(speedY), playerBullet(isPlayerBullet), bulletType("") {
    
    // 使用资源管理器加载子弹图片
    auto& rm = ResourceManager::getInstance();
    
    if (playerBullet) {
        // 玩家子弹 - 默认使用M.png，后面可以通过setBulletType更改
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/M.png"));
    } else {
        // 敌人子弹
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
    }
    sprite.setPosition(x, y);
    
    // 根据图片大小设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 缩放子弹
    float scale = playerBullet ? 2.0f : 1.5f;
    sprite.setScale(scale, scale);
}

void Bullet::update(float deltaTime) {
    if (lifetime > 0) {
        lifetime -= deltaTime;
    }
    
    if (isMissile() && target) {
        updateMissile(deltaTime, target->getPosition());
    } else {
        sprite.move(0, speedY * deltaTime);
    }
}

void Bullet::updateMissile(float deltaTime, const sf::Vector2f& targetPos) {
    sf::Vector2f pos = sprite.getPosition();
    
    // Calculate direction to target
    sf::Vector2f toTarget = targetPos - pos;
    float targetAngle = std::atan2(toTarget.y, toTarget.x) * 180.0f / M_PI - 90.0f; // -90 so missile points forward
    
    // Get current angle
    float currentAngle = sprite.getRotation();
    
    // Calculate angle difference
    float angleDiff = targetAngle - currentAngle;
    
    // Normalize angle difference to [-180, 180]
    while (angleDiff > 180) angleDiff -= 360;
    while (angleDiff < -180) angleDiff += 360;
    
    // Turn towards target
    float turnAmount = turnSpeed * deltaTime * 180.0f / M_PI;
    if (std::abs(angleDiff) < turnAmount) {
        sprite.setRotation(targetAngle);
    } else {
        sprite.setRotation(currentAngle + (angleDiff > 0 ? turnAmount : -turnAmount));
    }
    
    // Move in current direction
    float radians = (sprite.getRotation() + 90.0f) * M_PI / 180.0f; // +90 to align with sprite direction
    velocity.x = std::cos(radians) * 250.0f;
    velocity.y = std::sin(radians) * 250.0f;
    
    sprite.move(velocity * deltaTime);
}

void Bullet::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool Bullet::isOffScreen() const {
    float y = sprite.getPosition().y;
    return y < -20 || y > 1120;
}

void Bullet::setBulletType(const std::string& type) {
    bulletType = type;
    auto& rm = ResourceManager::getInstance();
    
    if (type == "enemyBulletImg") {
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
        sprite.setScale(1.0f, 1.0f);  // 恢复正常大小
    } else if (type == "lighting_charge") {
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/lighting_charge.png"));
        sprite.setScale(.8f, .8f);  // 稍微放大拦截机子弹
    } else if (type == "M") {
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/M.png"));
    } else if (type == "M2") {
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/M2.png"));
        sprite.setScale(1.5f, 1.5f);  // 与其他敌人子弹保持一致的缩放
        // 移除旋转，保持子弹原始方向
        lifetime = 4.5f; // 导弹存活4.5秒
        damage = 1;
    } else if (type == "particle") {
        sprite.setTexture(rm.getTexture("assets/sprites/hhh/plasma_shot.png"));
        sprite.setScale(2.0f, 2.0f);  // 放大直升机的粒子子弹
        damage = 1;
    }
    
    // 重新设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 确保纹理正确显示
    sprite.setTextureRect(sf::IntRect(0, 0, sprite.getTexture()->getSize().x, sprite.getTexture()->getSize().y));
}