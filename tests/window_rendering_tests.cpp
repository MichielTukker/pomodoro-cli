// tests/UtilsTests.cpp
#include <catch2/catch_test_macros.hpp>

#include <string>

#include "utils.h"

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

namespace
{
    std::string RenderToString(const ftxui::Element& elem)
    {
        // Render an Element to a string without needing an interactive screen/loop.
        ftxui::Element element = elem;
        auto screen = ftxui::Screen::Create(ftxui::Dimension::Fit(element));
        Render(screen, element);
        return screen.ToString();
    }
} // namespace

TEST_CASE("create_window returns a renderer component and includes the title in output", "[utils]")
{
    using namespace ftxui;

    auto inner = Renderer([] { return text("Inner content"); });
    auto wrapped = create_window("My Title", inner);

    REQUIRE(wrapped != nullptr);

    auto out = RenderToString(wrapped->Render());
    REQUIRE(out.find("My Title") != std::string::npos);
    REQUIRE(out.find("Inner content") != std::string::npos);
}

TEST_CASE("create_window works with an empty title", "[utils]")
{
    using namespace ftxui;

    auto inner = Renderer([] { return text("X"); });
    auto wrapped = create_window("", inner);

    REQUIRE(wrapped != nullptr);

    auto out = RenderToString(wrapped->Render());
    REQUIRE(out.find('X') != std::string::npos);
}
