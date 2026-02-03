//
// Created by tukker on 29-1-2026.
//

#include "session.h"

#include <format>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

#include "utils.h"

#include <iostream>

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
        breaktime_left_ = std::chrono::duration_cast<std::chrono::seconds>(session_settings_.break_duration_);
        breaktime_left_ratio_ = 1.0;
    }
    else if (session_status == SESSION_STATUS::BREAK)
    {
        breaktime_left_ = std::chrono::duration_cast<std::chrono::seconds>(
            session_settings_.work_duration_ - time_elapsed);
        breaktime_left_ratio_ = static_cast<double>(worktime_left_.count()) / static_cast<double>(session_settings_.
            work_duration_.count());
        worktime_left_ = std::chrono::seconds::zero();
        worktime_left_ratio_ = 0.0;
    }
    else
    {
        worktime_left_ = std::chrono::minutes::zero();
        breaktime_left_ = std::chrono::minutes::zero();
        breaktime_left_ratio_ = 1.0;
        worktime_left_ratio_ = 1.0;
    }
    if (worktime_left_ < std::chrono::seconds(1))
        session_status = SESSION_STATUS::BREAK;

    if (worktime_left_ < std::chrono::seconds(1) && breaktime_left_ < std::chrono::seconds(1))
        session_status = SESSION_STATUS::OFF;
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
                    text(std::format("Work time left: {:%M minutes %S seconds}",
                                     worktime_left_)),
                    text(std::format("Break time left: {:%M minutes %S seconds}",
                                     breaktime_left_))
                }),
                separator(),
                vbox({
                    hbox({
                        gaugeRight(static_cast<float>(worktime_left_ratio_)) | color(Color::SlateBlue1) | flex,
                        text("50%") | align_right
                    }),
                    gaugeRight(breaktime_left_ratio_) | color(Color::RoyalBlue1) | flex_grow
                }) | size(WIDTH, GREATER_THAN, 20)
            }));
    });

    auto window_content = Container::Vertical({logo, ui_section});

    // window_content |= CatchEvent([&](Event event) -> bool {
    //     if (event == Event::Character('q')) {
    //       _screen.ExitLoopClosure();
    //       return true;
    //     }
    //     return false;
    // });

    Loop loop(&_screen, window_content);
    while (!loop.HasQuitted())
    {
        update_session_status();
        _screen.PostEvent(ftxui::Event::Custom);
        loop.RunOnce();
        std::this_thread::sleep_for(std::chrono::milliseconds(timestep_));
    }
}

void PomodoroSession::start()
{
    session_part_starttime_ = std::chrono::system_clock::now();
    session_status = SESSION_STATUS::WORKING;
}
