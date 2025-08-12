#include "Game.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Explosion.h"
#include "ResourceManager.h"
#include "SoundManager.h"
#include "PathUtils.h"
#include <iostream>
#include <map>

Game::Game() 
    : window(sf::VideoMode(600, 1100), "Plane War"),
      collisionHandler(particleSystem, *this) {
    
    window.setFramerateLimit(60);
    
    menu = std::make_unique<Menu>(window);
    
    // 尝试加载系统字体
    fontLoaded = false;
    // 优先尝试加载Noto Sans CJK
    fontLoaded = font.loadFromFile(PathUtils::getFontPath("NotoSansCJK"));
    // 如果失败，尝试加载Droid Sans Fallback
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("DroidSansFallback"));
    }
    // 如果失败，尝试加载DejaVu Sans
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("DejaVuSans"));
    }
    // 如果失败，尝试加载Ubuntu
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("Ubuntu"));
    }
    // 如果失败，尝试加载Nimbus Sans
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("NimbusSans"));
    }
    // 如果失败，尝试加载Windows系统黑体
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("SimHei"));
    }
    // 如果失败，尝试加载Windows系统雅黑
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("MicrosoftYaHei"));
    }
    // 如果都失败，使用默认Arial
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("Arial"));
    }

    if (fontLoaded) {
        scoreText.setFont(font);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
        
        fpsText.setFont(font);
        fpsText.setCharacterSize(20);
        fpsText.setFillColor(sf::Color::Green);
        fpsText.setPosition(10, 40);
        
        waveText.setFont(font);
        waveText.setCharacterSize(20);
        waveText.setFillColor(sf::Color::White);
        waveText.setPosition(250, 10);
    } else {
        std::cerr << "Failed to load any font! Text will not be displayed." << std::endl;
    }
    
    // 使用资源管理器加载背景图片
    auto& rm = ResourceManager::getInstance();
    backgroundSprite.setTexture(rm.getTexture("assets/sprites/bk.png"));
    // 缩放背景以适应窗口宽度
    float scaleX = 600.0f / rm.getTexture("assets/sprites/bk.png").getSize().x;
    backgroundSprite.setScale(scaleX, scaleX);
}

void Game::run() {
    sf::Clock fpsClock;
    int frameCount = 0;
    float fpsUpdateTime = 0.0f;
    float currentFps = 0.0f;
    
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        // 计算FPS
        frameCount++;
        fpsUpdateTime += deltaTime;
        if (fpsUpdateTime >= 1.0f) {
            currentFps = frameCount / fpsUpdateTime;
            frameCount = 0;
            fpsUpdateTime = 0.0f;
            
            if (fontLoaded) {
                fpsText.setString("FPS: " + std::to_string(static_cast<int>(currentFps)));
            }
        }
        
        processEvents();
        update(deltaTime);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (currentState == GameState::MENU || currentState == GameState::PLANE_SELECT) {
            menu->handleEvent(event);
        } else if (currentState == GameState::GAME_OVER) {
            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
                // 任何按键或点击返回菜单
                currentState = GameState::MENU;
                menu->reset();
            }
        } else if (currentState == GameState::PLAYING) {
            if (event.type == sf::Event::KeyPressed) {
                // 按数字键5生成道具
                if (event.key.code == sf::Keyboard::Num5) {
                    // 在屏幕中央生成一个随机类型的道具
                    float x = 300.0f; // 屏幕中央x坐标
                    float y = 550.0f; // 屏幕中央y坐标
                    // 随机生成不同类型的道具
                    int powerUpTypeIndex = rand() % 5;  // 5种道具类型
                    PowerUp::Type powerUpType;
                    switch (powerUpTypeIndex) {
                        case 0:
                            powerUpType = PowerUp::SUPPORT_PLANE;
                            break;
                        case 1:
                            powerUpType = PowerUp::FIRE_RATE_BOOST;
                            break;
                        case 2:
                            powerUpType = PowerUp::MISSILE_BURST;
                            break;
                        case 3:
                            powerUpType = PowerUp::BULLET_SPREAD;
                            break;
                        case 4:
                            powerUpType = PowerUp::DIAGONAL_FIRE;
                            break;
                        default:
                            powerUpType = PowerUp::SUPPORT_PLANE;  // 默认生成辅助机道具
                            break;
                    }
                    powerUps.emplace_back(x, y, powerUpType);
                    std::cout << "生成道具类型: " << powerUpType << std::endl;
                } else {
                    // 按其他数字键生成对应类型的敌机
                    int enemyType = -1;
                    switch (event.key.code) {
                        case sf::Keyboard::Num1:
                            enemyType = 0; // 运输机
                            break;
                        case sf::Keyboard::Num2:
                            enemyType = 1; // 侦察机
                            break;
                        case sf::Keyboard::Num3:
                            enemyType = 2; // 轰炸机
                            break;
                        case sf::Keyboard::Num4:
                            enemyType = 3; // 导弹飞艇
                            break;
                        case sf::Keyboard::Num6:
                            enemyType = 6; // Boss敌机
                            break;
                        case sf::Keyboard::Num7:
                            enemyType = 7; // 防空炮台
                            std::cout << "防空炮台已生成" << std::endl;
                            break;
                        default:
                            break;
                    }
                    if (enemyType != -1) {
                        // 在屏幕上方随机位置生成敌机
                        float x = 50.0f + rand() % 500; // 50-550之间的随机x坐标
                        // 防空炮台从屏幕上方生成
                        float spawnY = (enemyType == 6) ? -200 : (enemyType == 7) ? -50 : -50; // Boss和防空炮台都在屏幕外生成
                        enemies.emplace_back(x, spawnY, enemyType, enemyHealthMultiplier);
                    }
                }
            }
        }
    }
}

