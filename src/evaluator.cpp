#include "evaluator.hpp"
#include "stack.hpp"
#include "token.hpp"
#include <stdexcept>
#include <cmath>
#include <string>
#include <unordered_map>
#include <functional>

const std::unordered_map<std::string, std::function<double(double)>> MathFunctions = {
    {"sin",   [](double x) { return std::sin(x); }},
    {"cos",   [](double x) { return std::cos(x); }},
    {"tan",   [](double x) { return std::tan(x); }},
    {"abs",   [](double x) { return std::abs(x); }},
    {"exp",   [](double x) { return std::exp(x); }},
    {"atan",  [](double x) { return std::atan(x); }},
    {"sqrt",  [](double x) {
        if (x < 0.0) throw std::runtime_error("sqrt domain error"); 
        return std::sqrt(x);
    }},
    {"ln",    [](double x) {
        if (x <= 0.0) throw std::runtime_error("ln domain error");
        return std::log(x);
    }},
    {"log10", [](double x) {
        if (x <= 0.0) throw std::runtime_error("log10 domain error");
        return std::log10(x);
    }},
    {"asin",  [](double x) {
        if (x < -1.0 || x > 1.0) throw std::runtime_error("asin domain error");
        return std::asin(x);
    }},
    {"acos", [](double x) {
        if (x < -1.0 || x > 1.0) throw std::runtime_error("acos domain error");
        return std::acos(x);
    }}
};

void Evaluator::calculate(){

    Stack<Token> stack{};

    double tmp = 0;

    for (const auto& token : postfix){

        if (token.type == TokenType::Number || token.type == TokenType::Const) {

            stack.push(token);
        }

        else if (token.type == TokenType::Variable) {

            auto it = variables.find(token.name);

            if (it == variables.end()) {

                throw std::runtime_error("Unknown variable: " + token.name);
            }

            stack.push(Token(it->second, token.position));
        }

        else if (token.type == TokenType::UnarMinus || token.type == TokenType::UnarPlus){

            
            tmp = stack.top().value; stack.pop();
            
            switch (token.type) {

                case TokenType::UnarMinus:

                    tmp = -tmp;

                    break;

                case TokenType::UnarPlus:


                    break;

                default: break;
            }

            stack.push(Token(tmp, 0));
        }

        else if (token.type == TokenType::Function) {

            auto it = MathFunctions.find(token.name);

            
            tmp = stack.top().value; stack.pop();
            
            stack.push(Token((it->second) (tmp), 0));
            
        }
        else {

            double second = stack.top().value; stack.pop();
            double first = stack.top().value; stack.pop();
            
            switch (token.type) {
                
                case TokenType::Div:

                if (second == 0){

                    throw std::runtime_error("Div by zero");
                }
                    tmp = first / second;

                    break;

                case TokenType::Plus:

                    tmp = first + second;

                    break;

                case TokenType::Minus:

                    tmp = first - second;

                    break;

                case TokenType::Mult:

                    tmp = first * second;

                    break;

                case TokenType::Pow: 

                    tmp = std::pow(first, second);

                    break;
  
                default: break;
            }

            stack.push(Token(tmp, 0));

        }
    }

    if (!stack.empty()) {

        result = stack.top().value;
    }
}

Evaluator::Evaluator(const std::vector<Token>& postfix, std::unordered_map<std::string, double> variables) : postfix(postfix), variables(variables) {
    
    calculate();
}

double Evaluator::getResult() const{

    return result;
}