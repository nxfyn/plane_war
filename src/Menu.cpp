#include "Menu.h"
#include <cmath>
#include "PathUtils.h"

Menu::Menu(sf::RenderWindow& window) : window(window) {
    // 尝试加载支持中文的字体
    bool fontLoaded = false;
    
#ifdef _WIN32
    // Windows平台优先使用系统自带字体
    // 优先尝试加载Windows系统黑体
    fontLoaded = font.loadFromFile(PathUtils::getFontPath("SimHei"));
    // 如果失败，尝试加载Windows系统雅黑
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("MicrosoftYaHei"));
    }
    // 如果失败，尝试加载默认Arial
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("Arial"));
    }
    // 如果失败，尝试加载Noto Sans CJK
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("NotoSansCJK"));
    }
    // 如果失败，尝试加载Droid Sans Fallback
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("DroidSansFallback"));
    }
#else
    // Linux平台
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
    // 如果失败，尝试加载uming
    if (!fontLoaded) {
        fontLoaded = font.loadFromFile(PathUtils::getFontPath("uming"));
    }
#endif

    if (!fontLoaded) {
        // 字体加载失败，使用默认字体
        // 这里可以添加更多的错误处理逻辑
    }
    
    setupMainMenu();
    setupPlaneSelect();
}

void Menu::setupMainMenu() {
    titleText.setFont(font);
    titleText.setString(L"铁锈战机");
    titleText.setCharacterSize(72);
    titleText.setFillColor(sf::Color(255, 215, 0)); // 金色
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(3);
    titleText.setPosition(150, 200);
    
    startText.setFont(font);
    startText.setString(L"开始游戏");
    startText.setCharacterSize(36);
    startText.setPosition(220, 400);
    
    exitText.setFont(font);
    exitText.setString(L"退出");
    exitText.setCharacterSize(36);
    exitText.setPosition(270, 500);
}

void Menu::setupPlaneSelect() {
    selectTitleText.setFont(font);
    selectTitleText.setString(L"选择你的战机");
    selectTitleText.setCharacterSize(48);
    selectTitleText.setFillColor(sf::Color(255, 215, 0));
    selectTitleText.setOutlineColor(sf::Color::Black);
    selectTitleText.setOutlineThickness(2);
    selectTitleText.setPosition(150, 100);
    
    heavyInterceptorText.setFont(font);
    heavyInterceptorText.setString(L"重型拦截机");
    heavyInterceptorText.setCharacterSize(32);
    heavyInterceptorText.setPosition(200, 250);
    
    heavyDescText.setFont(font);
    heavyDescText.setString(L"高血量 + 护盾\n射速快\n双排子弹\n伤害低");
    heavyDescText.setCharacterSize(20);
    heavyDescText.setFillColor(sf::Color(200, 200, 200));
    heavyDescText.setPosition(200, 300);
    
    interceptorText.setFont(font);
    interceptorText.setString(L"拦截机");
    interceptorText.setCharacterSize(32);
    interceptorText.setPosition(200, 450);
    
    interceptorDescText.setFont(font);
    interceptorDescText.setString(L"中等血量\n射速适中\n单排子弹\n伤害高");
    interceptorDescText.setCharacterSize(20);
    interceptorDescText.setFillColor(sf::Color(200, 200, 200));
    interceptorDescText.setPosition(200, 500);
    
    backText.setFont(font);
    backText.setString(L"返回");
    backText.setCharacterSize(28);
    backText.setPosition(270, 700);
}

