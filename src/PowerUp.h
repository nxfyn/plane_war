#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.hpp>
#include "ResourceManager.h"

class PowerUp {
public:
    enum Type {
        HEALTH,       // 增加生命值
        DAMAGE,       // 增加伤害
        FIRE_RATE,    // 增加射速
        SHIELD,       // 获得护盾
        MULTI_SHOT    // 多重射击
    };

    PowerUp(float x, float y, Type type);

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;
    Type getType() const;

private:
    Type type;
    sf::Sprite sprite;
    sf::Vector2f velocity;
    float rotationSpeed;
};

#endif // POWERUP_H