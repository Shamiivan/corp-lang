#pragma once
#include "types.h"
#include <array>
namespace transitions {

using std::array, std::size_t;
inline static constexpr array IDENTIFIER = {
  Transition{InputCategory::LETTER, State::IDENTIFIER},
  Transition{InputCategory::NON_ZERO_DIGIT, State::IDENTIFIER},
  Transition{InputCategory::ZERO, State::IDENTIFIER}
};

inline static constexpr array INTEGER = {
  Transition{InputCategory::ZERO, State::INTEGER},
  Transition{InputCategory::NON_ZERO_DIGIT, State::INTEGER},
  Transition{InputCategory::POINT, State::FLOAT}
};

inline static constexpr array FLOAT = {
  Transition{InputCategory::NON_ZERO_DIGIT, State::FLOAT}
};

inline static constexpr array START = {
  Transition{InputCategory::LETTER, State::IDENTIFIER},
  Transition{InputCategory::NON_ZERO_DIGIT, State::INTEGER},
  Transition{InputCategory::COMMA, State::COMMA},
  Transition{InputCategory::EXCLAMATION, State::EXCLAMATION},
  Transition{InputCategory::QUESTION_MARK, State::QUESTION_MARK},
  Transition{InputCategory::COLON, State::COLON},
  Transition{InputCategory::SEMI_COLON, State::SEMI_COLON},
  Transition{InputCategory::DOUBLE_QUOTE, State::DOUBLE_QUOTE},
  Transition{InputCategory::SINGLE_QUOTE, State::SINGLE_QUOTE},
  Transition{InputCategory::OP_EQUAL, State::ASSIGN_EQUAL},

  Transition{InputCategory::OP_ADDITION, State::OP_ADDITION},
  Transition{InputCategory::OP_MULTIPLICATION, State::OP_MULTIPLICATION},
  Transition{InputCategory::OP_SUBSTRACTION, State::OP_SUBSTRACTION},
  Transition{InputCategory::OP_DIVISION, State::OP_DIVISION},

  Transition{InputCategory::OPENBRA, State::OPENBRA},
  Transition{InputCategory::CLOSEBRA, State::CLOSEBRA},
  Transition{InputCategory::OPENPAR, State::OPENPAR},
  Transition{InputCategory::CLOSEPAR, State::CLOSEPAR}

}; // namespace transitions

/*Math operations*/
inline static constexpr array ASSIGN_EQUAL = {
  Transition{InputCategory::OP_EQUAL, State::COMPARE_EQUAL},
};

inline static consteval Table build_transition_table() {

  //
  // array initialize to default states;
  Table matrix{};
  // prefil rows with invalid state so the default it no transition;
  for (auto &row : matrix) {
    row.fill(State::INVALID);
  }
  auto fill = [&](State s, std::span<const Transition> transitions) {
    for (const auto &t : transitions) {
      matrix[static_cast<size_t>(s)][static_cast<size_t>(t.input)] = t.end;
    }
  };

  fill(State::IDENTIFIER, IDENTIFIER);
  fill(State::START, START);
  fill(State::INTEGER, INTEGER);
  fill(State::FLOAT, FLOAT);
  return matrix;
};
} // namespace transitions
