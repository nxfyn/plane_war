#include "Enemy.h"
#include <SFML/Graphics.hpp>

void Enemy::draw(sf::RenderWindow& window) {
    // 先绘制阴影
    window.draw(shadowSprite);
    // 再绘制主体
    // 如果是Boss，绘制炮塔
    if (type == 6) {
        window.draw(leftTurretSprite);
        window.draw(rightTurretSprite);
    }
    window.draw(sprite);

    // 绘制血条
    drawHealthBar(window);
}

void Enemy::drawHealthBar(sf::RenderWindow& window) {
    if (type != 6) return; // 只让Boss显示血条
    if (health < maxHealth && health > 0) {
        sf::Vector2f pos = sprite.getPosition();
        float barWidth = 100.0f; // Boss血条宽度
        float barHeight = 6.0f;
        float barY = pos.y - 60.0f; // Boss血条位置更高
        float xOffset = -40.0f; // Boss血条向左偏移
        
        // 血条背景
        sf::RectangleShape background(sf::Vector2f(barWidth, barHeight));
        background.setPosition(pos.x - barWidth/2 + xOffset, barY);
        background.setFillColor(sf::Color(50, 50, 50, 200));
        background.setOutlineColor(sf::Color::Black);
        background.setOutlineThickness(1.0f);
        window.draw(background);
        
        // 血量
        float healthPercent = static_cast<float>(health) / maxHealth;
        sf::RectangleShape healthBar(sf::Vector2f(barWidth * healthPercent, barHeight));
        healthBar.setPosition(pos.x - barWidth/2 + xOffset, barY);
        healthBar.setFillColor(sf::Color(0, 255, 0)); // Boss血条为绿色
        window.draw(healthBar);
    }
}