#include "parser.h"
#include "scanner.h"

int main(int argc, char *argv[]) {
  std::string source =
    "Accountant, can you crunch the numbers for total\n(1 + 5 * 0.15)";
  Scanner scanner = Scanner(&source);

  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";
  std::cout << scanner.next_token() << "\n";

  return 0;
}
