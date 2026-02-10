// tests/test_pomodoro_session.cpp
#include <catch2/catch_test_macros.hpp>

#include <chrono>

#include "NotificationBase.h"
#include "session.h"

//dummy class for fake notification
class DummyNotification : public NotificationBase
{
    void play() const override
    {
    }
};

TEST_CASE("PomodoroSession::start sets status to WORKING", "[PomodoroSession]")
{
    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    session_settings settings{1, 1, "test"};
    const auto notify = DummyNotification();
    PomodoroSession session{settings, screen, notify};

    session.start();

    REQUIRE(session._test_status() == SESSION_STATUS::WORKING);
}

TEST_CASE("update_session_status while WORKING decreases work time left and sets break to full", "[PomodoroSession]")
{
    using namespace std::chrono;

    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    session_settings settings{1, 1, "test"}; // 60s/60s
    const auto notify = DummyNotification();
    PomodoroSession session{settings, screen, notify};
    session.start();

    session._test_set_status(SESSION_STATUS::WORKING);
    session._test_set_start_time(system_clock::now() - seconds(10)); // simulate 10 seconds elapsed

    session.update_session_status();

    REQUIRE(session._test_status() == SESSION_STATUS::WORKING);

    // allow small jitter because now() is called inside update_session_status()
    REQUIRE(session._test_work_left() <= seconds(50));
    REQUIRE(session._test_work_left() >= seconds(49));
    REQUIRE(session._test_work_ratio() <= 1.0);
    REQUIRE(session._test_work_ratio() >= 0.75);

    REQUIRE(session._test_break_left() == settings.break_duration_);
    REQUIRE(session._test_break_ratio() == 1.0);
}

TEST_CASE("WORKING transitions to BREAK when work time is finished", "[PomodoroSession]")
{
    using namespace std::chrono;

    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    session_settings settings{1, 1, "test"};
    const auto notify = DummyNotification();
    PomodoroSession session{settings, screen, notify};

    session._test_set_status(SESSION_STATUS::WORKING);
    session._test_set_start_time(system_clock::now() - seconds(61)); // exceed 60s work duration

    session.update_session_status();

    REQUIRE(session._test_status() == SESSION_STATUS::BREAK);
    REQUIRE(session._test_work_left() < seconds(1));
}

TEST_CASE("OFF resets ratios to 1.0 and time left to zero", "[PomodoroSession]")
{
    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    session_settings settings{1, 1, "test"};
    const auto notify = DummyNotification();
    PomodoroSession session{settings, screen, notify};
    session.start();

    session._test_set_status(SESSION_STATUS::OFF);
    session.update_session_status();

    REQUIRE(session._test_status() == SESSION_STATUS::OFF);
    REQUIRE(session._test_work_left() == std::chrono::seconds::zero());
    REQUIRE(session._test_break_left() == std::chrono::seconds::zero());
    REQUIRE(session._test_work_ratio() == 0.0);
    REQUIRE(session._test_break_ratio() == 0.0);
}
