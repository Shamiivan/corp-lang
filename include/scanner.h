#pragma once
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#define TOKEN_CLASS_LIST                                                       \
  X(IDENTIFIER)                                                                \
  X(INTEGER)                                                                   \
  X(FLOAT)                                                                     \
  X(KEYWORD)                                                                   \
  X(COMMA)                                                                     \
  X(EXCLAMATION)                                                               \
  X(QUESTION_MARK)                                                             \
  X(COLON)                                                                     \
  X(POINT)                                                                     \
  X(SEMI_COLON)                                                                \
  X(DOUBLE_QUOTE)                                                              \
  X(SINGLE_QUOTE)                                                              \
  X(EQUAL)                                                                     \
  X(GREATER_THAN)                                                              \
  X(EQUAL_GREATER_THAN)                                                        \
  X(LESS_THAN)                                                                 \
  X(EQUAL_LESSER_THAN)                                                         \
  X(OP_ADDITION)                                                               \
  X(OP_SUBSTRATION)                                                            \
  X(OP_MULTIPLICATION)                                                         \
  X(OP_DIVISION)                                                               \
  X(OP_EXPONANT)                                                               \
  X(OP_SQUARE_ROOT)                                                            \
  X(OPENPAR)                                                                   \
  X(CLOSEPAR)                                                                  \
  X(OPENBRA)                                                                   \
  X(CLOSEBRA)                                                                  \
  X(INVALID)                                                                   \
  X(END)

using std::string_view, std::array;
struct Token {

  enum Type {
#define X(name) name,
    TOKEN_CLASS_LIST
#undef X
      COUNT,
  };

  Type type;
  std::string lexeme;
  int line, col;

  static constexpr array<string_view, static_cast<size_t>(Type::COUNT)>
    CLASS_NAMES = {
#define X(name) #name,
      TOKEN_CLASS_LIST
#undef X
  };

  constexpr string_view type_to_string() {
    return CLASS_NAMES[static_cast<size_t>(type)];
  }
};

/*
 * =========================
 * Scanner
 * ==========================
 * */

struct ScannerError {
  Token token;
};

class Scanner {
public:
  Scanner();
  Scanner(std::string *);
  // return the next token in the source code
  Token next_token();

private:
  // static constexpr State _get_next_state(State, InputCategory);
  // classify input
  // static InputCategory _get_input_category(const char c);
  char _consume();
  char _peek();
  Token _number();
  Token _identifier();
  Token _handle_math_operations();
  void _handle_white_spaces();
  bool at_end();

private:
  std::string *source;
  std::vector<ScannerError> errors;
  int line, col, pos, source_len;
};
