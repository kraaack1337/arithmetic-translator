#include "syntactic_analysis.hpp"
#include "lexical_analysis.hpp"
#include <gtest/gtest.h>

TEST(SynAnalysisTest, ValidSimpleAndNestedExpressions) {

    ASSERT_NO_THROW(SynAnalysic(LexAnalysis("42").getTokens()));
    ASSERT_NO_THROW(SynAnalysic(LexAnalysis("2 + 3 * 4 - 5 / 2").getTokens()));
    ASSERT_NO_THROW(SynAnalysic(LexAnalysis("((1 + 2) * (3 - 4))").getTokens()));
}

TEST(SynAnalysisTest, ThrowsOnEmptyInput) {

    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("   \t  ").getTokens()));
}

TEST(SynAnalysisTest, ThrowsOnInvalidStartOrEnd) {

    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("+ 2").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis(") 2").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("2 +").getTokens()));
}

TEST(SynAnalysisTest, ThrowsOnAdjacentOperandsOrOperators) {

    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("2 3").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("2 + * 3").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("2 (3 + 4)").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("(2 + 3) 4").getTokens()));
}

TEST(SynAnalysisTest, ThrowsOnEmptyAndUnbalancedParens) {

    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("()").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("((2 + 3)").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("(2 + 3))").getTokens()));
    ASSERT_ANY_THROW(SynAnalysic(LexAnalysis("2 ) + ( 3").getTokens()));
}