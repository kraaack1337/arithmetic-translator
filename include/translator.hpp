#pragma once
#include <string>


class Translator{

    std::string expression;
    double result = 0.0;

    void Magic();

    public:

    Translator(const std::string& expr);

    double getResult() const;
 
    static double evaluate(const std::string& expr){ //чтобы нам не привязываться к одному объекту

        return Translator(expr).getResult();
    }

};
