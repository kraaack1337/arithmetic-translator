#include <gtest/gtest.h>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include "evaluator.hpp"
#include "lexical_analysis.hpp"
#include "postfix_converter.hpp"
#include "syntactic_analysis.hpp"
#include "token.hpp"


double evalExpr(const std::string& expr, const std::unordered_map<std::string, double> variables = {}) {

    std::vector<Token> tokens = LexAnalysis(expr).getTokens();
    SynAnalysis syntax(tokens);
    std::vector<Token> postfix = Postfix_converter(tokens).getPostfix();

    return Evaluator(postfix, variables).getResult();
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

TEST(EvaluatorTest, BuiltInConstants) {

    EXPECT_DOUBLE_EQ(evalExpr("2 * pi"), 2.0 * std::numbers::pi);
    EXPECT_DOUBLE_EQ(evalExpr("e ^ 2 - pi"), std::numbers::e * std::numbers::e - std::numbers::pi);
    EXPECT_DOUBLE_EQ(evalExpr("-pi + +e"), -std::numbers::pi + std::numbers::e);
}

TEST(EvaluatorTest, VariablesAndErrors) {

    std::unordered_map<std::string, double> vars = {
        {"x", 3.0},
        {"y_1", -4.0},
        {"_r", 2.0}
    };

    EXPECT_DOUBLE_EQ(evalExpr("x ^ 2 + y_1", vars), 5.0);
    EXPECT_DOUBLE_EQ(evalExpr("pi * _r ^ 2", vars), std::numbers::pi * 4.0);
    EXPECT_DOUBLE_EQ(evalExpr("-x * (y_1 + 2)", vars), 6.0);
    EXPECT_DOUBLE_EQ(evalExpr("a + b * 2", {{"a", 1.5}, {"b", 2.5}}), 6.5);

    EXPECT_THROW(evalExpr("x + 1"), std::runtime_error);
    EXPECT_THROW(evalExpr("x + y", {{"x", 10.0}}), std::runtime_error);
}

TEST(EvaluatorTest, MathFunctionsAndNesting) {

    EXPECT_NEAR(evalExpr("sin(pi / 2)"), 1.0, 1e-12);
    EXPECT_NEAR(evalExpr("cos(pi)"), -1.0, 1e-12);
    EXPECT_NEAR(evalExpr("tan(pi / 4)"), 1.0, 1e-12);
    EXPECT_NEAR(evalExpr("sqrt(16)"), 4.0, 1e-12);
    EXPECT_NEAR(evalExpr("ln(e)"), 1.0, 1e-12);
    EXPECT_NEAR(evalExpr("log10(1000)"), 3.0, 1e-12);
    EXPECT_NEAR(evalExpr("abs(-5.5)"), 5.5, 1e-12);
    EXPECT_NEAR(evalExpr("exp(1)"), std::numbers::e, 1e-12);
    EXPECT_NEAR(evalExpr("asin(1)"), std::numbers::pi / 2.0, 1e-12);
    EXPECT_NEAR(evalExpr("acos(1)"), 0.0, 1e-12);
    EXPECT_NEAR(evalExpr("atan(1)"), std::numbers::pi / 4.0, 1e-12);

    // Приоритеты и вложенность
    EXPECT_NEAR(evalExpr("sin(0.7) ^ 2 + cos(0.7) ^ 2"), 1.0, 1e-12);
    EXPECT_NEAR(evalExpr("-sin(pi / 6) ^ 2"), -0.25, 1e-12);
    EXPECT_NEAR(evalExpr("2 ^ -sin(pi / 2)"), 0.5, 1e-12);
    EXPECT_NEAR(evalExpr("sqrt(abs(-9))"), 3.0, 1e-12);
}

TEST(EvaluatorTest, MathFunctionsDomainErrors) {

    EXPECT_THROW(evalExpr("sqrt(-1)"), std::runtime_error);
    EXPECT_THROW(evalExpr("ln(0)"), std::runtime_error);
    EXPECT_THROW(evalExpr("ln(-2)"), std::runtime_error);
    EXPECT_THROW(evalExpr("log10(0)"), std::runtime_error);
    EXPECT_THROW(evalExpr("asin(1.5)"), std::runtime_error);
    EXPECT_THROW(evalExpr("acos(-1.5)"), std::runtime_error);
}