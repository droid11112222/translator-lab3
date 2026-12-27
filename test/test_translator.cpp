#include "translator.h"

#include <gtest.h>

#include <cmath>
#include <string>

namespace {

void expectPostfix(const std::string& expression, const std::string& expected)
{
  SCOPED_TRACE("expression: " + expression);
  EXPECT_EQ(expected, Translator::toPostfix(expression));
}

void expectValue(const std::string& expression, double expected)
{
  SCOPED_TRACE("expression: " + expression);
  const double scale = std::fabs(expected) > 1.0 ? std::fabs(expected) : 1.0;
  EXPECT_NEAR(expected, Translator::evaluate(expression), 1e-9 * scale);
}

}

TEST(Translator, tokenizes_expression)
{
  Vector<Token> tokens = Translator::tokenize("12 + 3.5*(4-1)");

  ASSERT_EQ(9u, tokens.size());
  EXPECT_EQ(Token::Kind::Number, tokens[0].kind);
  EXPECT_DOUBLE_EQ(12.0, tokens[0].value);
  EXPECT_EQ(Token::Kind::Operator, tokens[1].kind);
  EXPECT_EQ('+', tokens[1].op);
  EXPECT_EQ(Token::Kind::Number, tokens[2].kind);
  EXPECT_DOUBLE_EQ(3.5, tokens[2].value);
  EXPECT_EQ(Token::Kind::LParen, tokens[4].kind);
  EXPECT_EQ(Token::Kind::RParen, tokens[8].kind);
}

TEST(Translator, converts_to_postfix_with_precedence)
{
  expectPostfix("1+2", "1 2 +");
  expectPostfix("2*3+4", "2 3 * 4 +");
  expectPostfix("2+3*4", "2 3 4 * +");
  expectPostfix("2*(3+4)", "2 3 4 + *");
  expectPostfix("((2+3)*4-1)/5", "2 3 + 4 * 1 - 5 /");
}

TEST(Translator, converts_to_postfix_with_left_associativity)
{
  expectPostfix("10-2-3", "10 2 - 3 -");
  expectPostfix("100/10/2", "100 10 / 2 /");
  expectPostfix("2*3/4*5", "2 3 * 4 / 5 *");
}

TEST(Translator, converts_unary_minus_to_postfix)
{
  expectPostfix("-5+3", "5 u- 3 +");
  expectPostfix("-(2+3)", "2 3 + u-");
  expectPostfix("2*-3", "2 3 u- *");
  expectPostfix("3-(-2)", "3 2 u- -");
}

TEST(Translator, evaluates_with_operator_precedence)
{
  expectValue("2+2*2", 6.0);
  expectValue("(2+2)*2", 8.0);
  expectValue("2+3*4-5/5", 13.0);
  expectValue("((1+2)*(3+4))-5", 16.0);
  expectValue("  ( 1 + 2 ) * 3  ", 9.0);
}

TEST(Translator, evaluates_unary_minus)
{
  expectValue("-5+3", -2.0);
  expectValue("-(2+3)", -5.0);
  expectValue("2*-3", -6.0);
  expectValue("--5", 5.0);
  expectValue("-0.5+1", 0.5);
}

TEST(Translator, throws_on_division_by_zero)
{
  EXPECT_THROW(Translator::evaluate("1/0"), TranslatorError);
  EXPECT_THROW(Translator::evaluate("1/(2-2)"), TranslatorError);
}

TEST(Translator, throws_on_empty_expression)
{
  EXPECT_THROW(Translator::tokenize(""), TranslatorError);
  EXPECT_THROW(Translator::toPostfix(""), TranslatorError);
  EXPECT_THROW(Translator::evaluate("   "), TranslatorError);
}

TEST(Translator, throws_on_unbalanced_parentheses)
{
  EXPECT_THROW(Translator::evaluate(")"), TranslatorError);
  EXPECT_THROW(Translator::evaluate("1+2)"), TranslatorError);
  EXPECT_THROW(Translator::evaluate("(1+2"), TranslatorError);
  EXPECT_THROW(Translator::evaluate("()"), TranslatorError);
}
