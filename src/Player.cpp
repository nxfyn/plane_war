#include "Player.h"
#include "ResourceManager.h"
#include <algorithm>
#include <iostream>

Player::Player(float x, float y, PlaneType type) : planeType(type) {
    // 使用资源管理器加载玩家飞机图片
    auto& rm = ResourceManager::getInstance();
    
    // 根据飞机类型设置属性
    if (planeType == PlaneType::HEAVY_INTERCEPTOR) {
        // 使用base2作为主体，而不是base3
        sprite.setTexture(rm.getTexture("assets/sprites/hero2/base2.png"));
        shadowSprite.setTexture(rm.getTexture("assets/sprites/hero2/base_shadow.png"));
        turretSprite.setTexture(rm.getTexture("assets/sprites/hero2/turret.png"));
        turretSprite2.setTexture(rm.getTexture("assets/sprites/hero2/turret.png"));  // 第二个炮台
        hasDualTurrets = true;
        maxHealth = 1;  // 本体1格血
        health = maxHealth;
        maxShield = 2;  // 护盾2格血
        shield = maxShield;
        fireRate = 0.3f;  // 射速调整为0.5秒
        damage = 1;  // 伤害调整为3
    } else {
        // 使用 Interceptors 目录下的拦截机图片
        sprite.setTexture(rm.getTexture("assets/sprites/Interceptors/interceptor_body.png"));
        shadowSprite.setTexture(rm.getTexture("assets/sprites/Interceptors/interceptor_shadow.png"));
        turretSprite.setTexture(rm.getTexture("assets/sprites/Interceptors/interceptor_turret.png"));
        // 不设置 turretSprite2，因为普通拦截机只有一个炮台
        hasDualTurrets = false;
        maxHealth = 2;  // 2格血量
        health = maxHealth;
        maxShield = 0;  // 无护盾
        shield = 0;
        fireRate = 0.45f;  // 射速稍慢
        damage = 3;  // 伤害高
    }
    
    sprite.setPosition(x, y);
    lastPosition = sf::Vector2f(x, y);
    
    // 根据图片大小设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 设置阴影中心点
    bounds = shadowSprite.getLocalBounds();
    shadowSprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 设置炮台中心点
    bounds = turretSprite.getLocalBounds();
    turretSprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    if (hasDualTurrets) {
        // 设置第二个炮台中心点
        bounds = turretSprite2.getLocalBounds();
        turretSprite2.setOrigin(bounds.width / 2, bounds.height / 2);
    }
    
    // 缩放到更大的尺寸
    sprite.setScale(1.5f, 1.5f);
    shadowSprite.setScale(1.5f, 1.5f);
    turretSprite.setScale(1.5f, 1.5f);
    if (hasDualTurrets) {
        turretSprite2.setScale(1.5f, 1.5f);
    }
    
    // 阴影透明度
    shadowSprite.setColor(sf::Color(255, 255, 255, 128));
    
}

void Player::takeDamage() {
    if (shield > 0) {
        shield--;
        shieldRegenCooldown = 10.0f;  // 护盾消失后10秒开始恢复
    } else {
        health--;
    }
}

void Player::updateShield(float deltaTime) {
    if (planeType == PlaneType::HEAVY_INTERCEPTOR && shield < maxShield) {
        if (shieldRegenCooldown > 0) {
            shieldRegenCooldown -= deltaTime;
        } else {
            // 开始恢复护盾
            shield = std::min(shield + 1, maxShield);
            shieldRegenCooldown = 10.0f;  // 恢复一格后再等10秒恢复下一格
        }
    }
}

