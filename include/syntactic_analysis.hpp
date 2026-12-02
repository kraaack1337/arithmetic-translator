#pragma once 
#include "lexical_analysis.hpp"
#include "token.hpp"

enum class StatusSynAnalysis{

    START,
    AFTER_RPAREN,
    AFTER_NUMBER,
    AFTER_OPERATOR,
    ERROR

};

class SynAnalysic{

    std::vector<Token> tokens;
    StatusSynAnalysis status = StatusSynAnalysis::START;
    int paren_count = 0;

    void analyze();

    public:

    SynAnalysic(const std::vector<Token>& tok);

};