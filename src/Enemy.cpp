#define _USE_MATH_DEFINES
#include "Enemy.h"
#include "ResourceManager.h"
#include <iostream>
#include <cmath>
#include <cstdlib> // 用于rand()
#include <ctime>   // 用于srand()

Enemy::Enemy(float x, float y, int type, float healthMultiplier) : type(type) {
    // 使用资源管理器加载敌机图片
    auto& rm = ResourceManager::getInstance();
    
    switch(type) {
        case 0: // 运输机
            sprite.setTexture(rm.getTexture("assets/sprites/transport/dropship.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/transport/dropship_shadow.png"));
            break;
        case 1: // 侦察机
            sprite.setTexture(rm.getTexture("assets/sprites/Scouts/base.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/Scouts/base_shadow.png"));
            break;
        case 2: // 轰炸机
            sprite.setTexture(rm.getTexture("assets/sprites/bomber/base.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/bomber/base_shadow.png"));
            break;
        case 3: // 导弹飞艇
            sprite.setTexture(rm.getTexture("assets/sprites/Missile airship/body.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/Missile airship/body_shadow.png"));
            break;
        case 4: // 直升机
            sprite.setTexture(rm.getTexture("assets/sprites/helicopter/helicopter.png"));
            // 直升机没有阴影图片，使用主体图片作为阴影
            shadowSprite.setTexture(rm.getTexture("assets/sprites/helicopter/helicopter.png"));
            // 加载直升机螺旋桨纹理
            bladesSprite.setTexture(rm.getTexture("assets/sprites/helicopter/helicopter_blades.png"));
            break;
        case 5: // 测试用子弹敌机  《已无用》
            sprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/hhh/enemyBulletImg.png"));
            break;
        case 6: // Boss敌机
            sprite.setTexture(rm.getTexture("assets/sprites/firebee/body.png"));
            // 参照直升机阴影生成方式
            shadowSprite.setTexture(rm.getTexture("assets/sprites/firebee/body.png"));
            shadowSprite.setColor(sf::Color(30, 30, 30, 100)); // 淡黑色阴影
            leftTurretSprite.setTexture(rm.getTexture("assets/sprites/firebee/small_laser_turret.png"));
            rightTurretSprite.setTexture(rm.getTexture("assets/sprites/firebee/small_laser_turret.png"));
            break;
        case 7: // 防空炮台
            // 加载基座纹理
            turretBaseSprite.setTexture(rm.getTexture("assets/sprites/anti/turret_base.png"));
            // 加载炮台纹理
            turretTopSprite.setTexture(rm.getTexture("assets/sprites/anti/anti_air_top.png"));
            // 加载死亡时的基座纹理
            turretBaseDeadSprite.setTexture(rm.getTexture("assets/sprites/anti/turret_base_dead.png"));
            // 设置基座纹理到sprite（用于正常显示）
            sprite.setTexture(rm.getTexture("assets/sprites/anti/turret_base.png"));
            break;
        default:
            sprite.setTexture(rm.getTexture("assets/sprites/transport/dropship.png"));
            shadowSprite.setTexture(rm.getTexture("assets/sprites/transport/dropship_shadow.png"));
    }
    sprite.setPosition(x, y);
    
    // 根据图片大小设置中心点
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 设置阴影中心点
    bounds = shadowSprite.getLocalBounds();
    shadowSprite.setOrigin(bounds.width / 2, bounds.height / 2);
    
    // 设置防空炮台基座和炮台的中心点和位置
    if (type == 7) { // 防空炮台
        // 设置基座中心点和位置
        bounds = turretBaseSprite.getLocalBounds();
        turretBaseSprite.setOrigin(bounds.width / 2, bounds.height / 2);
        turretBaseSprite.setPosition(x, y);
        
        // 设置炮台中心点和位置
        bounds = turretTopSprite.getLocalBounds();
        turretTopSprite.setOrigin(bounds.width / 2, bounds.height / 2);
        turretTopSprite.setPosition(x, y - 10); // 炮台稍微向上偏移
        
        // 设置死亡贴图的中心点和位置
        bounds = turretBaseDeadSprite.getLocalBounds();
        turretBaseDeadSprite.setOrigin(bounds.width / 2, bounds.height / 2);
        turretBaseDeadSprite.setPosition(x, y);
    }
    
    // 设置炮塔中心点和位置（如果是Boss）
    if (type == 6) { // Boss敌机
        bounds = leftTurretSprite.getLocalBounds();
        leftTurretSprite.setOrigin(bounds.width / 2, bounds.height / 2);
        leftTurretSprite.setPosition(x - 55, y + 45);  // 调整炮塔位置：再扩大间隔4像素，左侧左移2像素
            
            bounds = rightTurretSprite.getLocalBounds();
            rightTurretSprite.setOrigin(bounds.width / 2, bounds.height / 2);
            rightTurretSprite.setPosition(x - 25, y + 45);  // 调整炮塔位置：再扩大间隔4像素，右侧右移2像素
    }
    
    // 根据敌机类型设置不同的缩放
    float scale = 1.0f;
    if (type == 0) scale = 1.2f;
    else if (type ==2 ) scale = 1.4f;
    else if (type == 3) scale = 1.2f; // 导弹飞艇缩小
    else if (type == 4) scale = 1.2f; // 直升机
    else if (type == 5) scale = 3.0f; // 子弹敌机放大
    else if (type == 6) scale = 2.0f; // Boss敌机放大
    else if (type == 7) scale = 1.5f; // 防空炮台放大
    sprite.setScale(scale, scale);
    shadowSprite.setScale(scale, scale);
    
    // 设置防空炮台的缩放
    if (type == 7) {
        turretBaseSprite.setScale(scale, scale);
        turretTopSprite.setScale(scale, scale);
        turretBaseDeadSprite.setScale(scale, scale);
    }
    
    // 设置直升机螺旋桨的缩放和中心点
    if (type == 4) { // 直升机
        bladesSprite.setScale(scale, scale);
        // 设置螺旋桨中心点
        bounds = bladesSprite.getLocalBounds();
        bladesSprite.setOrigin(bounds.width / 2, bounds.height / 2);
    }
    
    if (type == 6) {
        leftTurretSprite.setScale(2.5f, 2.5f);  // 进一步增大炮台尺寸
        rightTurretSprite.setScale(2.5f, 2.5f);  // 进一步增大炮台尺寸
    }
    
    // 阴影透明度
    if (type == 4) {
        // 直升机阴影设为淡黑色
        shadowSprite.setColor(sf::Color(30, 30, 30, 100));
    } else if (type == 7) {
        // 防空炮台阴影设为淡黑色
        shadowSprite.setColor(sf::Color(30, 30, 30, 100));
    } else {
        shadowSprite.setColor(sf::Color(30, 30, 30, 100)); // 淡黑色阴影
    }
    
    switch(type) {
        case 0:
            speed = 200.0f;
            health = static_cast<int>(std::round(4 * healthMultiplier));
            maxHealth = health;
            scoreValue = 10;
            break;
        case 1:
            speed = 350.0f;
            health = static_cast<int>(std::round(2 * healthMultiplier));
            maxHealth = health;
            scoreValue = 20;
            break;
        case 2:
            speed = 120.0f;
            health = static_cast<int>(std::round(9 * healthMultiplier));
            maxHealth = health;
            scoreValue = 30;
            break;
        case 3: // 导弹飞艇
            speed = 150.0f; // 较慢
            health = static_cast<int>(std::round(6 * healthMultiplier));
            maxHealth = health;
            scoreValue = 50;
            fireRate = 3.5f; // 3秒射击一次
            shootCooldown = 2.0f; // 初次射击提前0.8秒
            break;
        case 4: // 直升机
            speed = 95.0f; // 很慢
            health = static_cast<int>(std::round(3 * healthMultiplier));
            maxHealth = health;
            scoreValue = 40;
            fireRate = 2.5f; // 0.8秒射击一次
            shootCooldown = 1.5f; // 减少初始射击延迟
            break;
        case 5: // 子弹敌机（测试用）
            speed = 400.0f; // 快速
            health = static_cast<int>(std::round(1 * healthMultiplier)); // 一击就死
            maxHealth = health;
            scoreValue = 2; // 打爆子弹得2分
            break;
        case 6: // Boss敌机
            speed = 50.0f; // 非常慢
            health = static_cast<int>(std::round(99 * healthMultiplier)); // 高生命值
            maxHealth = health;
            scoreValue = 500; // 高分值
            fireRate = 0.15f; // 0.1秒发射一次扩散子弹
            laserFireRate = 1.2f; // 减慢攻击间隔，0.7秒发射一次激光
            shootCooldown = 1.0f; // 初次射击延迟1秒
            laserCooldown = 0.5f; // 初次激光射击延迟0.5秒
            bulletCounter = 0; // 初始化子弹计数器
            burstCooldown = 0.0f; // 初始化爆发冷却
            movingRight = true; // 初始化移动方向
            reachedPosition = false; // 初始化位置状态
            break;
        case 7: // 防空炮台
            speed = 50.0f; // 以50的速度向下移动
            health = static_cast<int>(std::round(15 * healthMultiplier)); // 高生命值
            maxHealth = health;
            scoreValue = 100; // 高分值
            fireRate = 2.0f; // 2秒射击一次
            shootCooldown = 1.0f; // 初次射击延迟1秒
            break;
    }
}

