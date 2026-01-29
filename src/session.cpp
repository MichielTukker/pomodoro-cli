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
using namespace ftxui;
using namespace std::chrono_literals;

std::string session_data::to_string() const {
  return std::format("{} / {} split", worktime, breaktime);
}

void PomodoroSession::render_screen() {
  auto start_work = std::chrono::system_clock::now();
  auto start_break = std::chrono::system_clock::now();
  auto work_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::minutes(_session_data.worktime));
  auto break_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::minutes(_session_data.breaktime));
  auto logo = Renderer(
      [] { return paragraph(header_txt) | color(Color::MagentaLight) | bold; });

  auto ui_section = Renderer([&]() {
    std::chrono::milliseconds worktime_elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now() - start_work);
    float ratio_work = static_cast<float>(worktime_elapsed.count()) /
                        static_cast<float>(work_duration.count());
    if (ratio_work < 0.9999)
      start_break = std::chrono::system_clock::now();

    std::chrono::milliseconds breaktime_elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now() - start_break);

    float ratio_break = static_cast<float>(breaktime_elapsed.count()) /
                         static_cast<float>(break_duration.count());

    auto remaining_work = std::chrono::duration_cast<std::chrono::minutes>(
        work_duration - worktime_elapsed);
    auto remaining_break = std::chrono::duration_cast<std::chrono::minutes>(
        break_duration - breaktime_elapsed);

    return window(
        text("Pomodoro Session") | bold | color(Color::Blue),
        hbox({vbox({text(std::format("Work time left: {} minutes",
                                     remaining_work)),
                    text(std::format("Break time left: {} minutes",
                                     remaining_break))}),
              separator(),
              vbox({gauge(ratio_work) | flex | color(Color::MagentaLight),
                    gauge(ratio_break) | flex | color(Color::BlueViolet)})}));
  });

  auto window_content = Container::Vertical({logo, ui_section});

  _screen.Loop(window_content);

  // run_session("Work!", Color::Blue, _session_data.worktime);
  // run_session("Break!", Color::Green, _session_data.breaktime);
}
