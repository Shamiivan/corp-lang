#include "scanner.h"
#include <cctype>
#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

int main(int argc, char *argv[]) {
  std::string source = "We need to talk!";
  Scanner scanner = Scanner(&source);

  Token t = scanner.next_token();
  std::cout << t << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";

  return 0;
}
