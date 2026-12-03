#include <gtest/gtest.h>
#include "lexical_analysis.hpp"
#include "postfix_converter.hpp"

TEST(PostfixConverterTest, SingleNumberAndBasicOperation) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("42").getTokens()).getPostfix(), LexAnalysis("42").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("2 + 3").getTokens()).getPostfix(), LexAnalysis("2 3 +").getTokens());
}

TEST(PostfixConverterTest, OperatorPrecedence) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("10 - 2 * 7").getTokens()).getPostfix(), LexAnalysis("10 2 7 * -").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("2 + 3 * 4").getTokens()).getPostfix(), LexAnalysis("2 3 4 * +").getTokens());
}

TEST(PostfixConverterTest, LeftAssociativity) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("10 - 3 + 2").getTokens()).getPostfix(), LexAnalysis("10 3 - 2 +").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("8 / 4 * 2").getTokens()).getPostfix(), LexAnalysis("8 4 / 2 *").getTokens());
}

TEST(PostfixConverterTest, ParenthesesAndNestedExpressions) {

    EXPECT_EQ(Postfix_converter(LexAnalysis("(2 + 3) * 4").getTokens()).getPostfix(), LexAnalysis("2 3 + 4 *").getTokens());
    EXPECT_EQ(Postfix_converter(LexAnalysis("((1 + 2) * (3 - 4)) / 5").getTokens()).getPostfix(), LexAnalysis("1 2 + 3 4 - * 5 /").getTokens());
}