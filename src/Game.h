#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Explosion.h"
#include "GameState.h"
#include "Menu.h"
#include "Particle.h"
#include "PowerUp.h"
#include "CollisionHandler.h"
#include "SupportPlane.h"

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void handleCollisions();
    void startNewGame(PlaneType selectedPlane);
    
    sf::RenderWindow window;
    sf::Clock clock;
    
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<SupportPlane>> supportPlanes;
    std::vector<Enemy> enemies;
    std::vector<Bullet> playerBullets;
    std::vector<Bullet> enemyBullets;
    std::vector<Explosion> explosions;
    ParticleSystem particleSystem;
    std::vector<PowerUp> powerUps;
    CollisionHandler collisionHandler;
    
    float enemySpawnTimer = 0.0f;
    float waveTimer = 0.0f;
    int currentWave = 0;
    int enemiesInWave = 0;
    float spawnInterval = 1.0f;
    int score = 0;
    
    sf::Font font;
    sf::Text scoreText;
    sf::Text fpsText;
    sf::Text waveText;
    bool fontLoaded = false;
    
    void drawWaveProgress(sf::RenderWindow& window);
    
    sf::Sprite backgroundSprite;
    float backgroundY = 0.0f;
    
    GameState currentState = GameState::MENU;
    std::unique_ptr<Menu> menu;
};