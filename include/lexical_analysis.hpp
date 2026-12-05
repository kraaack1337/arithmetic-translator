#pragma once
#include "token.hpp"
#include <vector>
#include <string>

enum class StatusLexAnalysis{
    
   START,
   INT,
   FRAC_START,
   FRAC,
   VAR,
   IN_WORD,
   ERROR
};

class LexAnalysis{

    std::vector<Token> tokens;
    std::string expression;
    StatusLexAnalysis status = StatusLexAnalysis::START;

    void analyze();

    public:

    LexAnalysis(const std::string& expr);

    const std::vector<Token>& getTokens() const;
};