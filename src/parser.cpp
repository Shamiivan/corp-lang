#include "parser.h"
#include "scanner.h"
#include <iostream>

int main(int argc, char *argv[]) {
  std::string source =
    "Accountant, can you crunch the numbers for total\n(1 + 5 * 0.15)";
  Scanner scanner = Scanner(&source);
  while (true) {
    Token t = scanner.next_token();
    if (t.type == Token::END) {
      break;
    }
    std::cout << t.type_to_string() << " " << t.lexeme << " " << t.line << ":"
              << t.col << "\n";
  }

  return 0;
}
