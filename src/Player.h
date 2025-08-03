#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"

class Player {
public:
    Player(float x, float y, PlaneType type);
    
    void update(float deltaTime, const sf::Vector2i& mousePos, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    
    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    
    void takeDamage();
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getShield() const { return shield; }
    int getMaxShield() const { return maxShield; }
    bool isAlive() const { return health > 0; }
    PlaneType getType() const { return planeType; }
    bool canShootDualBullets() const { return planeType == PlaneType::HEAVY_INTERCEPTOR; }
    
    float shootCooldown = 0.0f;
    float getFireRate() const { return fireRate; }
    int getDamage() const { return damage; }
    void triggerRecoil() { turretRecoil = 5.0f; }  // 触发后坐力动画

private:
    sf::Sprite sprite;
    sf::Sprite shadowSprite;
    sf::Sprite turretSprite;  // 炮台精灵
    sf::Sprite turretSprite2;  // 第二个炮台（重型拦截机用）
    PlaneType planeType;
    int health;
    int maxHealth;
    int shield = 0;
    int maxShield = 0;
    float shieldRegenCooldown = 0.0f;
    float fireRate;
    int damage;
    float turretRecoil = 0.0f;  // 炮台后坐力动画
    bool hasDualTurrets = false;  // 是否有双炮台
    float tiltAngle = 0.0f;  // 机身倾斜角度（左右）
    float pitchAngle = 0.0f;  // 俯仰角度（前后）
    sf::Vector2f lastPosition;  // 上一帧的位置
    
    void updateShield(float deltaTime);
    void drawHealthBar(sf::RenderWindow& window);
};