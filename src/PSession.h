//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_PSESSION_H
#define PMCLI_PSESSION_H
#include <string>

struct PSession {
  PSession(const int worktime, const int breaktime): worktime(worktime), breaktime(breaktime) {};
  std::string to_string() const;
  const int worktime;
  const int breaktime;
};

#endif // PMCLI_PSESSION_H
