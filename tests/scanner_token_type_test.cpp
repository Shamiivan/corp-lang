// #include "scanner.h"
// #include <catch2/catch_test_macros.hpp>
// #include <string>
// #include <vector>
//
// namespace {
// struct ExpectedToken {
//   TokenType category;
//   std::string lexeme;
// };
//
// struct Example {
//   std::string source;
//   std::vector<ExpectedToken> tokens;
// };
// } // namespace
//
// TEST_CASE("next_token returns tokens in source order", "[scanner]") {
//   using enum TokenType;
//   const Example examples[] = {
//     {"salary2", {{IDENTIFIER, "salary2"}}},
//     {"42", {{INTEGER, "42"}}},
//     {"3.14", {{FLOAT, "3.14"}}},
//     {",", {{COMMA, ","}}},
//     {"!? :;",
//      {{EXCLAMATION, "!"},
//       {QUESTION_MARK, "?"},
//       {COLON, ":"},
//       {SEMI_COLON, ";"}}},
//     {"\"'", {{DOUBLE_QUOTE, "\""}, {SINGLE_QUOTE, "'"}}},
//     {"\tSalary2,\n42",
//      {{IDENTIFIER, "Salary2"}, {COMMA, ","}, {INTEGER, "42"}}},
//     {"@pay", {{INVALID, "@"}, {IDENTIFIER, "pay"}}},
//   };
//
//   for (const auto &example : examples) {
//     DYNAMIC_SECTION("source = " << example.source) {
//     std:    :string source = example.source;
//       Scanner scanner(&source);
//       for (const auto &expected : example.tokens) {
//         CAPTURE(expected.lexeme);
//         const Token token = scanner.next_token();
//         REQUIRE(token.lexeme == expected.lexeme);
//         REQUIRE(token.category == expected.category);
//       }
//     }
//   }
// }
