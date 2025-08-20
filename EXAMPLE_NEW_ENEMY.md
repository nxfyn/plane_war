# 示例：添加新的敌人类型

这个示例将指导您如何在飞机大战游戏中添加一个新的敌人类型。通过这个示例，您将更好地理解项目的代码结构和扩展方法。

## 1. 创建新的敌人类型

首先，我们需要在`src/Enemy.h`中添加新的敌人类型枚举：

```cpp
// 在Enemy.h文件中找到枚举定义，添加新的类型
enum class EnemyType {
    BASIC,        // 基础敌人
    SCOUT,        // 侦察机
    INTERCEPTOR,  // 拦截机
    BOMBER,       // 轰炸机
    TRANSPORT,    // 运输机
    FIREBEE,      // 火蜂无人机
    HELICOPTER,   // 直升机
    MISSILE_AIRSHIP, // 导弹飞艇
    AMPHIBIOUS,   // 两栖战机
    EXPERIMENTAL_DROPSHIP, // 实验运输船
    BOSS,         // Boss
    CUSTOM        // 新的自定义敌人类型
};
```

## 2. 实现新的敌人行为

在`src/Enemy.cpp`中，我们需要添加新的敌人类型的行为实现。找到`update`函数中的switch语句，添加新的case：

```cpp
void Enemy::update(float deltaTime, const Player& player) {
    switch (type) {
        case EnemyType::BASIC:
            // 基础敌人行为
            position.y += speed * deltaTime;
            break;
            
        case EnemyType::SCOUT:
            // 侦察机行为
            position.y += speed * deltaTime * 0.8f;
            // 左右移动
            position.x += sin(position.y * 0.01f) * 50 * deltaTime;
            break;
            
        // ... 其他敌人类型的实现 ...
        
        case EnemyType::CUSTOM:
            // 自定义敌人行为
            // 向下移动
            position.y += speed * deltaTime;
            // 圆形运动
            position.x += cos(position.y * 0.02f) * 30 * deltaTime;
            // 周期性射击
            shootTimer -= deltaTime;
            if (shootTimer <= 0) {
                shootTimer = 1.5f; // 每1.5秒射击一次
                // 创建子弹
                Bullet bullet(position.x, position.y + 20, 200.0f, false);
                bullets.push_back(bullet);
            }
            break;
    }
    
    // 更新子弹
    for (auto it = bullets.begin(); it != bullets.end();) {
        it->update(deltaTime);
        if (it->getPosition().y > 1100) {
            it = bullets.erase(it);
        } else {
            ++it;
        }
    }
    
    // 更新动画帧
    animationTimer += deltaTime;
    if (animationTimer > 0.1f) {
        currentFrame = (currentFrame + 1) % 4;
        animationTimer = 0.0f;
    }
}
```

## 3. 设置新敌人的属性

在`src/Enemy.cpp`中找到`Enemy`构造函数，为新敌人类型设置属性：

```cpp
Enemy::Enemy(EnemyType type, float x, float y) : type(type), position(x, y), speed(100.0f), health(1), animationTimer(0.0f), currentFrame(0), shootTimer(0.0f) {
    switch (type) {
        case EnemyType::BASIC:
            speed = 100.0f;
            health = 1;
            break;
            
        case EnemyType::SCOUT:
            speed = 120.0f;
            health = 1;
            break;
            
        // ... 其他敌人类型的属性设置 ...
        
        case EnemyType::CUSTOM:
            speed = 80.0f; // 较慢的移动速度
            health = 3;    // 3点血量
            shootTimer = 1.5f; // 初始射击计时器
            break;
    }
    
    // 加载纹理
    loadTexture();
}
```

## 4. 加载新敌人的纹理

在`src/Enemy.cpp`中找到`loadTexture`函数，为新敌人类型加载纹理：

```cpp
void Enemy::loadTexture() {
    std::string texturePath;
    switch (type) {
        case EnemyType::BASIC:
            texturePath = "assets/sprites/Scouts/base.png";
            break;
            
        case EnemyType::SCOUT:
            texturePath = "assets/sprites/Scouts/base.png";
            break;
            
        // ... 其他敌人类型的纹理路径 ...
        
        case EnemyType::CUSTOM:
            texturePath = "assets/sprites/Interceptors/interceptor.png"; // 使用拦截机的纹理作为示例
            break;
    }
    
    texture = ResourceManager::getInstance().getTexture(texturePath);
    sprite.setTexture(texture);
    
    if (texture.getSize().x > 0) {
        // 设置初始帧
        sprite.setTextureRect(sf::IntRect(0, 0, texture.getSize().x / 4, texture.getSize().y));
    }
}
```

## 5. 生成新的敌人

在`src/Game.cpp`中找到敌人的生成逻辑，添加新敌人类型的生成：

```cpp
void Game::spawnEnemy() {
    // 随机选择敌人类型
    int enemyType = rand() % 12; // 现在有12种敌人类型
    
    EnemyType type;
    switch (enemyType) {
        case 0:
            type = EnemyType::BASIC;
            break;
        case 1:
            type = EnemyType::SCOUT;
            break;
        // ... 其他敌人类型的case ...
        case 11:
            type = EnemyType::CUSTOM; // 新的自定义敌人类型
            break;
        default:
            type = EnemyType::BASIC;
            break;
    }
    
    // 随机生成位置
    float x = rand() % 500 + 50;
    float y = -50.0f;
    
    // 创建敌人
    enemies.emplace_back(type, x, y);
}
```

## 6. 调整平衡性

为了让新敌人类型更有趣，您可能需要调整游戏的平衡性，例如：

1. 调整新敌人的分值
2. 调整生成频率
3. 调整血量和速度
4. 添加特殊效果

## 总结

通过这个示例，您学会了如何：

1. 添加新的敌人类型枚举
2. 实现新的敌人行为逻辑
3. 设置敌人属性
4. 加载纹理资源
5. 生成新的敌人类型

这个过程展示了项目的模块化设计和可扩展性。您可以使用类似的方法添加新的道具、武器、玩家飞机类型等。