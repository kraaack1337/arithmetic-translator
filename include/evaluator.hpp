#pragma once
#include "postfix_converter.hpp"
#include <unordered_map>
#include <vector>

class Evaluator{

    std::vector<Token> postfix;
    std::unordered_map<std::string, double> variables = {};
    double result = 0;

    void calculate();

    public:

    Evaluator(const std::vector<Token>& postfix,  std::unordered_map<std::string, double> variables = {});

    double getResult() const;
};