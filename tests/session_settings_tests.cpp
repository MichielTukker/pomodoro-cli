// tests/SessionSettingsTests.cpp
#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <string>

#include "session_settings.h"

TEST_CASE("session_settings computes work and break durations in seconds", "[session_settings]")
{
    using namespace std::chrono;

    session_settings s{25, 5, "classic"};
    REQUIRE(s.worktime == 25);
    REQUIRE(s.breaktime == 5);

    REQUIRE(s.work_duration_ == duration_cast<seconds>(minutes(25)));
    REQUIRE(s.break_duration_ == duration_cast<seconds>(minutes(5)));
}

TEST_CASE("session_settings::to_string returns expected format", "[session_settings]")
{
    session_settings s{50, 10, "long"};
    REQUIRE(s.to_string() == "50 / 10 split");
}

TEST_CASE("default_sessions looks sane", "[session_settings]")
{
    REQUIRE(!default_sessions.empty());

    for (const auto& s : default_sessions)
    {
        REQUIRE(s.worktime > 0);
        REQUIRE(s.breaktime > 0);
        REQUIRE(s.work_duration_.count() > 0);
        REQUIRE(s.break_duration_.count() > 0);
        REQUIRE_FALSE(s.description.empty());
        REQUIRE_FALSE(s.to_string().empty());
    }
}
