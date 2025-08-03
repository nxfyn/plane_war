#include "SoundManager.h"
#include <iostream>

SoundManager::SoundManager() {
    // 预分配一些声音对象供复用
    sounds.resize(10);
    loadSounds();
}

void SoundManager::loadSounds() {
    // 创建简单的程序化音效
    // 由于没有音频文件，我们暂时创建占位符
    // 在实际游戏中，这里会加载 .wav 或 .ogg 文件
    
    // 示例：soundBuffers["shoot"].loadFromFile("assets/sounds/shoot.wav");
    // 示例：soundBuffers["explosion"].loadFromFile("assets/sounds/explosion.wav");
    // 示例：soundBuffers["hit"].loadFromFile("assets/sounds/hit.wav");
}

void SoundManager::playSound(const std::string& soundName) {
    auto it = soundBuffers.find(soundName);
    if (it == soundBuffers.end()) {
        // 音效不存在，暂时忽略
        return;
    }
    
    // 使用循环缓冲区来复用声音对象
    sounds[currentSound].setBuffer(it->second);
    sounds[currentSound].play();
    
    currentSound = (currentSound + 1) % sounds.size();
}

void SoundManager::setVolume(float volume) {
    for (auto& sound : sounds) {
        sound.setVolume(volume);
    }
}