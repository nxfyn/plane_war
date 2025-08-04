#include "Enemy.h"
#include "ResourceManager.h"
#include <iostream>

Enemy::Enemy(float x, float y, int type) : type(type) {
    // 使用资源管理器加载敌机图片
    auto& rm = ResourceManager::getInstance();
    
    switch(type) {
        case 0: // 运输机
            sprite.setTexture(rm.getTexture("assets/sprites/transport/dropship.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/transport/dropship_shadow.png"));
            break;
        case 1: // 侦察机
            sprite.setTexture(rm.getTexture("assets/sprites/Scouts/base.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/Scouts/base_shadow.png"));
            break;
        case 2: // 轰炸机
            sprite.setTexture(rm.getTexture("assets/sprites/bomber/base.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/bomber/base_shadow.png"));
            break;
        case 3: // 导弹飞艇
            sprite.setTexture(rm.getTexture("assets/sprites/Missile airship/body.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/Missile airship/body_shadow.png"));
            break;
        case 4: // 直升机
            sprite.setTexture(rm.getTexture("assets/sprites/helicopter/helicopter.png"));
            // 直升机没有阴影图片，使用主体图片作为阴影
            shadowSprite.setTexture(rm.getTexture("assets/sprites/helicopter/helicopter.png"));
            break;
        case 5: // 测试用子弹敌机
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
            break;
        default:
            sprite.setTexture(rm.getTexture("assets/sprites/transport/dropship.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/transport/dropship_shadow.png"));
    }
    sprite.setPosition(x, y);
    
    // 根据图片大小设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 设置阴影中心点
    bounds = shadowSprite.getLocalBounds();
    shadowSprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    
    // 根据敌机类型设置不同的缩放
    float scale = 1.0f;
    if (type == 0) scale = 1.2f;
    else if (type ==2 ) scale = 1.4f;
    else if (type == 3) scale = 1.2f; // 导弹飞艇缩小
    else if (type == 4) scale = 1.2f; // 直升机
    else if (type == 5) scale = 3.0f; // 子弹敌机放大
    sprite.setScale(scale, scale);
    shadowSprite.setScale(scale, scale);
    
    // 阴影透明度
    if (type == 4) {
        // 直升机阴影设为深灰色
        shadowSprite.setColor(sf::Color(60, 60, 60, 150));
    } else {
        shadowSprite.setColor(sf::Color(255, 255, 255, 100));
    }
    
    switch(type) {
        case 0: 
            speed = 200.0f;
            health = 4;
            maxHealth = 4;
            scoreValue = 10;
            break;
        case 1:
            speed = 350.0f;
            health = 2;
            maxHealth = 2;
            scoreValue = 20;
            break;
        case 2:
            speed = 120.0f;
            health = 9;
            maxHealth = 9;
            scoreValue = 30;
            break;
        case 3: // 导弹飞艇
            speed = 150.0f; // 较慢
            health = 6;
            maxHealth = 6;
            scoreValue = 50;
            fireRate = 2.8f; // 3秒射击一次
            shootCooldown = -0.8f; // 初次射击提前0.8秒
            break;
        case 4: // 直升机
            speed = 80.0f; // 很慢
            health = 3;
            maxHealth = 3;
            scoreValue = 40;
            fireRate = 1.2f; // 0.8秒射击一次
            shootCooldown = 1.5f; // 减少初始射击延迟
            break;
        case 5: // 子弹敌机（测试用）
            speed = 400.0f; // 快速
            health = 1; // 一击就死
            maxHealth = 1;
            scoreValue = 2; // 打爆子弹得2分
            break;
    }
}

void Enemy::update(float deltaTime) {
    sprite.move(0, speed * deltaTime);
    sf::Vector2f pos = sprite.getPosition();
    shadowSprite.setPosition(pos.x + 15, pos.y + 15);  // 阴影偏移
    
    // 更新射击冷却
    if ((type == 3 || type == 4) && shootCooldown > 0) {
        shootCooldown -= deltaTime;
    }
    
}

void Enemy::draw(sf::RenderWindow& window) {
    // 先绘制阴影
    window.draw(shadowSprite);
    // 再绘制主体
    window.draw(sprite);
    // 绘制血条
    drawHealthBar(window);
}

bool Enemy::isOffScreen() const {
    return sprite.getPosition().y > 1150;
}

std::vector<Bullet> Enemy::shoot() {
    std::vector<Bullet> bullets;
    
    
    if (type == 3 && shootCooldown <= 0) {
        sf::Vector2f pos = sprite.getPosition();
        // 随机选择左侧或右侧导弹舱
        bool leftSide = rand() % 2 == 0;
        float xOffset = leftSide ? -25.0f : 25.0f;
        Bullet bullet(pos.x + xOffset, pos.y + 10, 300.0f, false); // 从侧面稍微向前发射
        bullet.setBulletType("M"); // 使用M.png子弹
        bullets.push_back(bullet);
        shootCooldown = fireRate;
    } else if (type == 4 && shootCooldown <= 0) {
        // 直升机：发射正常子弹
        sf::Vector2f pos = sprite.getPosition();
        // 从机头正中间发射子弹
        Bullet bullet(pos.x, pos.y + 5, 300.0f, false);
        bullet.setBulletType("M2");  // 使用M2.png子弹
        bullets.push_back(bullet);
        shootCooldown = fireRate; // 重置冷却时间
    }
    
    return bullets;
}

void Enemy::drawHealthBar(sf::RenderWindow& window) {
    if (type == 5) return; // 子弹敌机不显示血条
    if (health < maxHealth && health > 0) {
        sf::Vector2f pos = sprite.getPosition();
        float barWidth = 40.0f;
        float barHeight = 4.0f;
        float barY = pos.y - 40.0f;
        
        // 血条背景
        sf::RectangleShape background(sf::Vector2f(barWidth, barHeight));
        background.setPosition(pos.x - barWidth/2, barY);
        background.setFillColor(sf::Color(50, 50, 50, 200));
        background.setOutlineColor(sf::Color::Black);
        background.setOutlineThickness(1.0f);
        window.draw(background);
        
        // 血量
        float healthPercent = static_cast<float>(health) / maxHealth;
        sf::RectangleShape healthBar(sf::Vector2f(barWidth * healthPercent, barHeight));
        healthBar.setPosition(pos.x - barWidth/2, barY);
        healthBar.setFillColor(sf::Color(255, 50, 50));
        window.draw(healthBar);
    }
}