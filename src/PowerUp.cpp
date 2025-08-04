#include "PowerUp.h"
#include <iostream>
#include <cmath>

PowerUp::PowerUp(float x, float y, Type type) : type(type) {
    // 使用资源管理器加载道具图片
    auto& rm = ResourceManager::getInstance();

    // 根据道具类型设置不同的纹理
    switch(type) {
        case HEALTH:
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/health.png"));
            break;
        case DAMAGE:
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/damage.png"));
            break;
        case FIRE_RATE:
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/fire_rate.png"));
            break;
        case SHIELD:
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/shield.png"));
            break;
        case MULTI_SHOT:
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/multi_shot.png"));
            break;
    }

    sprite.setPosition(x, y);

    // 设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);

    // 设置缩放
    sprite.setScale(1.5f, 1.5f);

    // 根据道具类型设置不同的移动特性
    velocity.x = 30.0f; // 横向速度
    velocity.y = 50.0f; // 基础下落速度
    rotationSpeed = 180.0f; // 旋转速度（度/秒）
}

void PowerUp::update(float deltaTime) {
    // 获取当前位置
    sf::Vector2f pos = sprite.getPosition();

    // 实现规则运动：正弦曲线横向移动 + 匀速下落
    pos.x += velocity.x * deltaTime * std::cos(pos.y * 0.01f);
    pos.y += velocity.y * deltaTime;

    // 旋转道具
    sprite.rotate(rotationSpeed * deltaTime);

    // 更新位置
    sprite.setPosition(pos);
}

void PowerUp::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect PowerUp::getBounds() const {
    return sprite.getGlobalBounds();
}

PowerUp::Type PowerUp::getType() const {
    return type;
}