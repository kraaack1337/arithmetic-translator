#pragma once
#include "postfix_converter.hpp"
#include <vector>

class Evaluator{

    std::vector<Token> postfix;
    double result = 0;

    void calculate();

    public:

    Evaluator(const std::vector<Token>& postfix);

    double getResult() const;
};