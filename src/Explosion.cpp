#include "Explosion.h"
#include "ResourceManager.h"

Explosion::Explosion(float x, float y, float scale) {
    auto& rm = ResourceManager::getInstance();
    sprite.setTexture(rm.getTexture("assets/sprites/hhh/explode_big.png"));
    
    // 假设爆炸图片是横向排列的帧动画
    int frameWidth = sprite.getTexture()->getSize().x / totalFrames;
    int frameHeight = sprite.getTexture()->getSize().y;
    
    sprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    sprite.setOrigin(frameWidth / 2.0f, frameHeight / 2.0f);
    sprite.setPosition(x, y);
    sprite.setScale(scale, scale);
}

void Explosion::update(float deltaTime) {
    if (finished) return;
    
    animationTime += deltaTime;
    if (animationTime >= frameTime) {
        animationTime = 0.0f;
        currentFrame++;
        
        if (currentFrame >= totalFrames) {
            finished = true;
            return;
        }
        
        int frameWidth = sprite.getTexture()->getSize().x / totalFrames;
        sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, sprite.getTexture()->getSize().y));
    }
}

void Explosion::draw(sf::RenderWindow& window) {
    if (!finished) {
        window.draw(sprite);
    }
}