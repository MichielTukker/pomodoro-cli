cmake_minimum_required(VERSION 3.30)
set(CMAKE_CXX_STANDARD 26)
project(pmcli)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# Dependencies
#-----------------------------------
FetchContent_Declare(ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v6.1.9  # Replace with a version, tag, or commit hash
)
set(FTXUI_MICROSOFT_TERMINAL_FALLBACK ON)
FetchContent_MakeAvailable(ftxui)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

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
        src/NotificationBase.h
        src/AudioNotification.cpp
        src/AudioNotification.h
        src/BellNotification.h
)
target_include_directories(pmcli_core PUBLIC src)
target_link_libraries(pmcli_core
        PUBLIC ftxui::screen
        PUBLIC ftxui::dom
        PUBLIC ftxui::component
        PUBLIC SFML::Audio
)

add_executable(pmcli src/main.cpp)
target_link_libraries(pmcli PRIVATE pmcli_core)

add_custom_target(copy_assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_LIST_DIR}/assets ${CMAKE_CURRENT_BINARY_DIR}/assets
)
add_dependencies(pmcli copy_assets)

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


