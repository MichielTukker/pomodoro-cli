//
// Created by tukker on 9-2-2026.
//

#ifndef PMCLI_NOTIFICATIONBASE_H
#define PMCLI_NOTIFICATIONBASE_H


class NotificationBase
{
public:
    virtual ~NotificationBase() = default;
    virtual void play() const =0;
};


#endif //PMCLI_NOTIFICATIONBASE_H