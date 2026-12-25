#include <iostream>
#include <print>
#include "spu.h"

int main() {
  std::println("[chaser] spinning up..."); 
  auto str = std::string("hello! //world!\nlmao");
  std::println("source: \n{}", str);
  std::println("out: \n{}", chaser::spu::strip_comments(str));
}