void Enemy::update(float deltaTime) {
    // 如果是Boss敌机，更新动画和后坐力
    if (type == 6) {
        updateAnimation(deltaTime);
        updateRecoil(deltaTime);
        
        // 更新激光冷却
        if (laserCooldown > 0) {
            laserCooldown -= deltaTime;
        }
    }
    
    if (type == 6) {
        // Boss敌机移动逻辑
        // 使用实例变量而非静态变量
        // bool movingRight = true;
        // bool reachedPosition = false;
        sf::Vector2f pos = sprite.getPosition();
        
        if (!reachedPosition) {
            // 从屏幕外移动到指定位置
            if (pos.y < 150) {
                // 缓慢向下移动
                sprite.move(0, speed * deltaTime);
            } else {
                // 到达指定位置
                sprite.setPosition(pos.x, 150);
                reachedPosition = true;
            }
        } else {
            // 左右移动逻辑
            if (movingRight) {
                sprite.move(speed * deltaTime, 0);
                if (pos.x > 550) movingRight = false;
            } else {
                sprite.move(-speed * deltaTime, 0);
                if (pos.x < 50) movingRight = true;
            }
        }
    } else if (type == 7) {
        // 防空炮台以50的速度向下移动（即使是死亡状态也要继续移动）
        sprite.move(0, speed * deltaTime);
    } else if (!isDead()) {
        // 其他敌机正常向下移动（死亡后停止移动）
        sprite.move(0, speed * deltaTime);
    }
    
    // 直升机螺旋桨旋转动画
    if (type == 4) {
        bladeRotation += 360.0f * deltaTime; // 每秒旋转360度
        if (bladeRotation >= 360.0f) {
            bladeRotation -= 360.0f;
        }
        bladesSprite.setRotation(bladeRotation);
    }
    
    sf::Vector2f pos = sprite.getPosition();
    shadowSprite.setPosition(pos.x + 15, pos.y + 15);  // 阴影偏移
    
    // 更新防空炮台位置
    if (type == 7) {
        turretBaseSprite.setPosition(pos.x, pos.y);
        turretTopSprite.setPosition(pos.x, pos.y - 10); // 炮台稍微向上偏移
        turretBaseDeadSprite.setPosition(pos.x, pos.y); // 死亡贴图位置
    }
    
    // 更新直升机螺旋桨位置
    if (type == 4) {
        bladesSprite.setPosition(pos.x, pos.y - 5); // 螺旋桨位置稍微向上偏移
    }
    
    // 更新射击冷却
    if ((type == 3 || type == 4 || type == 6 || type == 7) && shootCooldown > 0) {
        shootCooldown -= deltaTime;
    }
    
    // 更新炮塔位置（如果是Boss）
    if (type == 6) {
        leftTurretSprite.setPosition(pos.x - 55, pos.y + 45 + recoilAmount * (leftTurretActive ? -1 : 0));
            rightTurretSprite.setPosition(pos.x - 25, pos.y + 45 + recoilAmount * (leftTurretActive ? 0 : -1));
    }
}

