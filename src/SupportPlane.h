#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Bullet.h"
#include <cmath>

class SupportPlane {
public:
    enum class Type {
        LEFT,   // 左侧辅助机
        RIGHT   // 右侧辅助机
    };

    SupportPlane(float x, float y, Type type, int index = 0);
    void update(float deltaTime, const Player& player);
    void render(sf::RenderWindow& window);
    bool isAlive() const;    void takeDamage();
    sf::Rect<float> getBounds() const;
    sf::Vector2f getPosition() const;
    std::vector<Bullet> shoot();
    void updateShootCooldown(float deltaTime);

private:
    Type type;
    sf::Sprite sprite;
    sf::Texture texture;  // 纹理对象
    sf::Sprite shadowSprite;  // 阴影精灵
    sf::Vector2f position;
    int health;
    float speed;
    float offsetDistance;  // 与玩家的偏移距离
    float shootCooldown;    // 射击冷却时间
    
    // 用于僚机围绕玩家旋转
    int index;              // 僚机索引，用于确定旋转角度
    float angle;            // 当前旋转角度
    float radius;           // 旋转半径
    float rotationSpeed;    // 旋转速度

    // 用于动画效果
    float animationTimer;
    int currentFrame;
    static const int MAX_FRAMES = 2;  // 横向2帧动画

    // 加载纹理
    void loadTexture();
    void createShadow();  // 创建阴影
};