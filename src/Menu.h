#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"

class Menu {
public:
    Menu(sf::RenderWindow& window);
    
    void handleEvent(const sf::Event& event);
    void update();
    void draw();
    
    GameState getNextState() const { return nextState; }
    PlaneType getSelectedPlane() const { return selectedPlane; }
    void reset();
    
private:
    sf::RenderWindow& window;
    sf::Font font;
    
    // 主菜单
    sf::Text titleText;
    sf::Text startText;
    sf::Text exitText;
    int selectedOption = 0;
    
    // 飞机选择
    sf::Text selectTitleText;
    sf::Text heavyInterceptorText;
    sf::Text interceptorText;
    sf::Text heavyDescText;
    sf::Text interceptorDescText;
    sf::Text backText;
    
    GameState currentState = GameState::MENU;
    GameState nextState = GameState::MENU;
    PlaneType selectedPlane = PlaneType::HEAVY_INTERCEPTOR;
    int planeSelectOption = 0;
    
    void setupMainMenu();
    void setupPlaneSelect();
};