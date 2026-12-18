#include <gtest/gtest.h>
#include "lexical_analysis.hpp"

TEST(LexAnalysisTest, EmptyAndWhitespaceOnly){

    const std::string expression1 = "    ";
    const std::string expression2 = "  \t   ";

    LexAnalysis A1(expression1);
    LexAnalysis A2(expression2);

    EXPECT_TRUE(A1.getTokens().empty());
    EXPECT_TRUE(A2.getTokens().empty());
}

TEST(LexAnalysisTest, SingleIntegerAndFloat){

    const std::string expression1 = "12";
    const std::string expression2 = "123.1";

    LexAnalysis A1(expression1);
    LexAnalysis A2(expression2);

    EXPECT_EQ(A1.getTokens().front(), Token(12, 0));
    EXPECT_EQ(A2.getTokens().front(), Token(123.1, 0));
}

TEST(LexAnalysisTest, BasicExpressionWithoutSpaces) {
    
    const std::string expr = "2+3*4-5/2";
    const std::vector<Token> expected = {
        Token(2.0, 0),
        Token(TokenType::Plus, 1),
        Token(3.0, 2),
        Token(TokenType::Mult, 3),
        Token(4.0, 4),
        Token(TokenType::Minus, 5),
        Token(5.0, 6),
        Token(TokenType::Div, 7),
        Token(2.0, 8)
    };

    
    LexAnalysis A1(expr);

    EXPECT_EQ(A1.getTokens(), expected);
}

TEST(LexAnalysisTest, ComplexExpressionWithSpacesAndParens1) {

    const std::string expr = " ( 10.5 + 2.25 ) * 3 ";
    const std::vector<Token> expected = {
        Token(TokenType::LParen, 1),
        Token(10.5, 3),
        Token(TokenType::Plus, 8),
        Token(2.25, 10),
        Token(TokenType::RParen, 15),
        Token(TokenType::Mult, 17),
        Token(3.0, 19)
    };

 
    LexAnalysis A1(expr);

    EXPECT_EQ(A1.getTokens(), expected);
}

TEST(LexAnalysisTest, ComplexExpressionWithSpacesAndParens2) {

    const std::string expr = " ( 10.5 + 2.25 ) ^ 3 ";
    const std::vector<Token> expected = {
        Token(TokenType::LParen, 1),
        Token(10.5, 3),
        Token(TokenType::Plus, 8),
        Token(2.25, 10),
        Token(TokenType::RParen, 15),
        Token(TokenType::Pow, 17),
        Token(3.0, 19)
    };

 
    LexAnalysis A1(expr);

    EXPECT_EQ(A1.getTokens(), expected);
}


TEST(LexAnalysisTest, ThrowsOnTrailingDot) {
    ASSERT_ANY_THROW(LexAnalysis("12."));
    ASSERT_ANY_THROW(LexAnalysis("12. + 3"));
}

TEST(LexAnalysisTest, ThrowsOnLeadingDot) {
    ASSERT_ANY_THROW(LexAnalysis(".5"));
    ASSERT_ANY_THROW(LexAnalysis("2 + .5"));
}

TEST(LexAnalysisTest, ThrowsOnMultipleDots) {
    ASSERT_ANY_THROW(LexAnalysis("12..3"));
    ASSERT_ANY_THROW(LexAnalysis("1.2.3"));
}

TEST(LexAnalysisTest, ThrowsOnInvalidCharacters) {
    ASSERT_ANY_THROW(LexAnalysis("3 @ 4"));
    ASSERT_ANY_THROW(LexAnalysis("5,5"));
}

TEST(LexAnalysisTest, RecognizesVariables) {
    std::vector<Token> tokens = LexAnalysis("x + y_1 * _alpha2 - PI").getTokens();

    ASSERT_EQ(tokens.size(), 7);

    EXPECT_EQ(tokens[0].type, TokenType::Variable);
    EXPECT_EQ(tokens[0].name, "x");
    EXPECT_EQ(tokens[2].type, TokenType::Variable);
    EXPECT_EQ(tokens[2].name, "y_1");
    EXPECT_EQ(tokens[4].type, TokenType::Variable);
    EXPECT_EQ(tokens[4].name, "_alpha2");
    EXPECT_EQ(tokens[6].type, TokenType::Const);
    EXPECT_EQ(tokens[6].name, "PI");
}

TEST(LexAnalysisTest, ThrowsOnInvalidSymbolInIdentifier) {

    EXPECT_THROW(LexAnalysis("x.y"), std::runtime_error);
    EXPECT_THROW(LexAnalysis("var@1"), std::runtime_error);
}

TEST(LexAnalysisTest, RecognizesFunctionsAndDistinguishesVariables) {

    std::vector<Token> tokens = LexAnalysis("sin(x) + cos(pi) - log10(100)").getTokens();

    ASSERT_EQ(tokens.size(), 14);

    EXPECT_EQ(tokens[0].type, TokenType::Function);
    EXPECT_EQ(tokens[0].name, "sin");
    EXPECT_EQ(tokens[0].position, 0);

    EXPECT_EQ(tokens[5].type, TokenType::Function);
    EXPECT_EQ(tokens[5].name, "cos");

    EXPECT_EQ(tokens[10].type, TokenType::Function);
    EXPECT_EQ(tokens[10].name, "log10");

    
    std::vector<Token> var_tokens = LexAnalysis("sinx + cos_1 + my_sqrt").getTokens();
    ASSERT_EQ(var_tokens.size(), 5);
    EXPECT_EQ(var_tokens[0].type, TokenType::Variable);
    EXPECT_EQ(var_tokens[2].type, TokenType::Variable);
    EXPECT_EQ(var_tokens[4].type, TokenType::Variable);
}