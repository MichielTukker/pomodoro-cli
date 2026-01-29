#include "PSession.h"

#include <algorithm>
#include <iostream>
#include <CLI11.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include "ftxui/component/component_base.hpp"
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen//color.hpp>

const char* s1 = R"foo(
      __\W/__
    .'.-'|'-.'.
   /           \
   |           |
    \         /
     '-.___.-
)foo";

ftxui::Component create_window(std::string title, ftxui::Component component) {
    return ftxui::Renderer(component, [component, title] {  //
      return ftxui::window(ftxui::text(title), component->Render()) | ftxui::flex;
    });
}

int main(int argc, char **argv) {
  CLI::App app{"Pomodoro timer"};
  using namespace ftxui;
  CLI11_PARSE(app, argc, argv);

  std::vector<PSession> default_sessions = {PSession(50, 10), PSession(25, 5)};
  std::vector<std::string> standard_sessions(default_sessions.size());
  std::ranges::transform(default_sessions, standard_sessions.begin(),
                         [](const PSession session) { return session.to_string(); });

  auto screen = ScreenInteractive::FitComponent();
  int menu_selected = 0;
  auto menu_option = MenuOption({
      .entries = standard_sessions,
      .selected = &menu_selected,
      .on_enter = screen.ExitLoopClosure(),
  });

  auto menu = Menu(menu_option);

    auto info = Renderer([&]() {
        return window(text("Content")| color(Color::Blue), text("Wahtever"));
    });

  auto logo = Renderer([]{return paragraph(s1)| color(Color::Red) | bold;});

  auto window_content = Container::Vertical({
    logo,
    Container::Horizontal({
      create_window("Sessions", menu),
      info
  })
  });

  screen.Loop(window_content);
  return EXIT_SUCCESS;


  return EXIT_SUCCESS;
}