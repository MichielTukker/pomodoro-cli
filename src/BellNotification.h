//
// Created by tukker on 9-2-2026.
//

#ifndef PMCLI_BELLNOTIFICATION_H
#define PMCLI_BELLNOTIFICATION_H

#include <iostream>
#include "NotificationBase.h"

class BellNotification : public NotificationBase
{
public:
    void play() const override
    {
        std::cout << "\a";
    }
};

#endif //PMCLI_BELLNOTIFICATION_H
