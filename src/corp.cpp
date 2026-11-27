#include <cctype>
#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

enum class InputCategory {
  LETTER,
  NON_ZERO_DIGIT,
  ZERO,
  PUNC_EXCLAMATION,
  INVALID,
};

enum class TokenType {
  IDENTIFIER,
  INTEGER,
  FLOAT,
  INVALID,

};
class Token {
public:
  Token();
  Token(TokenType, std::string, int, int);
  ~Token();

  TokenType category;
  std::string lexeme;
  int line, col;
};

std::ostream &operator<<(std::ostream &os, const Token &token);

enum struct State {
  START,
  IDENTIFIER,
  INTEGER,
  FLOAT,
  INVALID,
};
struct Transition {
  InputCategory input;
  State end;

  Transition() {};
  Transition(InputCategory _input, State _end) : input(_input), end(_end) {}
};

const std::unordered_map<State, TokenType> id_to_token = {
  {State::IDENTIFIER, TokenType::IDENTIFIER},
  {State::INTEGER, TokenType::INTEGER},
  {State::FLOAT, TokenType::FLOAT}
};

const std::unordered_map<State, std::vector<Transition>> transitions = {
  // all transition from the start state
  {State::START,
   {
     Transition(InputCategory::LETTER, State::IDENTIFIER),
     Transition(InputCategory::NON_ZERO_DIGIT, State::INTEGER),
   }},
  {State::IDENTIFIER,
   {Transition(InputCategory::LETTER, State::IDENTIFIER),
    Transition(InputCategory::NON_ZERO_DIGIT, State::IDENTIFIER),
    Transition(InputCategory::ZERO, State::IDENTIFIER)}}

};
/*
 * =========================
 * Scanner
 * ==========================
 * */

class Scanner {
public:
  Scanner();
  Scanner(std::string *);
  // return the next token in the source code
  Token next_token();

  /*Get next state from curr and input char*/
  State next_state(const State, const char) const;

private:
  // classify input
  InputCategory _get_input_category(const char c) const;

private:
  std::string *source;
  int line, col, pos, source_len;
};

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

Token::Token() {};
Token::Token(TokenType _category, std::string _lexeme, int _line, int _row)
    : category(_category), lexeme(_lexeme), line(_line), col(_row) {};
Token::~Token() {
  category = TokenType::INVALID;
  lexeme.clear();
  line = col = 0;
}

std::ostream &operator<<(std::ostream &os, const Token &token) {
  os << "(Token: ";
  switch (token.category) {
  case TokenType::IDENTIFIER:
    os << "identifier";
    break;
  case TokenType::INVALID:
    os << "invalid";
    break;
  default:
    break;
  }
  os << " " << token.lexeme << "(" << token.line << ":" << token.col << "))";
  return os;
}

Scanner::Scanner(std::string *_source)
    : source(_source), line(0), col(0), pos(0) {
  source_len = _source->size();
};
Token Scanner::next_token() {
  char in = source->at(pos);

  // handle white spaces
  while (std::isspace(in)) {
    pos++;
    col++;
    if (in == '\n')
      line++;

    in = source->at(pos);
  }

  State curr = State::START;
  State next;
  std::string lexeme;
  // loop as long as we find valid transition or we run outof source
  while (pos < source_len) {
    in = source->at(pos);
    next = next_state(curr, in);

    if (next == State::INVALID) {
      // get the token type
      auto it = id_to_token.find(curr);
      if (it == id_to_token.end()) {
        return Token(TokenType::INVALID, lexeme, line, col);
      };
      TokenType type = it->second;
      return Token(type, lexeme, line, col);
    }
    curr = next;
    lexeme += in;
    col++;
    pos++;
  };

  return Token(TokenType::INVALID, "", line, col);
}

State Scanner::next_state(const State curr_state, const char _input) const {
  InputCategory input = _get_input_category(_input);

  // loop in the transition table
  const auto it = transitions.find(curr_state);

  // we have not found a transition
  if (it == transitions.end())
    return State::INVALID;

  for (const Transition transition : it->second) {
    if (transition.input == input)
      return transition.end;
  }

  return State::INVALID;
};

InputCategory Scanner::_get_input_category(const char c) const {
  if (std::isalpha(c))
    return InputCategory::LETTER;

  if (std::isdigit(c)) {
    if (c - '0' == 0)
      return InputCategory::ZERO;

    return InputCategory::NON_ZERO_DIGIT;
  }
  return InputCategory::INVALID;
}
