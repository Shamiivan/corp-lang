#pragma once
struct parser {};
/*
 * Input
 *
 *  Accountant, can you please calculate: 1 + 5 * 0.15
 *  Token(ID, Accountant)
 *  Token(COMMA, ,)
 *  Token(ID, can)
 *  Token(ID, you)
 *  Token(ID, please)
 *  Token(ID,calculate)
 *  Token(COLON, :)
 *  Token(NON_ZERO, 1)
 *  Token(OPERATION_ADDITION, +)
 *  Token(NON_ZERO, 5)
 *  Token(OPERATION_MULTIPLICATION,*)
 *  Token(FLOAT*0.15)
 *
 * EXPRESSION can be ID or SYMBOL
 * EXP(
 *   TERM(1) SYMBOL(+) EXP(
 *   TERM(5) SYMBOL(*) TERM(0.15)
 *   )
 * )
 *
 *  Accountant, can you crunch the numbers for <id>
 *  (1 + 5 * 0.15)?
 *
 * Accountatns, can you manually calculate
 *  Token(ID, Accountant)
 *  Token(COMMA, ,)
 *  Token(ID, can)
 *  Token(ID, you)
 *  Token(ID, crunch)
 *  Token(ID,the)
 *  Token(ID,numbers)
 *  Token(ID,for)
 *  Token(ID, variable)
 *  Token(OPENPAR, '('
 *  Token(NON_ZERO, 1)
 *  Token(OPERATION_ADDITION, +)
 *  Token(NON_ZERO, 5)
 *  Token(OPERATION_MULTIPLICATION,*)
 *  Token(FLOAT*0.15)
 *  Token(OPENPAR, ')'
 *  Token(EXLAMATION_QUESTION, ?)
 *
 * EXPRESSION can be ID or SYMBOL
 * EXP(TERM(<id variable>)EQUAL
 *    EXP(TERM(1) SYMBOL(+) EXP(TERM(5) SYMBOL(*) TERM(0.15))))
 *
 *
 *
 *
 * */