void Enemy::draw(sf::RenderWindow& window) {
    // 先绘制阴影
    window.draw(shadowSprite);
    
    // 绘制主体或防空炮台
    if (type == 7) {
        // 绘制防空炮台
        if (health <= 0) {
            // 如果敌机死亡，绘制死亡贴图
            window.draw(turretBaseDeadSprite); // 绘制死亡贴图
        } else {
            // 如果敌机存活，绘制正常贴图
            window.draw(turretBaseSprite); // 绘制基座
            window.draw(turretTopSprite);  // 绘制炮台
        }
    } else {
        // 绘制其他敌机主体
        window.draw(sprite);
    }
    
    // 绘制直升机螺旋桨
    if (type == 4) {
        window.draw(bladesSprite);
    }
    
    // 如果是Boss，绘制炮塔
    if (type == 6) {
        window.draw(leftTurretSprite);
        window.draw(rightTurretSprite);
    }

    // 绘制血条
    drawHealthBar(window);
}

bool Enemy::isOffScreen() const {
    return sprite.getPosition().y > 1150;
}

void Enemy::takeDamage(int damage) {
    health -= damage;
    // 如果敌机已经死亡，继续减少血量以标记死亡时间
    if (health <= 0) {
        health -= damage;
    }
}

std::vector<Bullet> Enemy::shoot(float deltaTime) {
    std::vector<Bullet> bullets;
    
    if (type == 3 && shootCooldown <= 0) {
            sf::Vector2f pos = sprite.getPosition();
            // 随机选择左侧或右侧导弹舱
            bool leftSide = rand() % 2 == 0;
            float xOffset = leftSide ? -25.0f : 25.0f;
            Bullet bullet(pos.x + xOffset, pos.y + 10, 300.0f, false); // 从侧面稍微向前发射
            bullet.setBulletType("M"); // 使用M.png子弹
            bullet.setLifetime(4.0f); // 设置导弹生命周期为4秒
            bullets.push_back(bullet);
            shootCooldown = fireRate;
        } else if (type == 4 && shootCooldown <= 0) {
            // 直升机：发射正常子弹
            sf::Vector2f pos = sprite.getPosition();
            // 从机头正中间发射子弹
            Bullet bullet(pos.x, pos.y + 20, 0.0f, false); // 调整发射位置
            bullet.setBulletType("M2");  // 使用M2.png子弹
            // 设置子弹速度向下
            bullet.setVelocity(0.0f, 300.0f);// 增加子弹速度
            bullet.setLifetime(3.0f); // 设置直升机子弹生命周期为3秒
            bullets.push_back(bullet);
            shootCooldown = fireRate; // 重置冷却时间
        } else if (type == 6) {
                // 检查是否处于爆发冷却状态
                if (burstCooldown > 0) {
                    burstCooldown -= deltaTime;
                } else if (shootCooldown <= 0) {
                    // Boss敌机：从前端中间发射单颗随机角度子弹
                    sf::Vector2f pos = sprite.getPosition();

                    // 从飞机前端中间位置发射（考虑2帧并排图片，调整X坐标）
                    sf::Vector2f spreadPos = pos;
                    float frameWidth = sprite.getTexture()->getSize().x / 2;
                    spreadPos.x -= frameWidth / 2 + 20; // 额外向左偏移20像素
                    spreadPos.y += 40; // 向下偏移40像素

                    // 随机角度（-25到25度之间）
                    float randomAngle = (rand() % 51) - 25.0f; // 生成-25到25之间的随机角度
                    float radAngle = randomAngle * M_PI / 180.0f;

                    // 计算速度分量（确保子弹向下移动）
                    float speedX = std::sin(radAngle) * 350.0f;
                    float speedY = std::abs(std::cos(radAngle) * 350.0f); // 确保Y速度为正

                    // 创建单颗子弹
                    Bullet bullet(spreadPos.x, spreadPos.y, 0.0f, false);
                    bullet.setBulletType("M3"); // 使用M3.png子弹

                    // 设置子弹速度
                    bullet.setVelocity(speedX, speedY);
                    
                    bullet.setLifetime(2.5f); // 设置Boss子弹生命周期为2.5秒
                    
                    bullets.push_back(bullet);
                    // std::cout << "Boss fired spread bullet: " << spreadPos.x << ", " << spreadPos.y << std::endl; // 调试输出
                    
                    // 增加子弹计数
                    bulletCounter++;
                    
                    // 重置射击冷却
                    shootCooldown = fireRate;

                    // 每发射12次后，停止3秒
                    if (bulletCounter >= 12) {
                        burstCooldown = 3.0f; // 停止3秒
                        bulletCounter = 0; // 重置计数器
                    }
                }
        } else if (type == 7 && shootCooldown <= 0) {
            // 防空炮台：发射跟踪导弹
            sf::Vector2f pos = sprite.getPosition();
            
            // 从炮台位置发射导弹
            Bullet bullet(pos.x, pos.y - 10, 0.0f, false); // 从炮台位置发射
            bullet.setBulletType("M"); // 使用M.png子弹
            bullet.setLifetime(5.0f); // 设置导弹生命周期为5秒
            
            // 设置更快的导弹速度
            bullet.setVelocity(0.0f, 400.0f); // 更快的速度
            
            bullets.push_back(bullet);
            shootCooldown = fireRate;
        }
    
    return bullets;
}

