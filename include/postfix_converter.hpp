#pragma once
#include "token.hpp"
#include <vector>

class Postfix_converter{

    std::vector<Token> infix;
    std::vector<Token> postfix;

    int getPriority(TokenType type) const;
    void convert();

    public:

    Postfix_converter(const std::vector<Token>& tokens);

    const std::vector<Token>& getPostfix() const;
};