void Menu::handleEvent(const sf::Event& event) {
    // 鼠标移动事件
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i mousePos(event.mouseMove.x, event.mouseMove.y);
        
        if (currentState == GameState::MENU) {
            if (startText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                selectedOption = 0;
            } else if (exitText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                selectedOption = 1;
            }
        } else if (currentState == GameState::PLANE_SELECT) {
            if (heavyInterceptorText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                planeSelectOption = 0;
            } else if (interceptorText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                planeSelectOption = 1;
            } else if (backText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                planeSelectOption = 2;
            }
        }
    }
    
    // 鼠标点击事件
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
        
        if (currentState == GameState::MENU) {
            if (startText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                currentState = GameState::PLANE_SELECT;
            } else if (exitText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                window.close();
            }
        } else if (currentState == GameState::PLANE_SELECT) {
            if (heavyInterceptorText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                selectedPlane = PlaneType::HEAVY_INTERCEPTOR;
                nextState = GameState::PLAYING;
            } else if (interceptorText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                selectedPlane = PlaneType::INTERCEPTOR;
                nextState = GameState::PLAYING;
            } else if (backText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                currentState = GameState::MENU;
            }
        }
    }
    
    // 键盘事件保留
    if (event.type == sf::Event::KeyPressed) {
        if (currentState == GameState::MENU) {
            if (event.key.code == sf::Keyboard::Up) {
                selectedOption = (selectedOption - 1 + 2) % 2;
            } else if (event.key.code == sf::Keyboard::Down) {
                selectedOption = (selectedOption + 1) % 2;
            } else if (event.key.code == sf::Keyboard::Return) {
                if (selectedOption == 0) {
                    currentState = GameState::PLANE_SELECT;
                } else {
                    window.close();
                }
            }
        } else if (currentState == GameState::PLANE_SELECT) {
            if (event.key.code == sf::Keyboard::Up) {
                planeSelectOption = (planeSelectOption - 1 + 3) % 3;
            } else if (event.key.code == sf::Keyboard::Down) {
                planeSelectOption = (planeSelectOption + 1) % 3;
            } else if (event.key.code == sf::Keyboard::Return) {
                if (planeSelectOption == 0) {
                    selectedPlane = PlaneType::HEAVY_INTERCEPTOR;
                    nextState = GameState::PLAYING;
                } else if (planeSelectOption == 1) {
                    selectedPlane = PlaneType::INTERCEPTOR;
                    nextState = GameState::PLAYING;
                } else {
                    currentState = GameState::MENU;
                }
            }
        }
    }
}

void Menu::update() {
    // 更新菜单高亮和动画效果
    static float time = 0;
    time += 0.016f; // 约60fps
    
    if (currentState == GameState::MENU) {
        // 选中项放大和颜色变化
        if (selectedOption == 0) {
            startText.setFillColor(sf::Color(255, 255, 100));
            startText.setScale(1.1f + 0.05f * sin(time * 5), 1.1f + 0.05f * sin(time * 5));
            exitText.setFillColor(sf::Color::White);
            exitText.setScale(1.0f, 1.0f);
        } else {
            exitText.setFillColor(sf::Color(255, 255, 100));
            exitText.setScale(1.1f + 0.05f * sin(time * 5), 1.1f + 0.05f * sin(time * 5));
            startText.setFillColor(sf::Color::White);
            startText.setScale(1.0f, 1.0f);
        }
    } else if (currentState == GameState::PLANE_SELECT) {
        // 重置所有选项
        heavyInterceptorText.setFillColor(sf::Color::White);
        heavyInterceptorText.setScale(1.0f, 1.0f);
        interceptorText.setFillColor(sf::Color::White);
        interceptorText.setScale(1.0f, 1.0f);
        backText.setFillColor(sf::Color::White);
        backText.setScale(1.0f, 1.0f);
        
        // 高亮选中项
        if (planeSelectOption == 0) {
            heavyInterceptorText.setFillColor(sf::Color(255, 255, 100));
            heavyInterceptorText.setScale(1.1f + 0.05f * sin(time * 5), 1.1f + 0.05f * sin(time * 5));
        } else if (planeSelectOption == 1) {
            interceptorText.setFillColor(sf::Color(255, 255, 100));
            interceptorText.setScale(1.1f + 0.05f * sin(time * 5), 1.1f + 0.05f * sin(time * 5));
        } else {
            backText.setFillColor(sf::Color(255, 255, 100));
            backText.setScale(1.1f + 0.05f * sin(time * 5), 1.1f + 0.05f * sin(time * 5));
        }
    }
}

void Menu::draw() {
    // 绘制背景渐变
    sf::VertexArray background(sf::Quads, 4);
    background[0].position = sf::Vector2f(0, 0);
    background[0].color = sf::Color(20, 20, 40);
    background[1].position = sf::Vector2f(600, 0);
    background[1].color = sf::Color(20, 20, 40);
    background[2].position = sf::Vector2f(600, 1100);
    background[2].color = sf::Color(40, 40, 80);
    background[3].position = sf::Vector2f(0, 1100);
    background[3].color = sf::Color(40, 40, 80);
    
    window.clear();
    window.draw(background);
    
    if (currentState == GameState::MENU) {
        window.draw(titleText);
        window.draw(startText);
        window.draw(exitText);
    } else if (currentState == GameState::PLANE_SELECT) {
        window.draw(selectTitleText);
        window.draw(heavyInterceptorText);
        window.draw(heavyDescText);
        window.draw(interceptorText);
        window.draw(interceptorDescText);
        window.draw(backText);
    }
    
    window.display();
}

void Menu::reset() {
    currentState = GameState::MENU;
    nextState = GameState::MENU;
    selectedOption = 0;
    planeSelectOption = 0;
}