#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Particle {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
    sf::Color color;
    float size;
    
    Particle(sf::Vector2f pos, sf::Vector2f vel, float life, sf::Color col, float s)
        : position(pos), velocity(vel), lifetime(life), maxLifetime(life), color(col), size(s) {}
    
    void update(float deltaTime) {
        position += velocity * deltaTime;
        lifetime -= deltaTime;
        
        // 淡出效果
        float alpha = (lifetime / maxLifetime) * 255;
        color.a = static_cast<sf::Uint8>(alpha);
    }
    
    bool isAlive() const { return lifetime > 0; }
};

class ParticleSystem {
public:
    ParticleSystem();
    
    void addParticle(sf::Vector2f position, sf::Vector2f velocity, float lifetime, sf::Color color, float size);
    void addExplosion(sf::Vector2f position, int particleCount = 20);
    void addEngineTrail(sf::Vector2f position, bool isHeavy = false);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
private:
    std::vector<Particle> particles;
    sf::CircleShape particleShape;
};