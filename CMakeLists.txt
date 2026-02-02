cmake_minimum_required(VERSION 3.34)
set(CMAKE_CXX_STANDARD 26)
project(pmcli)

include(FetchContent)

FetchContent_Declare(ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v6.1.9  # Replace with a version, tag, or commit hash
)
set(FTXUI_MICROSOFT_TERMINAL_FALLBACK ON)
FetchContent_MakeAvailable(ftxui)


add_executable(pmcli
        src/main.cpp
        src/session.cpp
        src/session.h
        src/utils.h
        src/session_settings.h
        src/utils.cpp
)
target_include_directories(pmcli PRIVATE src)
target_link_libraries(pmcli
        PRIVATE ftxui::screen
        PRIVATE ftxui::dom
        PRIVATE ftxui::component
)


