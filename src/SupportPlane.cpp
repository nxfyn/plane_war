#define _USE_MATH_DEFINES
#include "SupportPlane.h"
#include <iostream>
#include "Bullet.h"
#include "ResourceManager.h"

SupportPlane::SupportPlane(float x, float y, Type type, int index) :
    type(type), health(3), speed(200.0f), shootCooldown(0.0f), animationTimer(0.0f), currentFrame(0),
    index(index), angle(0.0f), radius(60.0f), rotationSpeed(2.0f)
{
    position.x = x;
    position.y = y;
    offsetDistance = 60.0f;  // 与玩家的偏移距离

    loadTexture();
    createShadow();

    // 如果没有纹理，创建一个占位矩形
    if (!sprite.getTexture()) {
        sf::Texture tempTexture;
        tempTexture.create(32, 32);
        sprite.setTexture(tempTexture);
        sprite.setColor(sf::Color::Blue);  // 设置为蓝色作为默认颜色
    }

    // 设置初始位置
    sprite.setPosition(position);
    
    // 根据僚机索引设置初始角度
    angle = index * 2.0f * M_PI / 5.0f;  // 假设最多5只僚机，均匀分布
}

void SupportPlane::update(float deltaTime, const Player& player)
{
    // 围绕玩家旋转
    sf::Vector2f playerPos = player.getPosition();
    
    // 更新旋转角度
    angle += rotationSpeed * deltaTime;
    
    // 计算僚机位置
    position.x = playerPos.x + radius * cos(angle);
    position.y = playerPos.y + radius * sin(angle) - 20;  // 稍微在玩家上方

    // 更新位置
    sprite.setPosition(position);
    
    // 更新阴影位置（稍微偏移以产生阴影效果）
    sf::Vector2f shadowPos = position;
    shadowPos.x += 5;   // 阴影向右偏移
    shadowPos.y += 10; // 阴影向下偏移
    shadowSprite.setPosition(shadowPos);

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
            shadowSprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
        }
    }

    updateShootCooldown(deltaTime);
}

void SupportPlane::render(sf::RenderWindow& window)
{
    // 先绘制阴影
    window.draw(shadowSprite);
    // 再绘制僚机主体
    window.draw(sprite);
}

void SupportPlane::createShadow()
{
    // 创建一个与僚机相同大小的阴影纹理
    if (texture.getSize().x > 0 && texture.getSize().y > 0) {
        // 使用纯黑色作为阴影颜色
        shadowSprite.setTexture(texture);
        shadowSprite.setColor(sf::Color(0, 0, 0, 100)); // 黑色半透明
        
        // 设置初始帧
        int frameWidth = texture.getSize().x / MAX_FRAMES;
        int frameHeight = texture.getSize().y;
        shadowSprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    } else {
        // 如果没有纹理，创建一个简单的阴影矩形
        sf::Texture tempTexture;
        tempTexture.create(32, 32);
        shadowSprite.setTexture(tempTexture);
        shadowSprite.setColor(sf::Color(0, 0, 0, 100)); // 黑色半透明
    }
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

sf::Vector2f SupportPlane::getPosition() const
{
    return position;
}

std::vector<Bullet> SupportPlane::shoot()
{
    std::vector<Bullet> bullets;
    if (shootCooldown <= 0 && isAlive()) {
        // 僚机射击逻辑，生成子弹
        sf::Vector2f pos = getPosition();
        // 将子弹发射位置向右移动10像素
        Bullet bullet(pos.x + 10, pos.y - 20, -500.0f, true);  // 向上射击，设置为玩家子弹
        bullet.setBulletType("lj_b");
        bullet.setDamage(1);
        bullet.setLifetime(2.0f);
        bullets.push_back(bullet);
        
        shootCooldown = 0.5f;  // 设置射击冷却时间
    }
    return bullets;
}

void SupportPlane::updateShootCooldown(float deltaTime)
{
    if (shootCooldown > 0) {
        shootCooldown -= deltaTime;
    }
}

void SupportPlane::loadTexture()
{
    // 加载纹理
    texture = ResourceManager::getInstance().getTexture("assets/sprites/light_gunship/base.png");
    sprite.setTexture(texture);
    if (texture.getSize().x == 0) {
        std::cerr << "Failed to load support plane texture" << std::endl;
        // 创建一个占位矩形
        texture.create(32, 32);
        sprite.setColor(sf::Color::Blue);  // 设置为蓝色作为默认颜色
    } else {
        // 设置初始帧
        sprite.setTextureRect(sf::IntRect(0, 0, texture.getSize().x / MAX_FRAMES, texture.getSize().y));
    }

    // 设置初始射击冷却
    shootCooldown = 0.0f;
}