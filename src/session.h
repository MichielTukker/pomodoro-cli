//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_PSESSION_H
#define PMCLI_PSESSION_H
#include "ftxui/component/screen_interactive.hpp"

#include <string>
#include <utility>

#include "session_settings.h"
#include "NotificationBase.h"


static const char* header_txt = R"foo(
$$$$$$$\                                          $$\
$$  __$$\                                         $$ |
$$ |  $$ | $$$$$$\  $$$$$$\$$$$\   $$$$$$\   $$$$$$$ | $$$$$$\   $$$$$$\   $$$$$$\
$$$$$$$  |$$  __$$\ $$  _$$  _$$\ $$  __$$\ $$  __$$ |$$  __$$\ $$  __$$\ $$  __$$\
$$  ____/ $$ /  $$ |$$ / $$ / $$ |$$ /  $$ |$$ /  $$ |$$ /  $$ |$$ |  \__|$$ /  $$ |
$$ |      $$ |  $$ |$$ | $$ | $$ |$$ |  $$ |$$ |  $$ |$$ |  $$ |$$ |      $$ |  $$ |
$$ |      \$$$$$$  |$$ | $$ | $$ |\$$$$$$  |\$$$$$$$ |\$$$$$$  |$$ |      \$$$$$$  |
\__|       \______/ \__| \__| \__| \______/  \_______| \______/ \__|       \______/
)foo";

enum class SESSION_STATUS
{
    OFF, WORKING, BREAK
};

class PomodoroSession
{
public:
    PomodoroSession(session_settings data, ftxui::ScreenInteractive& screen, const NotificationBase& notification) :
        session_settings_(std::move(data)),
        _screen(screen), notification_(notification)
    {
        std::ranges::transform(default_sessions, std::back_inserter(standard_sessions),
                               [](const session_settings& session) { return session.to_string(); });
    };
    void update_session_status();
    void render_screen();
    void start();

#ifdef PMCLI_TESTING
    // Test-only accessors/mutators (compiled only for the test target)
    SESSION_STATUS _test_status() const { return session_status; }
    std::chrono::seconds _test_work_left() const { return worktime_left_; }
    std::chrono::seconds _test_break_left() const { return breaktime_left_; }
    double _test_work_ratio() const { return worktime_left_ratio_; }
    double _test_break_ratio() const { return breaktime_left_ratio_; }

    void _test_set_status(SESSION_STATUS s) { session_status = s; }
    void _test_set_start_time(std::chrono::time_point<std::chrono::system_clock> t) { session_part_starttime_ = t; }
#endif

private:
    void send_notification() const;
    session_settings session_settings_;
    ftxui::ScreenInteractive& _screen;
    int timestep_ = 40; //ms
    int update_interval = 5; //update every n loops
    SESSION_STATUS session_status = SESSION_STATUS::OFF;
    double worktime_left_ratio_ = 0.0;
    double breaktime_left_ratio_ = 0.0;
    std::chrono::seconds worktime_left_ = std::chrono::seconds::zero();
    std::chrono::seconds breaktime_left_ = std::chrono::seconds::zero();
    std::vector<std::string> standard_sessions;
    std::chrono::time_point<std::chrono::system_clock> session_part_starttime_;
    const NotificationBase& notification_;
};


#endif // PMCLI_PSESSION_H
