#include "Game.h"
#include "ResourceManager.h"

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