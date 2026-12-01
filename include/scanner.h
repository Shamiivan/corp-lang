#pragma once
#include "transitions.h"

class Scanner {
public:
  Scanner();
  Scanner(std::string *);
  // return the next token in the source code
  Token next_token();

  // setters and getters
  const std::vector<ScannerError> &get_errors() const;

private:
  static constexpr State _get_next_state(State, InputCategory);
  // classify input
  static InputCategory _get_input_category(const char c);
  static TokenType _get_token_type(State);
  char _peek();
  char _consume();

private:
  std::string *source;
  std::vector<ScannerError> errors;
  int line, col, pos, source_len;
  // definition of possible transtions from a state to the next
  static constexpr Table TRANSITION_TABLE =
    transitions::build_transition_table();
  /*Get next state from curr and input char*/
  static constexpr State _next_state(State, InputCategory) noexcept;
};
