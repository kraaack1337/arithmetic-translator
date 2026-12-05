#pragma once
#include <string>
#include <unordered_map>


class Translator{

    std::string expression;
    double result = 0.0;
    std::unordered_map<std::string, double> variables;

    void Magic();

    public:

    Translator(const std::string& expr, std::unordered_map<std::string, double> variables = {});

    double getResult() const;
 
    static double evaluate(const std::string& expr, std::unordered_map<std::string, double> variables = {}){ //чтобы нам не привязываться к одному объекту

        return Translator(expr, variables).getResult();
    }

};
