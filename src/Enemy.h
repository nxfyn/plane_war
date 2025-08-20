#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Bullet.h"
#include "ResourceManager.h"

class Enemy {
public:
    Enemy(float x, float y, int type = 0, float healthMultiplier = 1.0f);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    
    bool isOffScreen() const;
        void takeDamage(int damage = 1);
        bool isDead() const { return health <= 0; }
    
    int getScore() const { return scoreValue; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getType() const { return type; }
    bool canShoot() const { return type == 3 || type == 4 || type == 6 || type == 7; } // Missile airship, helicopter, boss and anti-air turret can shoot
    float getShootCooldown() const { return shootCooldown; }
    std::vector<Bullet> shoot(float deltaTime);
    std::vector<Bullet> shootLaser();
    void updateTurretRotation(float deltaTime, const sf::Vector2f& targetPos); // For anti-air turret
    
private:
    sf::Sprite sprite;
    sf::Sprite shadowSprite;
    sf::Sprite bladesSprite; // For helicopter blades
    sf::Sprite leftTurretSprite; // For boss left turret
    sf::Sprite rightTurretSprite; // For boss right turret
    sf::Sprite turretBaseSprite; // For anti-air turret base
    sf::Sprite turretTopSprite; // For anti-air turret top
    sf::Sprite turretBaseDeadSprite; // For anti-air turret base when dead

private:
    int type;
    int health = 1;
    int maxHealth = 1;
    float speed = 200.0f;
    int scoreValue = 10;
    float shootCooldown = 0.0f;
    float laserCooldown = 0.0f;
    float fireRate = 2.0f; // Seconds between shots
    float laserFireRate = 1.0f; // Seconds between laser shots
    float bladeRotation = 0.0f; // For helicopter blade animation
    int currentFrame = 0; // For boss animation
    float frameTimer = 0.0f; // For boss animation
    bool leftTurretActive = true; // For alternating turrets
    float recoilAmount = 0.0f; // For recoil effect
    float recoilTimer = 0.0f; // For recoil effect
    int bulletCounter = 0; // Counter for bullets fired in a burst
    float burstCooldown = 0.0f; // Cooldown after firing a burst
    bool movingRight; // For boss movement
    bool reachedPosition; // For boss movement
    float turretRotation = 0.0f; // For anti-air turret rotation
    float targetRotation = 0.0f; // For anti-air turret target rotation
    
    void drawHealthBar(sf::RenderWindow& window);
    void updateAnimation(float deltaTime);
    void updateRecoil(float deltaTime);
};