void Player::update(float deltaTime, const sf::Vector2i& mousePos, const sf::RenderWindow& window) {
    sf::Vector2f targetPos(mousePos.x, mousePos.y);
    
    targetPos.x = std::clamp(targetPos.x, 25.0f, window.getSize().x - 25.0f);
    targetPos.y = std::clamp(targetPos.y, 25.0f, window.getSize().y - 25.0f);
    
    // 计算水平和垂直移动速度
    float horizontalVelocity = targetPos.x - lastPosition.x;
    float verticalVelocity = targetPos.y - lastPosition.y;
    
    // 根据飞机类型设置不同的倾斜参数
    float tiltSensitivity, maxTilt, tiltSpeed;
    float pitchSensitivity, maxPitch, pitchSpeed;
    if (planeType == PlaneType::HEAVY_INTERCEPTOR) {
        // 重型拦截机：倾斜较慢，角度较小（笨重）
        tiltSensitivity = 1.2f;
        maxTilt = 20.0f;
        tiltSpeed = 6.0f;
        pitchSensitivity = 0.8f;
        maxPitch = 15.0f;
        pitchSpeed = 5.0f;
    } else {
        // 拦截机：倾斜灵敏，角度较大（灵活）
        tiltSensitivity = 3.0f;
        maxTilt = 35.0f;
        tiltSpeed = 12.0f;
        pitchSensitivity = 2.0f;
        maxPitch = 25.0f;
        pitchSpeed = 10.0f;
    }
    
    // 根据水平速度计算倾斜角度
    float targetTilt = horizontalVelocity * tiltSensitivity;
    targetTilt = std::clamp(targetTilt, -maxTilt, maxTilt);
    
    // 根据垂直速度计算俯仰角度（向上为负，向下为正）
    float targetPitch = -verticalVelocity * pitchSensitivity;
    targetPitch = std::clamp(targetPitch, -maxPitch, maxPitch);
    
    // 平滑过渡到目标倾斜角度
    tiltAngle += (targetTilt - tiltAngle) * deltaTime * tiltSpeed;
    pitchAngle += (targetPitch - pitchAngle) * deltaTime * pitchSpeed;
    
    sprite.setPosition(targetPos);
    sprite.setRotation(tiltAngle);  // 应用倾斜
    shadowSprite.setPosition(targetPos.x + 20, targetPos.y + 20);  // 阴影偏移
    shadowSprite.setRotation(tiltAngle);  // 阴影也倾斜
    
    lastPosition = targetPos;
    
    if (hasDualTurrets) {
        // 双炮台位置 - 偏上一些
        turretSprite.setPosition(targetPos.x - 10, targetPos.y - 20);
        turretSprite2.setPosition(targetPos.x + 10, targetPos.y - 20);
    } else {
        // 拦截机炮台在右侧（向左调整一些）
        turretSprite.setPosition(targetPos.x + 13, targetPos.y - 3);
    }
    
    if (shootCooldown > 0) {
        shootCooldown -= deltaTime;
    }
    
    // 更新炮台后坐力动画
    if (turretRecoil > 0) {
        turretRecoil -= deltaTime * 20.0f;  // 快速恢复
        if (turretRecoil < 0) turretRecoil = 0;
    }
    
    updateShield(deltaTime);
}

