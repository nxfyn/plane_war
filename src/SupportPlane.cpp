#include "SupportPlane.h"
#include <iostream>

SupportPlane::SupportPlane(float x, float y, Type type) : 
    type(type), health(3), speed(200.0f), animationTimer(0.0f), currentFrame(0)
{
    position.x = x;
    position.y = y;
    offsetDistance = 60.0f;  // 与玩家的偏移距离

    // 加载纹理（留空，由用户添加）
    loadTexture();

    // 如果没有纹理，创建一个占位矩形
    if (!sprite.getTexture()) {
        sf::Texture tempTexture;
        tempTexture.create(32, 32);
        sprite.setTexture(tempTexture);
        sprite.setColor(sf::Color::Blue);  // 设置为蓝色作为默认颜色
    }

    // 设置初始位置
    sprite.setPosition(position);
}

void SupportPlane::update(float deltaTime, const Player& player)
{
    // 跟随玩家，保持偏移距离
    sf::Vector2f playerPos = player.getPosition();
    if (type == Type::LEFT) {
        position.x = playerPos.x - offsetDistance;
    } else {
        position.x = playerPos.x + offsetDistance;
    }
    position.y = playerPos.y - 20;  // 稍微在玩家上方

    // 更新位置
    sprite.setPosition(position);

    // 更新动画
    animationTimer += deltaTime;
    if (animationTimer > 0.1f) {
        currentFrame = (currentFrame + 1) % MAX_FRAMES;
        animationTimer = 0.0f;
        
        // 更新纹理矩形以显示当前帧
        if (sprite.getTexture()) {
            int frameWidth = sprite.getTexture()->getSize().x / MAX_FRAMES;
            int frameHeight = sprite.getTexture()->getSize().y;
            sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
        }
    }
}

void SupportPlane::render(sf::RenderWindow& window)
{
    window.draw(sprite);
}

bool SupportPlane::isAlive() const
{
    return health > 0;
}

void SupportPlane::takeDamage()
{
    health--;
    if (health <= 0) {
        std::cout << "Support plane destroyed!" << std::endl;
    }
}

sf::Rect<float> SupportPlane::getBounds() const
{
    return sprite.getGlobalBounds();
}

void SupportPlane::loadTexture()
{
    // 加载纹理
    std::string texturePath = "assets/sprites/light_gunship/base.png";
    
    if (!texture.loadFromFile(texturePath)) {
        std::cerr << "Failed to load support plane texture: " << texturePath << std::endl;
        // 创建一个占位矩形
        texture.create(32, 32);
        sprite.setColor(sf::Color::Blue);  // 设置为蓝色作为默认颜色
    } else {
        // 设置初始帧
        sprite.setTextureRect(sf::IntRect(0, 0, texture.getSize().x / MAX_FRAMES, texture.getSize().y));
    }
    
    sprite.setTexture(texture);
}