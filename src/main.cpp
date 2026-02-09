#include "../cmake-build-release-visual-studio/_deps/ftxui-src/include/ftxui/dom/take_any_args.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "session.h"

#include <CLI11.hpp>

#include "AudioNotification.h"

int main(int argc, char** argv)
{
    CLI::App app{"Pomodoro timer"};

    int work_duration{1};
    int break_duration{1};
    app.add_option("work", work_duration, "Work duration");
    app.add_option("break", break_duration, "Break duration");
    CLI11_PARSE(app, argc, argv);

    auto screen = ftxui::ScreenInteractive::FitComponent();
    const auto notification = AudioNotification("assets/sample.wav");
    PomodoroSession session({work_duration, break_duration, "CLI session"}, screen, notification);
    session.start();
    session.render_screen();

    return EXIT_SUCCESS;
}