std::vector<Bullet> Enemy::shootLaser() {
    std::vector<Bullet> bullets;
    
    if (type == 6 && laserCooldown <= 0) {
        
        // 交替激活炮塔
        sf::Vector2f turretPos;
        if (leftTurretActive) {
            turretPos = leftTurretSprite.getPosition();
        } else {
            turretPos = rightTurretSprite.getPosition();
        }

        // 创建激光子弹
        Bullet bullet(turretPos.x, turretPos.y, 0.0f, false);
        bullet.setBulletType("laser"); // 使用激光类型
        bullet.setDamage(1);
        // 设置激光子弹向下移动
        bullet.setVelocity(0.0f, 800.0f);
        bullets.push_back(bullet);
        
        // 触发后坐力
        recoilAmount = 5.0f;
        recoilTimer = 0.2f;
        
        // 切换炮塔
        leftTurretActive = !leftTurretActive;
        
        laserCooldown = laserFireRate; // 重置冷却时间
    }
    
    return bullets;
}

void Enemy::updateAnimation(float deltaTime) {
    // 帧动画更新
    frameTimer += deltaTime;
    if (frameTimer >= 0.1f) { // 每0.1秒切换一帧
        currentFrame = (currentFrame + 1) % 2;
        frameTimer = 0.0f;
    }
    
    // 设置当前帧
    sf::IntRect frameRect;
    frameRect.width = sprite.getTexture()->getSize().x / 2;
    frameRect.height = sprite.getTexture()->getSize().y;
    frameRect.left = currentFrame * frameRect.width;
    frameRect.top = 0;
    sprite.setTextureRect(frameRect);
    
    // 同步更新阴影帧
    shadowSprite.setTextureRect(frameRect);
}

