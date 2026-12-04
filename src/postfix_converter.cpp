#include "postfix_converter.hpp"
#include "stack.hpp"
#include "token.hpp"

int Postfix_converter::getPriority(TokenType type) const{
    
    switch (type) {

        case TokenType::LParen:

            return 0;

        case TokenType::Plus:

            return 1;

        case TokenType::Minus:

            return 1;

        case TokenType::Div:

            return 2;

        case TokenType::Mult:

            return 2;
        
        case TokenType::Pow:

            return 3;
        
        default: return -1;
    }
}

void Postfix_converter::convert(){

    Stack<Token> stack{};

    for (const auto& token : infix){

        if (token.type == TokenType::Number){

            postfix.push_back(token);
        }

        else if (token.type == TokenType::LParen){

            stack.push(token);
        }

        else if (token.type == TokenType::RParen){

            // как пришла правая скобка - выкидываем наш стек в постфикс
            while (!stack.empty() && stack.top().type != TokenType::LParen) {
                
                postfix.push_back(stack.top()); stack.pop();
            }

            stack.pop(); // удаляем левую скобку
        }
        
        else {
            
            // если пришел слабый оператор, то кидаем в постфикс все операторы сильнее него, а его в стек
            while (!stack.empty() && getPriority(stack.top().type) >= getPriority(token.type)) { // 

                postfix.push_back(stack.top()); stack.pop();
            }

            stack.push(token);
            
        }
    }

    while (!stack.empty()) {

        postfix.push_back(stack.top()); stack.pop();
    }
}

Postfix_converter::Postfix_converter(const std::vector<Token>& tokens) : infix(tokens) {

    convert();
}

const std::vector<Token>& Postfix_converter::getPostfix() const{

    return postfix;
}