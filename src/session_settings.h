//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_SESSION_SETTINGS_H
#define PMCLI_SESSION_SETTINGS_H

#include <string>
#include <chrono>
#include <utility>
#include <vector>

struct session_settings
{
    session_settings(const int worktime, const int breaktime,
                     std::string  description)
        : worktime(worktime), breaktime(breaktime), description(std::move(description))
    {
        work_duration_ = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::minutes(worktime));
        break_duration_ = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::minutes(breaktime));
    };
    [[nodiscard]] std::string to_string() const;

    int worktime;
    int breaktime;
    std::chrono::seconds work_duration_{};
    std::chrono::seconds break_duration_{};
    std::string description;
};

const std::vector<session_settings> default_sessions = {
    session_settings(50, 10, "Long session, good for coding or other brain-work"),
    session_settings(45, 15, "Bit shorter session, longer break"),
    session_settings(25, 5, "Short session, short break"),
    session_settings(10, 5, "Short session, good for activities")
};

#endif // PMCLI_SESSION_SETTINGS_H
