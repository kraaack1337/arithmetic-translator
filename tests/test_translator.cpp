#include <gtest/gtest.h>
#include <numbers>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include "translator.hpp"

TEST(TranslatorTest, BasicExpressionsAndConstants) {

    EXPECT_DOUBLE_EQ(Translator::evaluate("42"), 42.0);
    EXPECT_DOUBLE_EQ(Translator::evaluate("2 + 3 * 4"), 14.0);
    EXPECT_DOUBLE_EQ(Translator::evaluate("-(2 - 5) * -2"), -6.0);
    EXPECT_DOUBLE_EQ(Translator::evaluate("2 ^ 3 ^ 2"), 64.0);

    EXPECT_DOUBLE_EQ(Translator::evaluate("2 * pi"), 2.0 * std::numbers::pi);
    EXPECT_DOUBLE_EQ(Translator::evaluate("PI + E"), std::numbers::pi + std::numbers::e);
    EXPECT_DOUBLE_EQ(Translator::evaluate("e ^ 2 - pi"), std::numbers::e * std::numbers::e - std::numbers::pi);

    EXPECT_DOUBLE_EQ(Translator::evaluate("x = 5 + 3"), 8.0);
}

TEST(TranslatorTest, EvaluateWithInitialVariables) {

    std::unordered_map<std::string, double> vars = {
        {"y_1", 2.0},
        {"y_2", 1.5}
    };

    EXPECT_DOUBLE_EQ(Translator::evaluate("pi * y_1 ^ 2 + y_2", vars), std::numbers::pi * 4.0 + 1.5);
    EXPECT_DOUBLE_EQ(Translator::evaluate("a + b * 2", {{"a", 1.5}, {"b", 2.5}}), 6.5);

    EXPECT_THROW(Translator::evaluate("x + 1"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("10 / (x - 2)", {{"x", 2.0}}), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("2 + * 3"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("2 @ 3"), std::runtime_error);
}

TEST(TranslatorTest, InteractiveSessionPersistence) {

    Translator session;

    session.execute("x = 2");
    EXPECT_DOUBLE_EQ(session.getResult(), 2.0);

    session.execute("y = 3");
    EXPECT_DOUBLE_EQ(session.getResult(), 3.0);

    session.execute("x ^ y");
    EXPECT_DOUBLE_EQ(session.getResult(), 8.0);

    session.execute("z = x * y + pi");
    EXPECT_DOUBLE_EQ(session.getResult(), 6.0 + std::numbers::pi);

    session.execute("x = x + 10");
    EXPECT_DOUBLE_EQ(session.getResult(), 12.0);

    session.execute("x * 2");
    EXPECT_DOUBLE_EQ(session.getResult(), 24.0);
}

TEST(TranslatorTest, AssignmentValidationAndSessionSafety) {

    EXPECT_THROW(Translator::evaluate("a = b = 2"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("x = 1 = 2"), std::runtime_error);

    EXPECT_THROW(Translator::evaluate("5 = 2"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("pi = 3"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("PI = 4"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("= 5"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("x ="), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("x + 1 = 2"), std::runtime_error);

    Translator session;
    session.execute("x = 10");
    EXPECT_THROW(session.execute("x = unknown_var + 1"), std::runtime_error);

    session.execute("x");
    EXPECT_DOUBLE_EQ(session.getResult(), 10.0);
}

TEST(TranslatorTest, MathFunctionsInSessionAndValidation) {

    EXPECT_NEAR(Translator::evaluate("sin(pi / 2) + sqrt(9)"), 4.0, 1e-12);
    EXPECT_THROW(Translator::evaluate("sin = 5"), std::runtime_error);
    EXPECT_THROW(Translator::evaluate("sqrt = 4"), std::runtime_error);

    Translator session;

    session.execute("alpha = pi / 6");
    session.execute("s = sin(alpha) ^ 2 + cos(alpha) ^ 2");
    EXPECT_NEAR(session.getResult(), 1.0, 1e-12);

    EXPECT_THROW(session.execute("s = sqrt(-1)"), std::runtime_error);
    session.execute("s");
    EXPECT_NEAR(session.getResult(), 1.0, 1e-12);
}