#include "syntactic_analysis.hpp"
#include "lexical_analysis.hpp"
#include "token.hpp"
#include <gtest/gtest.h>
#include <vector>


void checkSyntax(const std::string& expr){ // этот костыль появился после внедрения унарного + и -. нужен, т к getTokens()
                                                    //  возвращает const vector&, а SynAnalysis теперь принимает vector&

    auto tokens = LexAnalysis(expr).getTokens(); // auto отбросит const
    SynAnalysis syntax(tokens);

}
TEST(SynAnalysisTest, ValidSimpleAndNestedExpressions) {
    ASSERT_NO_THROW(checkSyntax("42"));
    ASSERT_NO_THROW(checkSyntax("2 + 3 * 4 - 5 / 2"));
    ASSERT_NO_THROW(checkSyntax("((1 + 2) * (3 - 4))"));
    ASSERT_NO_THROW(checkSyntax("2 ^ 3 ^ 2"));
}

TEST(SynAnalysisTest, ThrowsOnEmptyInput) {
    ASSERT_ANY_THROW(checkSyntax(""));
    ASSERT_ANY_THROW(checkSyntax("   \t  "));
}

TEST(SynAnalysisTest, ThrowsOnInvalidStartOrEnd) {
    ASSERT_ANY_THROW(checkSyntax("* 2"));
    ASSERT_ANY_THROW(checkSyntax(") 2"));
    ASSERT_ANY_THROW(checkSyntax("2 +"));
    ASSERT_ANY_THROW(checkSyntax("2 ^"));
}

TEST(SynAnalysisTest, ThrowsOnAdjacentOperandsOrOperators) {
    ASSERT_ANY_THROW(checkSyntax("2 3"));
    ASSERT_ANY_THROW(checkSyntax("2 + * 3"));
    ASSERT_ANY_THROW(checkSyntax("2 (3 + 4)"));
    ASSERT_ANY_THROW(checkSyntax("(2 + 3) 4"));
}

TEST(SynAnalysisTest, ThrowsOnEmptyAndUnbalancedParens) {
    ASSERT_ANY_THROW(checkSyntax("()"));
    ASSERT_ANY_THROW(checkSyntax("((2 + 3)"));
    ASSERT_ANY_THROW(checkSyntax("(2 + 3))"));
    ASSERT_ANY_THROW(checkSyntax("2 ) + ( 3"));
}

TEST(SynAnalysisTest, UnaryOperatorsValid) {
    ASSERT_NO_THROW(checkSyntax("-5"));
    ASSERT_NO_THROW(checkSyntax("+ 2"));
    ASSERT_NO_THROW(checkSyntax("-(2 + 3)"));
    ASSERT_NO_THROW(checkSyntax("2 * -3"));
    ASSERT_NO_THROW(checkSyntax("2 ^ -2"));
    ASSERT_NO_THROW(checkSyntax("--5"));
    ASSERT_NO_THROW(checkSyntax("-+3"));
    ASSERT_NO_THROW(checkSyntax("+-4"));
}

TEST(SynAnalysisTest, UnaryOperatorsInvalid) {
    ASSERT_ANY_THROW(checkSyntax("-"));
    ASSERT_ANY_THROW(checkSyntax("+"));
    ASSERT_ANY_THROW(checkSyntax("-*5"));
    ASSERT_ANY_THROW(checkSyntax("-)"));
    ASSERT_ANY_THROW(checkSyntax("(+)"));
    ASSERT_ANY_THROW(checkSyntax("(-)"));
}

TEST(SynAnalysisTest, ValidExpressionsWithVarsAndConsts) {
    EXPECT_NO_THROW(checkSyntax("x"));
    EXPECT_NO_THROW(checkSyntax("pi"));
    EXPECT_NO_THROW(checkSyntax("-pi + e * (x - _y1) ^ 2"));
    EXPECT_NO_THROW(checkSyntax("x ^ -2 + +e"));
}

TEST(SynAnalysisTest, InvalidExpressionsThrowSyntaxError) {

    EXPECT_THROW(checkSyntax("2x"), std::runtime_error);
    EXPECT_THROW(checkSyntax("2 pi"), std::runtime_error);
    EXPECT_THROW(checkSyntax("x (y + 1)"), std::runtime_error);
}

TEST(SynAnalysisTest, FunctionsValid) {

    EXPECT_NO_THROW(checkSyntax("sin(0)"));
    EXPECT_NO_THROW(checkSyntax("-cos(pi / 2)"));
    EXPECT_NO_THROW(checkSyntax("sin(x) ^ 2 + cos(x) ^ 2"));
    EXPECT_NO_THROW(checkSyntax("2 ^ -sin(x)"));
    EXPECT_NO_THROW(checkSyntax("sqrt(abs(-9))"));
}

TEST(SynAnalysisTest, FunctionsInvalid) {

    EXPECT_THROW(checkSyntax("sin"), std::runtime_error);
    EXPECT_THROW(checkSyntax("sin 0"), std::runtime_error);
    EXPECT_THROW(checkSyntax("sin()"), std::runtime_error);
    EXPECT_THROW(checkSyntax("sin + 1"), std::runtime_error);
    EXPECT_THROW(checkSyntax("sin(1 + )"), std::runtime_error);
    EXPECT_THROW(checkSyntax("sinx(0)"), std::runtime_error);
}