#pragma once
/* Use to avoid circular dependecies between transition.h and scanner.h
 * */
#include <array>
#include <cstddef>
#include <iostream>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
enum struct InputCategory {
  EXCLAMATION,
  COMMA,
  QUESTION_MARK,
  COLON,
  SEMI_COLON,
  DOUBLE_QUOTE,
  SINGLE_QUOTE,
  POINT,
  OPENPAR,
  CLOSEPAR,
  OPENBRA,
  CLOSEBRA,

  // MATH OPERATIONS
  OP_EQUAL,
  OP_GREATER_THAN,
  OP_LESS_THAN,

  OP_ADDITION,
  OP_SUBSTRACTION,
  OP_MULTIPLICATION,
  OP_DIVISION,
  OP_EXPONANT,
  OP_SQUARE_ROOT,
  // alphanumerical characters
  LETTER,
  NON_ZERO_DIGIT,
  ZERO,
  INVALID,
  COUNT,
};

enum class TokenType {
  IDENTIFIER = 0,
  INTEGER,
  FLOAT,
  KEYWORD,
  COMMA,
  EXCLAMATION,
  QUESTION_MARK,
  COLON,
  SEMI_COLON,
  DOUBLE_QUOTE,
  SINGLE_QUOTE,
  // MATH OPERATIONS
  EQUAL,
  GREATER_THAN,
  EQUAL_GREATER_THAN,
  LESS_THAN,
  EQUAL_LESSER_THAN,

  OP_ADDITION,
  OP_SUBSTRATION,
  OP_MULTIPLICATION,
  OP_DIVISION,
  OP_EXPONANT,
  OP_SQUARE_ROOT,

  OPENPAR,
  CLOSEPAR,
  OPENBRA,
  CLOSEBRA,
  INVALID,
  COUNT,
};

enum struct State {
  IDENTIFIER = 0,
  INTEGER,
  FLOAT,
  KEYWORD,
  COMMA,
  EXCLAMATION,
  QUESTION_MARK,

  COLON,
  SEMI_COLON,

  DOUBLE_QUOTE,
  SINGLE_QUOTE,

  // MATH OPERATIONS
  COMPARE_EQUAL,
  COMPARE_GREATER_THAN,
  COMPARE_EQUAL_GREATER_THAN,
  COMPARE_LESS_THAN,
  COMPARE_EQUAL_LESSER_THAN,

  ASSIGN_EQUAL,
  OP_ADDITION,
  OP_SUBSTRACTION,
  OP_MULTIPLICATION,
  OP_DIVISION,
  OP_EXPONANT,
  OP_SQUARE_ROOT,

  OPENPAR,
  CLOSEPAR,
  OPENBRA,
  CLOSEBRA,

  START,
  INVALID,
  COUNT,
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

struct Transition {
  InputCategory input;
  State end;
};

/*
 * =========================
 * Scanner
 * ==========================
 * */

struct ScannerError {
  Token token;
};

inline static constexpr size_t NUM_STATES = static_cast<size_t>(State::COUNT);
inline static constexpr size_t NUM_INPUTS =
  static_cast<size_t>(InputCategory::COUNT);
using Table = std::array<std::array<State, NUM_INPUTS>, NUM_STATES>;