void Player::draw(sf::RenderWindow& window) {
    // 先绘制阴影
    window.draw(shadowSprite);
    
    // 绘制主体
    window.draw(sprite);
    
    // 设置炮台的倾斜角度（跟随机身）
    turretSprite.setRotation(tiltAngle);
    if (hasDualTurrets) {
        turretSprite2.setRotation(tiltAngle);
    }
    
    // 根据俯仰角度调整精灵缩放（模拟3D效果）
    float scaleModifier = 1.0f + pitchAngle * 0.005f;  // 俯冲时稍微放大，爬升时稍微缩小
    sprite.setScale(1.5f * scaleModifier, 1.5f);
    turretSprite.setScale(1.5f * scaleModifier, 1.5f);
    if (hasDualTurrets) {
        turretSprite2.setScale(1.5f * scaleModifier, 1.5f);
    }
    
    // 绘制炮台（带后坐力效果）
    if (hasDualTurrets) {
        // 重型拦截机的双炮台
        if (turretRecoil > 0) {
            // 炮台后坐力偏移
            sf::Vector2f pos1 = turretSprite.getPosition();
            sf::Vector2f pos2 = turretSprite2.getPosition();
            turretSprite.move(0, turretRecoil);
            turretSprite2.move(0, turretRecoil);
            window.draw(turretSprite);
            window.draw(turretSprite2);
            turretSprite.setPosition(pos1);  // 恢复原位置
            turretSprite2.setPosition(pos2);
        } else {
            window.draw(turretSprite);
            window.draw(turretSprite2);
        }
    } else {
        // 普通拦截机的单炮台
        if (turretRecoil > 0) {
            sf::Vector2f pos = turretSprite.getPosition();
            turretSprite.move(0, turretRecoil);
            window.draw(turretSprite);
            turretSprite.setPosition(pos);
        } else {
            window.draw(turretSprite);
        }
    }
    
    // 恢复原始缩放
    sprite.setScale(1.5f, 1.5f);
    turretSprite.setScale(1.5f, 1.5f);
    if (hasDualTurrets) {
        turretSprite2.setScale(1.5f, 1.5f);
    }
    
    // 绘制护盾效果
    if (shield > 0 && planeType == PlaneType::HEAVY_INTERCEPTOR) {
        // 使用护盾素材图片
        auto& rm = ResourceManager::getInstance();
        sf::Sprite shieldSprite;
        shieldSprite.setTexture(rm.getTexture("assets/sprites/hhh/shield_mid.png"));
        
        // 设置护盾位置和缩放
        shieldSprite.setPosition(sprite.getPosition());
        sf::FloatRect bounds = shieldSprite.getLocalBounds();
        shieldSprite.setOrigin(bounds.width / 2, bounds.height / 2);
        shieldSprite.setScale(0.8f, 0.8f);  // 进一步缩小护盾大小
        
        // 根据护盾数量设置透明度（更透明）
        int alpha = shield == 2 ? 120 : 80;
        shieldSprite.setColor(sf::Color(255, 255, 255, alpha));
        
        window.draw(shieldSprite);
    }
    
    // 绘制血条和护盾条
    drawHealthBar(window);
}

void Player::drawHealthBar(sf::RenderWindow& window) {
    sf::Vector2f pos = sprite.getPosition();
    float barWidth = 60.0f;
    float barHeight = 6.0f;
    float barY = pos.y + 50.0f;  // 血条位于飞机下方
    
    // 绘制血条背景
    sf::RectangleShape healthBackground(sf::Vector2f(barWidth, barHeight));
    healthBackground.setPosition(pos.x - barWidth/2, barY);
    healthBackground.setFillColor(sf::Color(50, 50, 50, 200));
    healthBackground.setOutlineColor(sf::Color::Black);
    healthBackground.setOutlineThickness(1.0f);
    window.draw(healthBackground);
    
    // 绘制血量
    if (health > 0) {
        float healthPercent = static_cast<float>(health) / maxHealth;
        sf::RectangleShape healthBar(sf::Vector2f(barWidth * healthPercent, barHeight));
        healthBar.setPosition(pos.x - barWidth/2, barY);
        healthBar.setFillColor(sf::Color(255, 50, 50));
        window.draw(healthBar);
    }
    
    // 如果有护盾，绘制护盾条
    if (maxShield > 0 && planeType == PlaneType::HEAVY_INTERCEPTOR) {
        float shieldBarY = barY - 8.0f;
        
        // 护盾条背景
        sf::RectangleShape shieldBackground(sf::Vector2f(barWidth, barHeight));
        shieldBackground.setPosition(pos.x - barWidth/2, shieldBarY);
        shieldBackground.setFillColor(sf::Color(50, 50, 50, 200));
        shieldBackground.setOutlineColor(sf::Color::Black);
        shieldBackground.setOutlineThickness(1.0f);
        window.draw(shieldBackground);
        
        // 绘制护盾量
        if (shield > 0) {
            float shieldPercent = static_cast<float>(shield) / maxShield;
            sf::RectangleShape shieldBar(sf::Vector2f(barWidth * shieldPercent, barHeight));
            shieldBar.setPosition(pos.x - barWidth/2, shieldBarY);
            shieldBar.setFillColor(sf::Color(0, 200, 255));
            window.draw(shieldBar);
        }
    }
}