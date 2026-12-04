#include "lexical_analysis.hpp"
#include "token.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

LexAnalysis::LexAnalysis(const std::string& expr) : expression(expr) {

    analyze();
}

// разбивеам строку на токены, проверяем только на доупустимые символы
void LexAnalysis::analyze(){

    std::string tmp;
    std::string working_expression = expression + ' '; // чтобы не потерять символы если ::INT или ::FRAC
    size_t start_pos = 0;

    size_t i = 0;
    while (i < working_expression.size() && status != StatusLexAnalysis::ERROR ){

        char c = working_expression[i];
        
        switch (status) {

            case StatusLexAnalysis::START:

                start_pos = i;

                if ( c >= '0' && c <= '9') {

                    status = StatusLexAnalysis::INT;
                }

                else if (c == '('){

                    tokens.push_back(Token(TokenType::LParen, i));
                    i++;
                }

                else if (c == '+'){

                    tokens.push_back(Token(TokenType::Plus, i));
                    i++;
                }

                else if (c == '-'){

                    tokens.push_back(Token(TokenType::Minus, i));
                    i++;
                }

                else if (c == '*'){

                    tokens.push_back(Token(TokenType::Mult, i));
                    i++;
                }

                else if (c == '/'){

                    tokens.push_back(Token(TokenType::Div, i));
                    i++;
                }
                
                else if (c == ')'){

                    tokens.push_back(Token(TokenType::RParen, i));
                    i++;
                }

                else if (c == '^'){
                    
                    tokens.push_back(Token(TokenType::Pow, i));
                    i++;
                }

                else if (std::isspace(static_cast<unsigned char>(c))){

                    i++;
                }

               
                else {
                    
                    status = StatusLexAnalysis::ERROR;
                }

                break;

            case StatusLexAnalysis::INT:
                
                if ( c >= '0' && c <= '9') {
                    
                    tmp += c;
                    i++;
                }
                else if (c == '.'){

                    status = StatusLexAnalysis::FRAC_START;
                    tmp += c;
                    i++;
                }

                else if (std::isspace(static_cast<unsigned char>(c)) or
                         c == '*' or
                         c == '+' or
                         c == '-' or
                         c == '/' or
                         c == '(' or
                         c == ')' or
                         c == '^' ){

                    status = StatusLexAnalysis::START;
                    tokens.push_back(Token(std::stod(tmp), start_pos));
                    tmp.clear();
                }

                else{

                    status = StatusLexAnalysis::ERROR;
                }

                break;

            case StatusLexAnalysis::FRAC_START:

                if ( c >= '0' && c <= '9') {
                    
                    tmp += c;
                    i++;
                    status = StatusLexAnalysis::FRAC;
                }

                else{

                   status = StatusLexAnalysis::ERROR;
                }
                
                break;

            case StatusLexAnalysis::FRAC:
                
                if ( c >= '0' && c <= '9') {
                    
                    tmp += c;
                    i++;
                }

                else if (std::isspace(static_cast<unsigned char>(c)) or
                         c == '*' or
                         c == '+' or
                         c == '-' or
                         c == '/' or
                         c == '(' or
                         c == ')' or
                         c == '^' ){

                    status = StatusLexAnalysis::START;
                    tokens.push_back(Token(std::stod(tmp), start_pos));
                    tmp.clear();
                }

                else{

                    status = StatusLexAnalysis::ERROR;
                }

                break;
                

                
        }
    }

    if (status == StatusLexAnalysis::ERROR) {

        throw std::runtime_error("Bad symbol in " + std::to_string(i));
    }
}

const std::vector<Token>& LexAnalysis::getTokens() const{

    return tokens;
}