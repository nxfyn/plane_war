#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Player;

class Bullet {
public:
    Bullet(float x, float y, float speedY, bool isPlayerBullet = true);
    
    void update(float deltaTime);
    void updateMissile(float deltaTime, const sf::Vector2f& targetPos);
    void draw(sf::RenderWindow& window);
    void setBulletType(const std::string& type);
    void setTarget(Player* target) { this->target = target; }
    
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    bool isOffScreen() const;
    void markHit() { hit = true; }
    bool isHit() const { return hit; }
    bool isExpired() const { return lifetime <= 0; }
    bool isMissile() const { return bulletType == "M"; }
    int getDamage() const { return damage; }
    void setDamage(int value) { damage = value; }
    std::string getBulletType() const { return bulletType; }
    void setVelocity(float x, float y) { velocity.x = x; velocity.y = y; }
    void setLifetime(float value) { lifetime = value; }

private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
    float speedY;
    bool playerBullet;
    bool hit = false;
    std::string bulletType;
    Player* target = nullptr;
    float lifetime = -1.0f; // -1 means no lifetime limit
    float turnSpeed = 3.0f; // Radians per second
    int damage = 1;
};