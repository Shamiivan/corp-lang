#include "scanner.h"
#include <cctype>
#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

int main(int argc, char *argv[]) {
  std::string source = "We need to talk!";
  Scanner scanner = Scanner(&source);

  return 0;
}
