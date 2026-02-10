//
// Created by tukker on 9-2-2026.
//

#include "AudioNotification.h"
#include <SFML/Audio.hpp>
#include <filesystem>
#include <thread>

AudioNotification::AudioNotification(const std::string& filename)
{
    // check if filename exists
    if (!std::filesystem::exists(filename))
    {
        throw std::runtime_error("File does not exist: " + filename);
    }
    if (!buffer.loadFromFile(filename))
    {
        throw std::runtime_error("Failed to load sound file: " + filename);
    }
}

void AudioNotification::play() const
{
    sf::Sound sound(buffer);
    sound.setLooping(false);
    sound.play();
    while (sound.getStatus() == sf::SoundSource::Status::Playing)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
