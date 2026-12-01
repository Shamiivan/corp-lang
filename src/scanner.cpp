#include "scanner.h"
#include <cctype>
#include <iostream>
#include <string_view>

Scanner::Scanner(std::string *_source)
    : source(_source), line(0), col(0), pos(0) {
  source_len = _source->size();
};
Token Scanner::next_token() {
  if (pos >= source_len)
    return Token{Token::END, "", line, col};

  _handle_white_spaces();

  std::string _lexeme;
  char next_char = _peek();

  if (isalpha(next_char))
    return _identifier();
  if (isdigit(next_char))
    return _number();

  Token t{};
  switch (_peek()) {
  case '!':
    t = Token{Token::EXCLAMATION, "!", line, col};
    break;
  case ',':
    t = Token{Token::COMMA, ",", line, col};
    break;
  case '?':
    t = Token{Token::QUESTION_MARK, "?", line, col};
    break;
  case ':':
    t = Token{Token::COLON, ":", line, col};
    break;
  case ';':
    t = Token{Token::SEMI_COLON, ";", line, col};
    break;
  case '\"':
    t = Token{Token::DOUBLE_QUOTE, "\" ", line, col};
    break;
  case '\'':
    t = Token{Token::SINGLE_QUOTE, "\'", line, col};
    break;
  case '.':
    t = Token{Token::POINT, ".", line, col};
    break;
  case '(':
    t = Token{Token::OPENPAR, "(", line, col};
    break;
  case ')':
    t = Token{Token::CLOSEPAR, ")", line, col};
    break;
  case '[':
    t = Token{Token::OPENBRA, "[", line, col};
    break;
  case ']':
    t = Token{Token::CLOSEBRA, "]", line, col};
    break;
  case '+':
    t = {Token::OP_ADDITION, "+", line, col};
    break;
  case '*':
    t = {Token::OP_MULTIPLICATION, "+", line, col};
    break;
  default:
    t = {Token::INVALID, "", line, col};
    break;
  }
  _consume();
  return t;
};

bool Scanner::at_end() { return pos > source_len; };
char Scanner::_peek() { return source->at(pos); }
char Scanner::_consume() {
  col++;
  return source->at(pos++);
};
void Scanner::_handle_white_spaces() {
  // handle white spaces
  while (std::isspace(_peek())) {
    if (_peek() == '\n') {
      col = 0;
      line++;
      pos++;
    } else {
      pos++;
      col++;
    }
  };
}

Token Scanner::_identifier() {
  std::string _lexeme;
  // as long as the next char is a letter keep going
  while (std::isalpha(_peek()) && !at_end()) {
    _lexeme += _consume();
  }
  return Token{Token::IDENTIFIER, _lexeme, line, col};
}
Token Scanner::_number() {
  std::string _lexeme;

  while (std::isdigit(_peek()) && !at_end()) {
    _lexeme += _consume();
  };

  // we encountered
  if (_peek() == '.') {
    _lexeme += _consume();
    while (std::isdigit(_peek()) && !at_end()) {
      _lexeme += _consume();
    };
    return Token{Token::FLOAT, _lexeme, line, col};
  } else {
    return Token{Token::INTEGER, _lexeme, line, col};
  }
}
