//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_PSESSION_H
#define PMCLI_PSESSION_H
#include "ftxui/component/screen_interactive.hpp"

#include <string>

#include "session_data.h"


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

class PomodoroSession {
  public:
  PomodoroSession(const session_data &data, ftxui::ScreenInteractive& screen): _session_data(data), _screen(screen) {
    std::ranges::transform(default_sessions, std::back_inserter(standard_sessions),
                           [](const session_data &session) { return session.to_string(); });

  };

  void run_session(std::string title, ftxui::Color title_color, int duration_minutes);
  void reset_screen() const;
  void render_screen();

private:
  session_data _session_data;
  ftxui::ScreenInteractive& _screen;
  std::vector<std::string> standard_sessions;
};


#endif // PMCLI_PSESSION_H
