#include <cstdlib>
#include <iostream>
#include <print>
#include <fstream>
#include <array>
#include <stdexcept>
#include <unordered_map>
#include "spu.h"

int main() {
  std::fstream file("src/tests/1st.chase");
  std::string str, tmp;
  while (getline(file, tmp)) {str+=tmp; str+='\n';}
  std::println("[chaser] spinning up..."); 
  std::println("source: \n{}", str);
  std::println("out: \n{}", chaser::spu::strip_comments(str));
  chaser::spu::lexer lex;
  std::unordered_map<std::string, uint64_t> specials;
  std::vector<std::string> pred = {"std", "io", "regset", "self"};
  for (auto& d : pred) {
    std::print("[chaser] registring entry \"{}\"... ", d);
    auto e = lex.register_entry(d); 
    if (e < 0) {std::println("[FAIL] [err {}]", e); std::abort();}
    e = lex.find_lentry(d);
    if (e < 0) {std::println("[FAIL] [err {}]", e); std::abort();}
    std::println("[OK!] val: {}", e);
    specials.insert_or_assign(d, e);
  }
}
