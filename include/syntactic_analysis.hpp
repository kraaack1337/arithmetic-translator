#pragma once 
#include "lexical_analysis.hpp"
#include "token.hpp"

enum class StatusSynAnalysis{

    START,
    AFTER_RPAREN,
    AFTER_OPERAND,
    AFTER_OPERATOR,
    AFTER_UNARY_OPERATOR,
    AFTER_FUNC,
    ERROR

};

class SynAnalysis{

    std::vector<Token>& tokens; // храним ссылку, чтобы работать с самим tokens, а не с копией
    StatusSynAnalysis status = StatusSynAnalysis::START;
    int paren_count = 0;

    void analyze();

    public:

    SynAnalysis(std::vector<Token>& tok); // сслыка не константная, чтобы можно было менять tokens

};