//
// Created by tukker on 29-1-2026.
//

#include "PSession.h"

#include <format>
std::string PSession::to_string() const {
  return std::format("{} / {} split", worktime, breaktime);
}