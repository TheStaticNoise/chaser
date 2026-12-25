#pragma once

#include <cstdint>

namespace chaser {
  enum class tokens: uint16_t {
    none,
    define,
    bin,
    pin,
    use,
    module,
    cmov,
    lor, 
    land,
    lxor,
    lnand,
    lnot,
    lnor,
    comma,
    semicol,
    col,
    eq,
    dot,
    std,
    self,
    route,
    descriptor, // ->
    lbracket,
    rbracket,
    lparen,
    rparen,
    langle,
    rangle,
    lcurly, 
    rcurly
  };
  struct entry {
    const char* iden;
    tokens tok;
  };

  static entry list[] {
    {"define", tokens::define},
    {"bin", tokens::bin},
    {"pin", tokens::pin},
    {"use", tokens::use},
    {"module", tokens::module},
    {"cmov", tokens::cmov},
    {"or", tokens::lor},
    {"and", tokens::land},
    {"xor", tokens::lxor},
    {"nand", tokens::lnand},
    {"not", tokens::lnot},
    {"nor", tokens::lnor},
    {",", tokens::comma},
    {";", tokens::semicol},
    {":", tokens::col},
    {"=", tokens::eq},
    {".", tokens::dot},
    {"std", tokens::std},
    {"self", tokens::self},
    {"route", tokens::route},
    {"->", tokens::descriptor},
    {"[", tokens::lbracket},
    {"]", tokens::rbracket},
    {"(", tokens::lparen},
    {")", tokens::rparen},
    {"<", tokens::langle},
    {">", tokens::rangle},
    {"{", tokens::lcurly},
    {"}", tokens::rcurly},
  };
}
