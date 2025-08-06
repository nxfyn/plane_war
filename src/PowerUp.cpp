#include "PowerUp.h"
#include <iostream>
#include <cmath>

PowerUp::PowerUp(float x, float y, Type type) : type(type), lifetime(0.0f), maxLifetime(30.0f), expired(false) {
    // 使用资源管理器加载道具图片
    auto& rm = ResourceManager::getInstance();

    // 所有道具类型都使用Item.png作为纹理
    sprite.setTexture(rm.getTexture("assets/sprites/hhh/Item.png"));

    sprite.setPosition(x, y);

    // 设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);

    // 设置固定大小为40x40
    sprite.setScale(40.0f / sprite.getLocalBounds().width, 40.0f / sprite.getLocalBounds().height);

    // 随机选择向左或向右下方移动
    float direction = (rand() % 2 == 0) ? 1.0f : -1.0f;
    velocity.x = 45.0f * direction; // 横向速度，随机左右
    velocity.y = 75.0f; // 基础下落速度
    rotationSpeed = 180.0f; // 旋转速度（度/秒）
}

void PowerUp::update(float deltaTime) {
    // 更新生命周期
    lifetime += deltaTime;
    if (lifetime >= maxLifetime) {
        expired = true;
        return;
    }

    // 获取当前位置和边界
    sf::Vector2f pos = sprite.getPosition();
    sf::FloatRect bounds = getBounds();
    float halfWidth = bounds.width / 2;
    float halfHeight = bounds.height / 2;

    // 移动道具
    pos.x += velocity.x * deltaTime;
    pos.y += velocity.y * deltaTime;

    // 检测屏幕边界碰撞并反弹（物理规律）
    // 左右边界碰撞
    if (pos.x - halfWidth < 0) {
        pos.x = halfWidth;
        velocity.x = -velocity.x; // 反弹
    } else if (pos.x + halfWidth > 600) {
        pos.x = 600 - halfWidth;
        velocity.x = -velocity.x; // 反弹
    }

    // 上下边界碰撞
    if (pos.y - halfHeight < 0) {
        pos.y = halfHeight;
        velocity.y = -velocity.y; // 反弹
    } else if (pos.y + halfHeight > 1100) {
        pos.y = 1100 - halfHeight;
        velocity.y = -velocity.y; // 反弹
    }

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

bool PowerUp::isExpired() const {
    return expired;
}