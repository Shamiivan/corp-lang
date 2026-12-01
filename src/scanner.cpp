#include "scanner.h"
#include "types.h"

Token::Token() {};
Token::Token(TokenType _category, std::string _lexeme, int _line, int _row)
    : category(_category), lexeme(_lexeme), line(_line), col(_row) {};
Token::~Token() {
  category = TokenType::INVALID;
  lexeme.clear();
  line = col = 0;
}

std::ostream &operator<<(std::ostream &os, const Token &token) {
  os << "[Token]";
  switch (token.category) {
  case TokenType::IDENTIFIER:
    os << "IDENTIFIER";
    break;
  case TokenType::INTEGER:
    os << "INTEGER";
    break;
  case TokenType::FLOAT:
    os << "FLOAT";
    break;
  case TokenType::KEYWORD:
    os << "KEYWORD";
    break;
  case TokenType::COMMA:
    os << "COMMA";
    break;
  case TokenType::EXCLAMATION:
    os << "EXCLAMATION";
    break;
  case TokenType::QUESTION_MARK:
    os << "QUESTION_MARK";
    break;
  case TokenType::COLON:
    os << "COLON";
    break;
  case TokenType::SEMI_COLON:
    os << "SEMI_COLON";
    break;
  case TokenType::DOUBLE_QUOTE:
    os << "DOUBLE_QUOTE";
    break;
  case TokenType::SINGLE_QUOTE:
    os << "SINGLE_QUOTE";
    break;
  case TokenType::OP_ADDITION:
    os << "ADDITION";
    break;
  case TokenType::OP_MULTIPLICATION:
    os << "MULTIPLICATION";
    break;
  case TokenType::INVALID:
    os << "INVALID";
    break;
  default:
    os << "INVALID";
    break;
  }
  os << ": " << token.lexeme << " (" << token.line << ":" << token.col << ")";
  return os;
}

Scanner::Scanner(std::string *_source)
    : source(_source), line(0), col(0), pos(0) {
  source_len = _source->size();
};
Token Scanner::next_token() {
  char next_char = _peek();

  // handle white spaces
  while (std::isspace(next_char)) {
    pos++;
    col++;
    if (next_char == '\n')
      line++;

    next_char = source->at(pos);
  }

  State curr = State::START;
  State next;
  std::string lexeme;
  // loop as long as we find valid transition or we run outof source
  while (pos < source_len) {
    next_char = _peek();
    InputCategory input = _get_input_category(next_char);
    next = _next_state(curr, input);

    if (next == State::INVALID) {

      TokenType type = _get_token_type(curr);

      if (type == TokenType::INVALID) {
        lexeme += _consume();
        col++;
        Token token = Token(TokenType::INVALID, lexeme, line, col);
        errors.push_back(ScannerError{token});
        return token;
      };

      return Token(type, lexeme, line, col);
    }
    lexeme += _consume();
    col++;
    curr = next;
  };

  return Token(TokenType::INVALID, "", line, col);
}

InputCategory Scanner::_get_input_category(const char c) {
  using enum InputCategory;
  // alphanumerica are special cases
  if (std::isalpha(c))
    return LETTER;

  if (std::isdigit(c)) {
    if (c - '0' == 0)
      return ZERO;

    return NON_ZERO_DIGIT;
  }
  switch (c) {
  case '!':
    return EXCLAMATION;
  case ',':
    return COMMA;
  case '?':
    return QUESTION_MARK;
  case ':':
    return COLON;
  case ';':
    return SEMI_COLON;
  case '\"':
    return DOUBLE_QUOTE;
  case '\'':
    return SINGLE_QUOTE;
  case '.':
    return POINT;

    // MATH OPERATIONS
  case '=':
    return OP_EQUAL;
  case '>':
    return OP_GREATER_THAN;
  case '<':
    return OP_LESS_THAN;
  case '+':
    return OP_ADDITION;
  case '-':
    return OP_SUBSTRACTION;
  case '*':
    return OP_MULTIPLICATION;
  case '/':
    return OP_DIVISION;
  case '^':
    return OP_EXPONANT;

  case '(':
    return OPENPAR;
  case ')':
    return CLOSEPAR;
  case '[':
    return OPENBRA;
  case ']':
    return CLOSEBRA;
  default:
    break;
  }

  return InputCategory::INVALID;
}

char Scanner::_peek() { return source->at(pos); }
char Scanner::_consume() { return source->at(pos++); };

const std::vector<ScannerError> &Scanner::get_errors() const { return errors; }

TokenType Scanner::_get_token_type(State s) {
  using enum TokenType;
  if (s == State::START)
    return INVALID;

  constexpr std::array<TokenType, NUM_STATES> table = {
    IDENTIFIER,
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

  return table.at(static_cast<std::size_t>(s));
};

constexpr State
Scanner::_next_state(State current, InputCategory input) noexcept {
  size_t state_index = static_cast<size_t>(current);
  size_t input_index = static_cast<size_t>(input);
  return TRANSITION_TABLE[state_index][input_index];
}
