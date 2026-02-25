//
// Created by tukker on 9-2-2026.
//

#include "AudioNotification.h"
#include <SFML/Audio.hpp>
#include <filesystem>
#include <stop_token>
#include <thread>

using std::stop_token;

AudioNotification::AudioNotification(const std::string &filename) {
  // check if filename exists
  if (!std::filesystem::exists(filename)) {
    throw std::runtime_error("File does not exist: " + filename);
  }
  if (!buffer.loadFromFile(filename)) {
    throw std::runtime_error("Failed to load sound file: " + filename);
  }
}

void AudioNotification::play() {
  if (audio_thread.joinable()) {
    auto source = audio_thread.get_stop_source();
    source.request_stop();
    audio_thread.join();
  }
  audio_thread =
      std::jthread([&]() { play_sound(audio_thread.get_stop_token()); });
}

void AudioNotification::play_sound(const stop_token &token) {
  sf::Sound sound(buffer);
  sound.setLooping(false);
  sound.play();
  while ((sound.getStatus() == sf::SoundSource::Status::Playing) &&
         !token.stop_requested()) {
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
}
