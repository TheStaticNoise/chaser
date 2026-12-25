#pragma once

#include <print>
#include <cstdint>
#include <cstddef>
#include <string>
#include "tokens.h"
#include "lex.h"

namespace chaser::spu {
  static std::string strip_comments(std::string& source) {
    std::string res;
    bool armed = false;
    bool skipnl = false;
    bool skipnx = false;
    char quote = 0;
    for (char d : source) {
      if (skipnx) {res.push_back(d); skipnx = false; continue;}
      if (skipnl) {if (d == '\n') {skipnl = false; res.push_back(' '); res.push_back(d);} continue;}
      if (armed && !quote && d == '/') {res.pop_back(); skipnl = true; continue;} // thats a comment
      armed = false;
      if (d == '/') {armed = true;}
      if (d == '\\') {skipnx = true;}
      if (d == '"' || d == '\'') {if (quote == d) quote = 0; else if (quote == 0) quote = d;}
      res.push_back(d);
    }
    return res;
  }
}
