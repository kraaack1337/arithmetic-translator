#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>
#include "evaluator.hpp"
#include "lexical_analysis.hpp"
#include "postfix_converter.hpp"
#include "syntactic_analysis.hpp"
#include "token.hpp"


double evalExpr(const std::string& expr) {

    std::vector<Token> tokens = LexAnalysis(expr).getTokens();
    SynAnalysis syntax(tokens);
    std::vector<Token> postfix = Postfix_converter(tokens).getPostfix();

    return Evaluator(postfix).getResult();
}

TEST(EvaluatorTest, SingleNumberAndBasicOperations) {

    EXPECT_EQ(evalExpr("42"), 42.0);
    EXPECT_EQ(evalExpr("2 + 3"), 5.0);
    EXPECT_EQ(evalExpr("10 - 4"), 6.0);
    EXPECT_EQ(evalExpr("3 * 5"), 15.0);
    EXPECT_EQ(evalExpr("15 / 2"), 7.5);
    EXPECT_EQ(evalExpr("2 ^ 9"), 512);
}

TEST(EvaluatorTest, OperatorPrecedenceAndAssociativity) {

    EXPECT_EQ(evalExpr("2 + 3 * 4"), 14.0);
    EXPECT_EQ(evalExpr("10 - 2 * 7"), -4.0);
    EXPECT_EQ(evalExpr("10 - 3 + 2"), 9.0);
    EXPECT_EQ(evalExpr("8 / 4 * 2"), 4.0);
    EXPECT_EQ(evalExpr("2 ^ 3 ^ 2"), 64);
}

TEST(EvaluatorTest, ParenthesesAndNestedExpressions) {

    EXPECT_EQ(evalExpr("(2 + 3) * 4"), 20.0);
    EXPECT_EQ(evalExpr("(2 + 3) * (4 + 1)"), 25.0);
    EXPECT_EQ(evalExpr("((1 + 2) * (3 - 4)) / 5"), -0.6);
}

TEST(EvaluatorTest, ThrowsOnDivisionByZero) {

    EXPECT_THROW(evalExpr("5 / 0"), std::runtime_error);
    EXPECT_THROW(evalExpr("10 / (2 + 3 - 5)"), std::runtime_error);
}

TEST(EvaluatorTest, UnaryOperatorsWithBinaryAndParens) {
    EXPECT_EQ(evalExpr("3 - -2"), 5.0);
    EXPECT_EQ(evalExpr("3 + -2"), 1.0);
    EXPECT_EQ(evalExpr("4 * -3"), -12.0);
    EXPECT_EQ(evalExpr("-10 / -2"), 5.0);
    EXPECT_EQ(evalExpr("-(2 + 3)"), -5.0);
    EXPECT_EQ(evalExpr("-(2 - 5) * -2"), -6.0);
    EXPECT_EQ(evalExpr("4 * 8 - - - 3"), 29.0);
    
    // -3 ^ 2 = -(3 ^ 2) = -9
    EXPECT_EQ(evalExpr("-3 ^ 2"), -9.0);
    // (-3) ^ 2 = 9
    EXPECT_EQ(evalExpr("(-3) ^ 2"), 9.0);
    // 2 ^ -3 = 2 3 - ^ = 0.125
    EXPECT_EQ(evalExpr("2 ^ -3"), 0.125); 
    // -2 ^ -2 = -(2 ^ -2) = -0.25
    EXPECT_EQ(evalExpr("-2 ^ -2"), -0.25);
}