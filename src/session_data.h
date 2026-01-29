//
// Created by tukker on 29-1-2026.
//

#ifndef PMCLI_SESSION_DATA_H
#define PMCLI_SESSION_DATA_H

#include <string>

struct session_data {
  session_data(const int worktime, const int breaktime,
               const std::string &description)
      : worktime(worktime), breaktime(breaktime), description(description) {};
  std::string to_string() const;
  int worktime;
  int breaktime;
  std::string description;
};

const std::vector<session_data> default_sessions = {
    session_data(50, 10, "Long session, good for coding or other brain-work"),
    session_data(45, 15, "Bit shorter session, longer break"),
    session_data(25, 5, "Short session, short break"),
    session_data(10, 5,"Short session, good for activities")
};

#endif // PMCLI_SESSION_DATA_H
