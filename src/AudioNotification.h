//
// Created by tukker on 9-2-2026.
//

#ifndef PMCLI_AUDIONOTIFICATION_H
#define PMCLI_AUDIONOTIFICATION_H

#include "NotificationBase.h"
#include <SFML/Audio.hpp>
#include <thread>

class AudioNotification : public NotificationBase {
public:
  explicit AudioNotification(const std::string &filename);
  ~AudioNotification() override = default;
  void play() override;

private:
  void play_sound(const std::stop_token& token);
  sf::SoundBuffer buffer;
  std::jthread audio_thread;
};

#endif // PMCLI_AUDIONOTIFICATION_H
