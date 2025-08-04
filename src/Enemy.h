#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Bullet.h"

class Enemy {
public:
    Enemy(float x, float y, int type = 0);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    
    bool isOffScreen() const;
    void takeDamage(int damage = 1) { health -= damage; }
    bool isDead() const { return health <= 0; }
    
    int getScore() const { return scoreValue; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getType() const { return type; }
    bool canShoot() const { return type == 3 || type == 4; } // Missile airship and helicopter can shoot
    float getShootCooldown() const { return shootCooldown; }
    std::vector<Bullet> shoot();

private:
    sf::Sprite sprite;
    sf::Sprite shadowSprite;
    sf::Sprite bladesSprite; // For helicopter blades
    int type;
    int health = 1;
    int maxHealth = 1;
    float speed = 200.0f;
    int scoreValue = 10;
    float shootCooldown = 0.0f;
    float fireRate = 2.0f; // Seconds between shots
    float bladeRotation = 0.0f; // For helicopter blade animation
    
    void drawHealthBar(sf::RenderWindow& window);
};