void Game::update(float deltaTime) {
    // 更新随机数种子，确保每次生成的敌机位置不同
    static bool seedInitialized = false;
    if (!seedInitialized) {
        srand(static_cast<unsigned int>(time(nullptr)));
        seedInitialized = true;
    }

    
    if (currentState == GameState::MENU || currentState == GameState::PLANE_SELECT) {
        menu->update();
        if (menu->getNextState() == GameState::PLAYING) {
            startNewGame(menu->getSelectedPlane());
        }
        return;
    }
    
    if (currentState == GameState::GAME_OVER) {
        // 在游戏结束状态下，只更新爆炸动画
        for (auto& explosion : explosions) {
            explosion.update(deltaTime);
        }
        explosions.erase(
            std::remove_if(explosions.begin(), explosions.end(),
                [](const Explosion& e) { return e.isFinished(); }),
            explosions.end()
        );
        return;
    }
    
    // 检查玩家是否存活，如果不存活则设置游戏结束状态
    if (!player || !player->isAlive()) {
        currentState = GameState::GAME_OVER;
        return;
    }
    
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    player->update(deltaTime, mousePos, window);
    
    // 更新道具效果持续时间
    updatePowerUpEffects(deltaTime);
    
    // 添加引擎尾焰粒子
    bool isHeavy = player->getType() == PlaneType::HEAVY_INTERCEPTOR;
    particleSystem.addEngineTrail(sf::Vector2f(player->getPosition().x, player->getPosition().y + 20), isHeavy);
    
    if (player->shootCooldown <= 0) {
        // 获取当前射速乘数
        float fireRateMultiplier = getFireRateMultiplier();
        
        // 获取是否应该发射扩散子弹
        bool fireSpread = shouldFireSpread();
        
        // 获取是否应该发射斜方向子弹
        bool fireDiagonal = shouldFireDiagonal();
        
        if (player->canShootDualBullets()) {
            // 重型拦截机发射两行子弹 - 从炮台位置发射
            // 如果有子弹排数翻倍效果，则发射四行子弹
            if (fireSpread) {
                Bullet bullet1(
                    player->getPosition().x - 15,  // 左侧炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet1.setBulletType("enemyBulletImg");
                bullet1.setDamage(player->getDamage());
                playerBullets.push_back(bullet1);
                
                Bullet bullet2(
                    player->getPosition().x - 5,  // 左炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet2.setBulletType("enemyBulletImg");
                bullet2.setDamage(player->getDamage());
                playerBullets.push_back(bullet2);
                
                Bullet bullet3(
                    player->getPosition().x + 5,  // 右炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet3.setBulletType("enemyBulletImg");
                bullet3.setDamage(player->getDamage());
                playerBullets.push_back(bullet3);
                
                Bullet bullet4(
                    player->getPosition().x + 15,  // 右侧炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet4.setBulletType("enemyBulletImg");
                bullet4.setDamage(player->getDamage());
                playerBullets.push_back(bullet4);
            } else {
                Bullet bullet1(
                    player->getPosition().x - 10,  // 左炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet1.setBulletType("enemyBulletImg");
                bullet1.setDamage(player->getDamage());
                playerBullets.push_back(bullet1);
                
                Bullet bullet2(
                    player->getPosition().x + 10,  // 右炮台
                    player->getPosition().y - 15 - 20,  // 炮台位置再向上
                    -500.0f,
                    true
                );
                bullet2.setBulletType("enemyBulletImg");
                bullet2.setDamage(player->getDamage());
                playerBullets.push_back(bullet2);
            }
        } else {
            // 拦截机发射单行子弹 - 从右侧炮台发射
            // 如果有子弹排数翻倍效果，则发射两行子弹
            if (fireSpread) {
                Bullet bullet1(
                    player->getPosition().x + 5,  // 调整后的炮台位置
                    player->getPosition().y - 20,
                    -500.0f,
                    true
                );
                bullet1.setBulletType("lighting_charge");
                bullet1.setDamage(player->getDamage());
                playerBullets.push_back(bullet1);
                
                Bullet bullet2(
                    player->getPosition().x + 15,  // 右侧炮台位置
                    player->getPosition().y - 20,
                    -500.0f,
                    true
                );
                bullet2.setBulletType("lighting_charge");
                bullet2.setDamage(player->getDamage());
                playerBullets.push_back(bullet2);
            } else {
                Bullet bullet(
                    player->getPosition().x + 10,  // 调整后的炮台位置
                    player->getPosition().y - 20,
                    -500.0f,
                    true
                );
                bullet.setBulletType("lighting_charge");
                bullet.setDamage(player->getDamage());
                playerBullets.push_back(bullet);
            }
        }
        
        // 如果有斜方向射击效果，则额外发射斜方向子弹
        if (fireDiagonal) {
            // 发射左上斜方向子弹
            Bullet diagonalBullet1(
                player->getPosition().x - 5,  // 稍微偏左
                player->getPosition().y - 20,
                0.0f,
                true
            );
            diagonalBullet1.setBulletType("enemyBulletImg");  // 使用与正常子弹相同的贴图
            diagonalBullet1.setDamage(1);  // 设置伤害值为1
            diagonalBullet1.setVelocity(-100.0f, -500.0f);  // 左上方向
            playerBullets.push_back(diagonalBullet1);
            
            // 发射右上斜方向子弹
            Bullet diagonalBullet2(
                player->getPosition().x + 5,  // 稍微偏右
                player->getPosition().y - 20,
                0.0f,
                true
            );
            diagonalBullet2.setBulletType("enemyBulletImg");  // 使用与正常子弹相同的贴图
            diagonalBullet2.setDamage(1);  // 设置伤害值为1
            diagonalBullet2.setVelocity(100.0f, -500.0f);  // 右上方向
            playerBullets.push_back(diagonalBullet2);
        }
        
        player->shootCooldown = player->getFireRate() / fireRateMultiplier;  // 应用射速乘数
        player->triggerRecoil();  // 触发后坐力效果
        SoundManager::getInstance().playSound("shoot");
    }
    
    // 改进的敌机生成系统
    waveTimer += deltaTime;
    enemySpawnTimer += deltaTime;
    
    // 根据波次决定生成模式
    if (waveTimer > 10.0f) { // 每10秒换一波
        currentWave++;
        // 每10个波次增加敌人血量倍数
        if (currentWave % 10 == 0) {
            enemyHealthMultiplier += 0.2f; // 每10波次增加20%血量
        }
        waveTimer = 0.0f;
        enemiesInWave = 0;
        
        // 波次越高，生成间隔越短
        spawnInterval = std::max(0.3f, 1.0f - currentWave * 0.05f);
    }
    
    if (enemySpawnTimer > spawnInterval && enemiesInWave < 5 + currentWave) {
        // 分布算法：使用多个通道避免敌机重叠
        const int lanes = 5;
        const float laneWidth = 500.0f / lanes;
        const float baseX = 50.0f;
        
        // 选择一个通道
        int lane = rand() % lanes;
        float x = baseX + lane * laneWidth + (rand() % 20 - 10); // 通道内随机偏移
        
        // 根据波次决定敌机类型
        int enemyType = 0;
        int roll = rand() % 100;
        
        // 测试：在第一波生成Boss
        float spawnY = -50; // 普通敌机初始Y坐标
        if (currentWave > 0 && currentWave % 10 == 0 && enemiesInWave == 0) { // 从第10波开始，每10波出现一只Boss，作为该波次的第一只敌机
            enemyType = 6; // Boss敌机
            spawnY = 100; // 调整Boss初始位置，使其更靠下显示
        } else if (currentWave >= 15 && roll < 5) { // 从第15波开始，5%概率生成防空炮台
            enemyType = 7; // 防空炮台
            spawnY = -50; // 防空炮台从屏幕上方生成
        } else if (currentWave < 3) {
            // 前3波：只出现运输机和侦察机
            enemyType = rand() % 2; // 0和1各50%概率
        } else if (currentWave < 6) {
            // 3-6波：出现轰炸机和直升机
            if (roll < 20) {
                enemyType = 2; // 轰炸机，25%概率
            } else if (roll < 40){
                enemyType = 4; // 直升机，25%概率
            }else if (roll < 70){
                enemyType = 1;//侦察机，25概率
            }else{
                enemyType = 0;//运输机，25概率；
            }
        } else {
            // 6波之后：运输机、侦察机、轰炸机和导弹飞艇，每种概率相同
            if (roll < 20) {
                enemyType = 0; // 运输机，20%概率
            } else if (roll < 40) {
                enemyType = 1; // 侦察机，20%概率
            } else if (roll < 60) {
                enemyType = 2; // 轰炸机，20%概率
            } else if(roll < 80){
                enemyType = 3; // 导弹飞艇，20%概率
            }else{
                enemyType = 4;//直升机，20概率
            }
        }
        
        enemies.emplace_back(x, spawnY, enemyType, enemyHealthMultiplier);
        enemiesInWave++;
        enemySpawnTimer = 0.0f;
    }
    
    for (auto& enemy : enemies) {
            // 更新敌机（包括死亡的敌机）
            enemy.update(deltaTime);
            
            // 只有存活的敌机才进行索敌和射击
            if (!enemy.isDead()) {
                // 更新防空炮台的炮台旋转（如果在索敌范围内）
                if (enemy.getType() == 7 && player) {
                    // 计算敌机与玩家之间的距离
                    sf::Vector2f enemyPos = enemy.getPosition();
                    sf::Vector2f playerPos = player->getPosition();
                    float dx = playerPos.x - enemyPos.x;
                    float dy = playerPos.y - enemyPos.y;
                    float distance = std::sqrt(dx * dx + dy * dy);
                    
                    // 如果玩家在索敌范围内（150像素半径）
                    if (distance <= 150.0f) {
                        enemy.updateTurretRotation(deltaTime, playerPos);
                    }
                }
                
                // 处理敌机射击
                if (enemy.canShoot()) {
                    // 普通子弹
                    auto newBullets = enemy.shoot(deltaTime);
                    // 只在真正发射了子弹时输出
                    if (!newBullets.empty()) {
                        if (enemy.getType() == 4) {
                        } else if (enemy.getType() == 6) {
                            std::cout << "Boss fired spread bullet" << std::endl; // 调试输出
                        }
                        for (auto& bullet : newBullets) {
                            // 如果是导弹，设置目标
                            if (bullet.isMissile()) {
                                bullet.setTarget(player.get());
                            }
                            enemyBullets.push_back(bullet);
                        }
                    }
                    
                    // Boss敌机的激光子弹
                    if (enemy.getType() == 6) {
                        auto laserBullets = enemy.shootLaser();
                        if (!laserBullets.empty()) {
                            std::cout << "Boss fired laser" << std::endl;
                            for (auto& bullet : laserBullets) {
                                enemyBullets.push_back(bullet);
                            }
                        }
                    }
                }
            }
        }
    
    for (auto& bullet : playerBullets) {
        bullet.update(deltaTime);
    }
    
    for (auto& bullet : enemyBullets) {
        bullet.update(deltaTime);
    }
    
    for (auto& explosion : explosions) {
        explosion.update(deltaTime);
    }
    
    particleSystem.update(deltaTime);

    // 更新道具
    for (auto& powerUp : powerUps) {
        powerUp.update(deltaTime);
    }

    // 移除屏幕外或过期的道具
    powerUps.erase(
        std::remove_if(powerUps.begin(), powerUps.end(),
            [](const PowerUp& p) {
                if (p.isExpired()) {
                    return true;
                }
                sf::FloatRect bounds = p.getBounds();
                // 检查是否在屏幕左侧、右侧、顶部或底部之外
                return bounds.left + bounds.width < 0 ||  // 左侧之外
                       bounds.left > 600 ||               // 右侧之外
                       bounds.top + bounds.height < 0 ||  // 顶部之外
                       bounds.top > 1100;                 // 底部之外
            }),
        powerUps.end());
    
    // 移除屏幕外的敌机，但保留刚死亡的敌机一段时间以显示死亡动画
        enemies.erase(
            std::remove_if(enemies.begin(), enemies.end(),
                [](const Enemy& e) {
                    // 如果敌机已经死亡一段时间（例如血量小于等于-10），则移除
                    if (e.isDead() && e.getHealth() <= -10) {
                        return true;
                    }
                    // 移除屏幕外的非死亡敌机
                    return e.isOffScreen() && !e.isDead();
                }),
            enemies.end()
        );
    
    playerBullets.erase(
        std::remove_if(playerBullets.begin(), playerBullets.end(),
            [](const Bullet& b) { return b.isOffScreen() || b.isHit(); }),
        playerBullets.end()
    );
    
    enemyBullets.erase(
        std::remove_if(enemyBullets.begin(), enemyBullets.end(),
            [](const Bullet& b) { return b.isOffScreen() || b.isHit() || b.isExpired(); }),
        enemyBullets.end()
    );
    
    explosions.erase(
        std::remove_if(explosions.begin(), explosions.end(),
            [](const Explosion& e) { return e.isFinished(); }),
        explosions.end()
    );
    
    // 清理已死亡的僚机
    supportPlanes.erase(
        std::remove_if(supportPlanes.begin(), supportPlanes.end(),
            [](const std::unique_ptr<SupportPlane>& plane) {
                return !plane || !plane->isAlive();
            }),
        supportPlanes.end()
    );
    
    // 更新辅助机
    for (auto& supportPlane : supportPlanes) {
        if (supportPlane->isAlive()) {
            supportPlane->update(deltaTime, *player);
        }
    }

    // 处理僚机射击
    for (auto& supportPlane : supportPlanes) {
        if (supportPlane->isAlive()) {
            auto supportBullets = supportPlane->shoot();
            playerBullets.insert(playerBullets.end(), supportBullets.begin(), supportBullets.end());
        }
    }

    // 更新背景滚动
    backgroundY += 100 * deltaTime; // 背景滚动速度
    if (backgroundY > backgroundSprite.getGlobalBounds().height) {
        backgroundY = 0;
    }
    // 更新导弹发射队列
    updateMissileLaunchQueue(deltaTime);
    
    bool gameOver = collisionHandler.handleAllCollisions(
        playerBullets,
        enemyBullets,
        enemies,
        player,
        explosions,
        powerUps,
        score,
        supportPlanes
    );

    if (currentState == GameState::PLAYING && gameOver) {
        currentState = GameState::GAME_OVER;
    }
    
    if (fontLoaded) {
        scoreText.setString("Score: " + std::to_string(score));
    }
}

// handleCollisions方法已迁移到CollisionHandler类中

void Game::render() {
    if (currentState == GameState::MENU || currentState == GameState::PLANE_SELECT) {
        menu->draw();
        return;
    }
    
    window.clear(sf::Color::Black);
    
    // 绘制滚动背景
    backgroundSprite.setPosition(0, backgroundY);
    window.draw(backgroundSprite);
    backgroundSprite.setPosition(0, backgroundY - backgroundSprite.getGlobalBounds().height);
    window.draw(backgroundSprite);
    
    if (currentState == GameState::PLAYING) {
        player->draw(window);

        // 绘制辅助机
        for (auto& supportPlane : supportPlanes) {
            if (supportPlane->isAlive()) {
                supportPlane->render(window);
            }
        }
    }
    
    for (auto& enemy : enemies) {
        enemy.draw(window);
    }
    
    for (auto& bullet : playerBullets) {
        bullet.draw(window);
    }
    
    // 调试：显示子弹数量
    static int frameCount = 0;
    for (auto& bullet : enemyBullets) {
        bullet.draw(window);
    }
    
    for (auto& explosion : explosions) {
        explosion.draw(window);
    }

    // 绘制道具
    for (auto& powerUp : powerUps) {
        powerUp.draw(window);
    }
    
    particleSystem.draw(window);
    
    if (fontLoaded) {
        window.draw(scoreText);
        window.draw(fpsText);
        drawWaveProgress(window);
    }
    
    // 绘制游戏结束画面
    if (currentState == GameState::GAME_OVER) {
        // 半透明黑色遮罩
        sf::RectangleShape overlay(sf::Vector2f(600, 1100));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);
        
        if (fontLoaded) {
            // Game Over 文字
            sf::Text gameOverText;
            gameOverText.setFont(font);
            gameOverText.setString("GAME OVER");
            gameOverText.setCharacterSize(60);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setStyle(sf::Text::Bold);
            
            // 居中显示
            sf::FloatRect textBounds = gameOverText.getLocalBounds();
            gameOverText.setOrigin(textBounds.width / 2, textBounds.height / 2);
            gameOverText.setPosition(300, 400);
            window.draw(gameOverText);
            
            // 最终得分
            sf::Text finalScoreText;
            finalScoreText.setFont(font);
            finalScoreText.setString("Final Score: " + std::to_string(score));
            finalScoreText.setCharacterSize(36);
            finalScoreText.setFillColor(sf::Color::White);
            
            textBounds = finalScoreText.getLocalBounds();
            finalScoreText.setOrigin(textBounds.width / 2, textBounds.height / 2);
            finalScoreText.setPosition(300, 500);
            window.draw(finalScoreText);
            
            // 返回提示
            sf::Text returnText;
            returnText.setFont(font);
            returnText.setString("Press any key to return to menu");
            returnText.setCharacterSize(24);
            returnText.setFillColor(sf::Color(200, 200, 200));
            
            textBounds = returnText.getLocalBounds();
            returnText.setOrigin(textBounds.width / 2, textBounds.height / 2);
            returnText.setPosition(300, 600);
            window.draw(returnText);
        }
    }
    
    window.display();
}

void Game::startNewGame(PlaneType selectedPlane) {
    // 清空所有游戏对象
    enemies.clear();
    playerBullets.clear();
    enemyBullets.clear();
    explosions.clear();
    
    // 重置游戏状态
    score = 0;
    enemySpawnTimer = 0.0f;
    waveTimer = 0.0f;
    currentWave = 0;
    enemiesInWave = 0;
    spawnInterval = 1.0f;
    backgroundY = 0.0f;
    // 清除激活的道具效果
    activeEffects.clear();
    // 清除僚机
    supportPlanes.clear();
    
    
    
    // 创建新的玩家
    player = std::make_unique<Player>(300, 900, selectedPlane);
    
    // 切换到游戏状态
    currentState = GameState::PLAYING;
}

void Game::drawWaveProgress(sf::RenderWindow& window) {
    if (currentState != GameState::PLAYING) return;
    
    // 波次文字
    waveText.setString("Wave " + std::to_string(currentWave + 1));
    window.draw(waveText);
    
    // 进度条背景
    sf::RectangleShape progressBg(sf::Vector2f(200, 20));
    progressBg.setPosition(200, 40);
    progressBg.setFillColor(sf::Color(50, 50, 50, 200));
    progressBg.setOutlineColor(sf::Color(100, 100, 100));
    progressBg.setOutlineThickness(2.0f);
    window.draw(progressBg);
    
    // 进度条填充
    float progress = waveTimer / 10.0f; // 10秒一波
    sf::RectangleShape progressFill(sf::Vector2f(200 * progress, 20));
    progressFill.setPosition(200, 40);
    
    // 渐变色彩：从绿色到黄色到红色
    sf::Color fillColor;
    if (progress < 0.5f) {
        fillColor = sf::Color(0, 255, 0); // 绿色
    } else if (progress < 0.8f) {
        fillColor = sf::Color(255, 255, 0); // 黄色
    } else {
        fillColor = sf::Color(255, 100, 0); // 橙色
    }
    progressFill.setFillColor(fillColor);
    window.draw(progressFill);
    
    // 波次即将结束时的闪烁效果
    if (progress > 0.9f && static_cast<int>(waveTimer * 4) % 2 == 0) {
        progressFill.setFillColor(sf::Color(255, 50, 50)); // 红色闪烁
        window.draw(progressFill);
    }
    
    // 显示剩余时间
    int remainingTime = static_cast<int>(10.0f - waveTimer);
    sf::Text timeText;
    timeText.setFont(font);
    timeText.setString(std::to_string(remainingTime) + "s");
    timeText.setCharacterSize(16);
    timeText.setFillColor(sf::Color::White);
    timeText.setPosition(410, 42);
    window.draw(timeText);
}

void Game::updatePowerUpEffects(float deltaTime) {
    // 更新所有激活的道具效果持续时间
    for (auto it = activeEffects.begin(); it != activeEffects.end();) {
        it->duration -= deltaTime;
        if (it->duration <= 0) {
            // 效果结束，移除它
            it = activeEffects.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::applyPowerUpEffect(PowerUpEffect effect) {
    // 检查效果是否已经激活（除了僚机生成效果）
    if (effect != PowerUpEffect::NONE && effect != PowerUpEffect::MISSILE_BURST) {
        if (isEffectActive(effect)) {
            // 效果已经激活，重置持续时间
            for (auto& effectState : activeEffects) {
                if (effectState.effect == effect) {
                    effectState.duration = effectState.maxDuration;
                    return;
                }
            }
        }
    }
    
    // 添加新效果
    PowerUpEffectState newEffect;
    newEffect.effect = effect;
    newEffect.duration = 20.0f;  // 默认持续20秒
    newEffect.maxDuration = 20.0f;
    
    switch (effect) {
        case PowerUpEffect::FIRE_RATE_BOOST:
            // 射速翻倍效果
            std::cout << "获得射速翻倍效果，持续20秒!" << std::endl;
            activeEffects.push_back(newEffect);
            break;
            
        case PowerUpEffect::MISSILE_BURST:
            // 发射跟踪导弹
            fireMissileBurst();
            break;
            
        case PowerUpEffect::BULLET_SPREAD:
            // 子弹排数翻倍效果
            std::cout << "获得子弹排数翻倍效果，持续20秒!" << std::endl;
            activeEffects.push_back(newEffect);
            break;
            
        case PowerUpEffect::DIAGONAL_FIRE:
            // 斜方向射击效果
            std::cout << "获得斜方向射击效果，持续20秒!" << std::endl;
            activeEffects.push_back(newEffect);
            break;
            
        default:
            break;
    }
}

bool Game::isEffectActive(PowerUpEffect effect) const {
    for (const auto& effectState : activeEffects) {
        if (effectState.effect == effect) {
            return true;
        }
    }
    return false;
}

float Game::getFireRateMultiplier() const {
    // 检查是否有射速翻倍效果
    if (isEffectActive(PowerUpEffect::FIRE_RATE_BOOST)) {
        return 2.0f;  // 射速翻倍
    }
    return 1.0f;  // 正常射速
}

bool Game::shouldFireSpread() const {
    // 检查是否有子弹排数翻倍效果
    return isEffectActive(PowerUpEffect::BULLET_SPREAD);
}

bool Game::shouldFireDiagonal() const {
    // 检查是否有斜方向射击效果
    return isEffectActive(PowerUpEffect::DIAGONAL_FIRE);
}

void Game::fireMissileBurst() {
    // 发射10枚跟踪导弹，每0.1秒发射一个，持续1秒
    if (!player || !player->isAlive()) return;
    
    std::cout << "开始发射10枚跟踪导弹!" << std::endl;
    
    // 安排10枚导弹，每0.1秒发射一枚
    for (int i = 0; i < 10; i++) {
        MissileLaunch launch;
        launch.delay = i * 0.1f;  // 每0.1秒发射一枚
        missileLaunchQueue.push_back(launch);
    }
}

void Game::updateMissileLaunchQueue(float deltaTime) {
    // 更新导弹发射队列
    for (auto it = missileLaunchQueue.begin(); it != missileLaunchQueue.end();) {
        it->delay -= deltaTime;
        if (it->delay <= 0) {
            // 发射导弹，使用玩家当前位置
            if (player && player->isAlive()) {
                sf::Vector2f playerPos = player->getPosition();
                fireSingleMissile(playerPos);
            }
            // 移除已发射的导弹
            it = missileLaunchQueue.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::fireSingleMissile(const sf::Vector2f& position) {
    // 创建跟踪导弹
    Bullet missile(position.x, position.y, -300.0f, true);
    missile.setBulletType("M");  // 设置为导弹类型
    missile.setDamage(5);  // 伤害为5
    missile.setLifetime(5.0f);  // 存活5秒
    
    // 选择未被锁定的目标，优先选择y轴最大的敌人
    Enemy* targetEnemy = nullptr;
    float maxY = -10000.0f;  // 初始化为一个很小的值
    
    // 先收集所有未被锁定的敌人
    std::vector<Enemy*> availableEnemies;
    for (auto& enemy : enemies) {
        if (!enemy.isDead() && !enemy.isOffScreen()) {
            availableEnemies.push_back(&enemy);
        }
    }
    
    // 只有当有可用敌人时才检查锁定状态
    if (!availableEnemies.empty()) {
        // 检查哪些敌人已经被导弹锁定
        for (const auto& bullet : playerBullets) {
            if (bullet.isMissile()) {
                Enemy* enemyTarget = bullet.getEnemyTarget();
                if (enemyTarget) {
                    // 从可用敌人列表中移除已被锁定的敌人
                    auto it = std::find(availableEnemies.begin(), availableEnemies.end(), enemyTarget);
                    if (it != availableEnemies.end()) {
                        availableEnemies.erase(it);
                    }
                }
            }
        }
        
        // 在未被锁定的敌人中，选择y轴最大的敌人
        for (auto* enemy : availableEnemies) {
            sf::Vector2f enemyPos = enemy->getPosition();
            if (enemyPos.y > maxY) {
                maxY = enemyPos.y;
                targetEnemy = enemy;
            }
        }
    }
    
    // 如果找到了目标，则设置为目标
    if (targetEnemy) {
        missile.setTarget(targetEnemy);
    } else {
        // 没有找到目标时，设置导弹直线向前飞行
        // 设置正确的初始方向，避免导弹倒着飞
        missile.setVelocity(0.0f, -300.0f);
        // 设置导弹的初始旋转角度，使其朝上飞行
        missile.setRotation(180.0f);  // 朝上
        // 设置保持初始旋转角度标志
        missile.setKeepInitialRotation(true);
    }
    
    playerBullets.push_back(missile);
}
