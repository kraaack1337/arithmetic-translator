#include <gtest/gtest.h>
#include <vector>
#include "lexical_analysis.hpp"
#include "postfix_converter.hpp"
#include "syntactic_analysis.hpp"
#include "token.hpp"

TEST(PostfixConverterTest, SingleNumberAndBasicOperation) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("42").getTokens()).getPostfix(), LexAnalysis("42").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("2 + 3").getTokens()).getPostfix(), LexAnalysis("2 3 +").getTokens());
}

TEST(PostfixConverterTest, OperatorPrecedence) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("10 - 2 * 7").getTokens()).getPostfix(), LexAnalysis("10 2 7 * -").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("2 + 3 ^ 4").getTokens()).getPostfix(), LexAnalysis("2 3 4 ^ +").getTokens());
}

TEST(PostfixConverterTest, LeftAssociativity) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("10 - 3 + 2").getTokens()).getPostfix(), LexAnalysis("10 3 - 2 +").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("8 / 4 * 2").getTokens()).getPostfix(), LexAnalysis("8 4 / 2 *").getTokens());
}

TEST(PostfixConverterTest, ParenthesesAndNestedExpressions) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("(2 + 3) * 4").getTokens()).getPostfix(), LexAnalysis("2 3 + 4 *").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("((1 + 2) * (3 - 4)) / 5").getTokens()).getPostfix(), LexAnalysis("1 2 + 3 4 - * 5 /").getTokens());
}


TEST(PostfixConverterTest, UnaryOperators){

    std::vector<Token> tokens = LexAnalysis("4 * 8 - - - 3").getTokens();
    SynAnalysis syn(tokens);
    Postfix_converter conv(tokens);
    const std::vector<Token>& postfix = conv.getPostfix();

    ASSERT_EQ(postfix.size(), 7);
    EXPECT_EQ(postfix[0].type, TokenType::Number);    // 4
    EXPECT_EQ(postfix[1].type, TokenType::Number);    // 8
    EXPECT_EQ(postfix[2].type, TokenType::Mult);      // *
    EXPECT_EQ(postfix[3].type, TokenType::Number);    // 3
    EXPECT_EQ(postfix[4].type, TokenType::UnarMinus); // u-
    EXPECT_EQ(postfix[5].type, TokenType::UnarMinus); // u-
    EXPECT_EQ(postfix[6].type, TokenType::Minus);     // -

}

TEST(PostfixConverterTest, FunctionsPrecedenceAndNesting) {

    std::vector<Token> tokens = LexAnalysis("sin(x) ^ 2").getTokens();
    SynAnalysis syn(tokens);
    Postfix_converter conv(tokens);
    const std::vector<Token>& postfix = conv.getPostfix();

    ASSERT_EQ(postfix.size(), 4);
    EXPECT_EQ(postfix[0].type, TokenType::Variable);
    EXPECT_EQ(postfix[1].type, TokenType::Function);
    EXPECT_EQ(postfix[1].name, "sin");
    EXPECT_EQ(postfix[2].type, TokenType::Number);
    EXPECT_EQ(postfix[3].type, TokenType::Pow);

}