#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.hpp>
#include "ResourceManager.h"

class PowerUp {
public:
    enum Type {
        SUPPORT_PLANE // 生成辅助机
    };

    PowerUp(float x, float y, Type type);

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;
    Type getType() const;
    bool isExpired() const;

private:
    Type type;
    sf::Sprite sprite;
    sf::Vector2f velocity;
    float rotationSpeed;
    float lifetime;      // 当前存在时间
    float maxLifetime;   // 最大生命周期
    bool expired;        // 是否已过期
};

#endif // POWERUP_H