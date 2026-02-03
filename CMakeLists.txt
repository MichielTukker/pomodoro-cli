cmake_minimum_required(VERSION 3.34)
set(CMAKE_CXX_STANDARD 26)
project(pmcli)

include(FetchContent)

# Dependencies
#-----------------------------------
FetchContent_Declare(ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v6.1.9  # Replace with a version, tag, or commit hash
)
set(FTXUI_MICROSOFT_TERMINAL_FALLBACK ON)
FetchContent_MakeAvailable(ftxui)

FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)
#-----------------------------------

add_library(pmcli_core
        src/session.cpp
        src/session.h
        src/session_settings.h
        src/utils.cpp
        src/utils.h
)
target_include_directories(pmcli_core PUBLIC src)
target_link_libraries(pmcli_core
        PUBLIC ftxui::screen
        PUBLIC ftxui::dom
        PUBLIC ftxui::component
)

add_executable(pmcli src/main.cpp)
target_link_libraries(pmcli PRIVATE pmcli_core)

enable_testing()
add_executable(pmcli_tests
        tests/pomodoro_session_tests.cpp
        tests/session_settings_tests.cpp
        tests/window_rendering_tests.cpp
)
target_link_libraries(pmcli_tests
        PRIVATE pmcli_core
        PRIVATE Catch2::Catch2WithMain
)
target_compile_definitions(pmcli_tests PRIVATE PMCLI_TESTING)

include(CTest)
include(Catch)
catch_discover_tests(pmcli_tests)


