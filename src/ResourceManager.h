#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
#include <memory>
#include "PathUtils.h"

class ResourceManager {
public:
    static ResourceManager& getInstance() {
        static ResourceManager instance;
        return instance;
    }
    
    sf::Texture& getTexture(const std::string& filename) {
        // 标准化路径
        std::string normalizedPath = PathUtils::normalizePath(filename);
        
        auto it = textures.find(normalizedPath);
        if (it != textures.end()) {
            return it->second;
        }
        
        // 加载新纹理
        sf::Texture& texture = textures[normalizedPath];
        if (!texture.loadFromFile(normalizedPath)) {
            // 如果加载失败，创建一个默认纹理
            sf::Image img;
            img.create(32, 32, sf::Color::Magenta);
            texture.loadFromImage(img);
        }
        return texture;
    }
    
    sf::Texture& getTextureRect(const std::string& filename, int x, int y, int w, int h) {
        // 标准化路径
        std::string normalizedPath = PathUtils::normalizePath(filename);
        
        std::string key = normalizedPath + "_" + std::to_string(x) + "_" + std::to_string(y) + "_" + std::to_string(w) + "_" + std::to_string(h);
        auto it = textures.find(key);
        if (it != textures.end()) {
            return it->second;
        }
        
        // 加载新纹理区域
        sf::Texture& texture = textures[key];
        if (!texture.loadFromFile(normalizedPath, sf::IntRect(x, y, w, h))) {
            // 如果加载失败，创建一个默认纹理
            sf::Image img;
            img.create(w, h, sf::Color::Magenta);
            texture.loadFromImage(img);
        }
        return texture;
    }
    
private:
    ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    
    std::unordered_map<std::string, sf::Texture> textures;
};