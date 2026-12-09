#include "evaluator.hpp"
#include "stack.hpp"
#include "token.hpp"
#include <stdexcept>
#include <cmath>
#include <string>
#include <unordered_map>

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