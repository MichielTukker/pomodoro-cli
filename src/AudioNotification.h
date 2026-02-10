//
// Created by tukker on 9-2-2026.
//

#ifndef PMCLI_AUDIONOTIFICATION_H
#define PMCLI_AUDIONOTIFICATION_H

#include "NotificationBase.h"
#include <SFML/Audio.hpp>

class AudioNotification : public NotificationBase
{
public:
    explicit AudioNotification(const std::string& filename);
    ~AudioNotification() override = default;
    void play() const override;

private:
    sf::SoundBuffer buffer;
};


#endif //PMCLI_AUDIONOTIFICATION_H
