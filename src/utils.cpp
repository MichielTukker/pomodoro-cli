//
// Created by tukker on 29-1-2026.
//

#include "utils.h"
#include "ftxui/component/component_base.hpp"
#include <ftxui/dom/elements.hpp>

ftxui::Component create_window(std::string title, ftxui::Component component)
{
    return ftxui::Renderer(component, [component, title]
    {
        return ftxui::window(ftxui::text(title), component->Render()) | ftxui::flex;
    });
}
