#pragma once

#include <vector>
#include <print>
#include <exception>
#include <stdexcept>
#include <cstdint>
#include <cstddef>
#include <string>
#include "tokens.h"
#include "lex.h"

#if __cplusplus < 202302L
#error "require C++ 23!"
#endif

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
  class lexer {
    private:
      dvcc::lex_managed instance;
      dvcc::lex_managed_linearID linear;
      dvcc::lex_compiled comp;
      dvcc::lex_hashmap hm;
      int8_t errcode;
    public:
      lexer() {
        instance = dvcc::lex_createmanaged();
        linear = dvcc::lex_new_mlinearID();
        for (auto& entry : vocab) {if (lex_register_entry(&instance, entry.iden, static_cast<uint64_t>(entry.tok))) {throw std::runtime_error("lexer init vocab");}}
        comp = lex_compile_vocab(&instance);
        if (comp.errcode) throw std::runtime_error("lexer compile vocab");
        hm = lex_create_hashmap(&comp, 512);
        if (hm.errcode) throw std::runtime_error("lexer create hashmap");
      }
      inline uint64_t register_entry(std::string& entry) {
        return lex_mlinear_pushback(&linear, entry.data());
      }
      inline uint64_t find_lentry(std::string& entry) {
        return lex_mlinear_search(&linear, entry.data(), entry.size());
      }
      std::vector<dvcc::lex_token> lex(std::string& src) {
        size_t err;
        auto cvec = dvcc::lex(src.data(), &hm, src.size(), &linear, &err);
        if (err) throw std::runtime_error("lexer lex generic error");
        if (cvec.size==0) return {};
        auto* tokens = static_cast<dvcc::lex_token*>(cvec.data);
        return {tokens, tokens + cvec.size};
      }
  };
}