void Enemy::updateRecoil(float deltaTime) {
    if (recoilTimer > 0) {
        recoilTimer -= deltaTime;
        // 加快后坐力恢复速度
            recoilAmount *= 0.95f;
    } else {
        recoilAmount = 0.0f;
    }
}

void Enemy::updateTurretRotation(float deltaTime, const sf::Vector2f& targetPos) {
    if (type != 7) return; // 只对防空炮台生效
    
    // 计算目标角度
    sf::Vector2f pos = sprite.getPosition();
    float dx = targetPos.x - pos.x;
    float dy = targetPos.y - (pos.y - 10); // 考虑炮台偏移
    float targetRotation = std::atan2(dy, dx) * 180.0f / M_PI + 90.0f; // 转换为角度并调整方向
    
    // 平滑旋转到目标角度
    float angleDiff = targetRotation - turretRotation;
    
    // 标准化角度差到[-180, 180]范围
    while (angleDiff > 180.0f) angleDiff -= 360.0f;
    while (angleDiff < -180.0f) angleDiff += 360.0f;
    
    // 旋转速度
    float rotationSpeed = 90.0f * deltaTime; // 每秒最多旋转90度
    
    // 根据角度差调整旋转
    if (std::abs(angleDiff) <= rotationSpeed) {
        turretRotation = targetRotation;
    } else {
        turretRotation += (angleDiff > 0 ? rotationSpeed : -rotationSpeed);
    }
    
    // 标准化炮台旋转角度到[0, 360]范围
    while (turretRotation >= 360.0f) turretRotation -= 360.0f;
    while (turretRotation < 0.0f) turretRotation += 360.0f;
    
    // 应用旋转到炮台精灵
    turretTopSprite.setRotation(turretRotation);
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