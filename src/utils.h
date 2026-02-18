//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_UTILS_H
#define PMCLI_UTILS_H

#include <ftxui/component/component.hpp>
#include <string>

ftxui::Component create_window(const std::string &title,
                               const ftxui::Component &component);

#endif // PMCLI_UTILS_H
