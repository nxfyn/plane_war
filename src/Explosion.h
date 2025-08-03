#pragma once
#include <SFML/Graphics.hpp>

class Explosion {
public:
    Explosion(float x, float y, float scale = 1.0f);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    bool isFinished() const { return finished; }

private:
    sf::Sprite sprite;
    float animationTime = 0.0f;
    float frameTime = 0.05f;
    int currentFrame = 0;
    int totalFrames = 14;
    bool finished = false;
};