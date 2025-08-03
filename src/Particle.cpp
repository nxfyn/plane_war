#include "Particle.h"
#include <cstdlib>
#include <cmath>

ParticleSystem::ParticleSystem() {
    particleShape.setRadius(1.0f);
}

void ParticleSystem::addParticle(sf::Vector2f position, sf::Vector2f velocity, float lifetime, sf::Color color, float size) {
    particles.emplace_back(position, velocity, lifetime, color, size);
}

void ParticleSystem::addExplosion(sf::Vector2f position, int particleCount) {
    for (int i = 0; i < particleCount; ++i) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = 100.0f + (rand() % 200);
        sf::Vector2f velocity(cos(angle) * speed, sin(angle) * speed);
        
        sf::Color color = sf::Color(255, 200 + rand() % 55, rand() % 100);
        float size = 2.0f + (rand() % 3);
        float lifetime = 0.5f + (rand() % 10) / 10.0f;
        
        addParticle(position, velocity, lifetime, color, size);
    }
}

void ParticleSystem::addEngineTrail(sf::Vector2f position, bool isHeavy) {
    if (isHeavy) {
        // 重型拦截机：双引擎，蓝白色推进焰，更紧凑
        for (int i = 0; i < 2; ++i) {
            // 左引擎 - 向后喷射
            float spreadX = (rand() % 4 - 2) * 0.3f;
            sf::Vector2f velocity1(spreadX, 180.0f + rand() % 60);
            sf::Color color = sf::Color(150 + rand() % 105, 180 + rand() % 75, 255, 150);  // 蓝白色推进焰
            float size = 1.0f + (rand() % 2) * 0.3f;
            float lifetime = 0.2f;
            addParticle(sf::Vector2f(position.x - 10, position.y + 5), velocity1, lifetime, color, size);
            
            // 右引擎 - 向后喷射
            sf::Vector2f velocity2(spreadX, 180.0f + rand() % 60);
            addParticle(sf::Vector2f(position.x + 10, position.y + 5), velocity2, lifetime, color, size);
        }
    } else {
        // 拦截机：单引擎，蓝色离子流，粒子更细更快
        for (int i = 0; i < 3; ++i) {
            float spreadX = (rand() % 6 - 3) * 0.3f;
            sf::Vector2f velocity(spreadX, 150.0f + rand() % 100);
            
            sf::Color color = sf::Color(100, 150 + rand() % 105, 255, 180);  // 蓝白色离子流
            float size = 0.8f + (rand() % 2) * 0.4f;
            float lifetime = 0.25f;
            
            addParticle(position, velocity, lifetime, color, size);
        }
    }
}

void ParticleSystem::update(float deltaTime) {
    for (auto& particle : particles) {
        particle.update(deltaTime);
    }
    
    // 移除死亡的粒子
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return !p.isAlive(); }),
        particles.end()
    );
}

void ParticleSystem::draw(sf::RenderWindow& window) {
    for (const auto& particle : particles) {
        particleShape.setRadius(particle.size);
        particleShape.setOrigin(particle.size, particle.size);
        particleShape.setPosition(particle.position);
        particleShape.setFillColor(particle.color);
        window.draw(particleShape);
    }
}