#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>

class SoundManager {
public:
    static SoundManager& getInstance() {
        static SoundManager instance;
        return instance;
    }
    
    void playSound(const std::string& soundName);
    void setVolume(float volume);
    
private:
    SoundManager();
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;
    
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;
    std::vector<sf::Sound> sounds;
    size_t currentSound = 0;
    
    void loadSounds();
};