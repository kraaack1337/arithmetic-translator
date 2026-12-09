#pragma once
#include <string>
#include <unordered_map>


class Translator{

    std::string expression;
    double result = 0.0;
    std::unordered_map<std::string, double> variables;
    
    

    public:

    // первый вариант использовнаия транслятора - создать объект и методично, в вайле вызывать execute() и getResult(), чтобы была "память" по переменным
    Translator() = default;

    Translator(const std::string& expr, std::unordered_map<std::string, double> variables = {});

    double getResult() const;
    
    void execute(const std::string& expr);

    // второй вариант использовнаия транслятора - "транслятор - одноразка" - создать, посчитать, забыть (в таком режиме нельзя работать с переменными)
    static double evaluate(const std::string& expr, std::unordered_map<std::string, double> variables = {}){ 

        return Translator(expr, variables).getResult();
    }
    
};
