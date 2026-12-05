#include "evaluator.hpp"
#include "stack.hpp"
#include "token.hpp"
#include <stdexcept>
#include <cmath>

void Evaluator::calculate(){

    Stack<Token> stack{};

    double tmp = 0;

    for (const auto& token : postfix){

        if (token.type == TokenType::Number){
            
            stack.push(token);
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

Evaluator::Evaluator(const std::vector<Token>& postfix) : postfix(postfix) {
    calculate();
}

double Evaluator::getResult() const{

    return result;
}