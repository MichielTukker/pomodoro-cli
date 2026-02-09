//
// Created by tukker on 29-1-2026.
//

#include "session.h"

#include <format>
#include <iostream>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

#include "ftxui/component/loop.hpp"
using namespace ftxui;
using namespace std::chrono_literals;


std::string session_settings::to_string() const
{
    return std::format("{} / {} split", worktime, breaktime);
}

void PomodoroSession::update_session_status()
{
    auto time_elapsed = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now() - session_part_starttime_);
    if (session_status == SESSION_STATUS::WORKING)
    {
        worktime_left_ = std::chrono::duration_cast<std::chrono::seconds>(
            session_settings_.work_duration_ - time_elapsed);
        worktime_left_ratio_ = static_cast<double>(worktime_left_.count()) / static_cast<double>(session_settings_.
            work_duration_.count());
        if (worktime_left_ < std::chrono::seconds(1))
        {
            send_notification();
            session_status = SESSION_STATUS::BREAK;
            session_part_starttime_ = std::chrono::system_clock::now();
            worktime_left_ = std::chrono::seconds::zero();
            worktime_left_ratio_ = 0.0;
        }
    }
    else if (session_status == SESSION_STATUS::BREAK)
    {
        breaktime_left_ = std::chrono::duration_cast<std::chrono::seconds>(
            session_settings_.break_duration_ - time_elapsed);
        breaktime_left_ratio_ = static_cast<double>(breaktime_left_.count()) / static_cast<double>(session_settings_.
            break_duration_.count());
        if (breaktime_left_ < std::chrono::seconds(1))
        {
            session_status = SESSION_STATUS::OFF;
            send_notification();
            worktime_left_ = std::chrono::seconds::zero();
            breaktime_left_ = std::chrono::seconds::zero();
            breaktime_left_ratio_ = 0.0;
            worktime_left_ratio_ = 0.0;
        }
    }
    else if (session_status == SESSION_STATUS::OFF)
    {
        worktime_left_ = std::chrono::seconds::zero();
        breaktime_left_ = std::chrono::seconds::zero();
        breaktime_left_ratio_ = 0.0;
        worktime_left_ratio_ = 0.0;
    }
}

void PomodoroSession::render_screen()
{
    auto logo = Renderer(
        [] { return paragraph(header_txt) | color(Color::MagentaLight) | bold; });

    auto ui_section = Renderer([&]()
    {
        return window(
            text("Pomodoro Session") | bold | color(Color::Blue),
            hbox({
                vbox({
                    filler(),
                    text(std::format("Work time left: {:%M min %S sec}",
                                     worktime_left_)),
                    text(std::format("Break time left: {:%M min %S sec}",
                                     breaktime_left_))
                }),
                separator(),
                vbox({
                    gaugeRight(static_cast<float>(worktime_left_ratio_)) | color(Color::SlateBlue1) | flex,
                    gaugeRight(static_cast<float>(breaktime_left_ratio_)) | color(Color::RoyalBlue1) | flex
                }) | flex
            }));
    });

    auto window_content = Container::Vertical({logo, ui_section});
    Loop loop(&_screen, window_content);
    while (!loop.HasQuitted())
    {
        update_session_status();
        _screen.PostEvent(ftxui::Event::Custom);
        loop.RunOnce();
        std::this_thread::sleep_for(std::chrono::milliseconds(timestep_));
        if (session_status == SESSION_STATUS::OFF)
            break;
    }
}

void PomodoroSession::start()
{
    session_status = SESSION_STATUS::WORKING;
    session_part_starttime_ = std::chrono::system_clock::now();
    worktime_left_ = session_settings_.work_duration_;
    breaktime_left_ = session_settings_.break_duration_;
    worktime_left_ratio_ = 1.0;
    breaktime_left_ratio_ = 1.0;
}

void PomodoroSession::send_notification() const
{
    notification_.play();
}
