#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"

class SupportPlane {
public:
    enum class Type {
        LEFT,   // 左侧辅助机
        RIGHT   // 右侧辅助机
    };

    SupportPlane(float x, float y, Type type);
    void update(float deltaTime, const Player& player);
    void render(sf::RenderWindow& window);
    bool isAlive() const;    void takeDamage();
    sf::Rect<float> getBounds() const;

private:
    Type type;
    sf::Sprite sprite;
    sf::Texture texture;  // 纹理对象
    sf::Vector2f position;
    int health;
    float speed;
    float offsetDistance;  // 与玩家的偏移距离

    // 用于动画效果
    float animationTimer;
    int currentFrame;
    static const int MAX_FRAMES = 2;  // 横向2帧动画

    // 加载纹理
    void loadTexture();
};