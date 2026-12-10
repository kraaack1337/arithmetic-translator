#include "lexical_analysis.hpp"
#include "token.hpp"
#include <cstddef>
#include <numbers>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

const std::unordered_map<std::string, double> Constants = {
    {"pi", std::numbers::pi},
    {"e", std::numbers::e},
    {"PI", std::numbers::pi},
    {"E", std::numbers::e}
};

const std::unordered_set<std::string> Functions = {

    "sin",
    "cos",
    "tan",
    "sqrt",
    "ln",
    "log10",
    "abs",
    "exp",
    "asin",
    "acos",
    "atan"
};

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

                else if( (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'){

                    status = StatusLexAnalysis::IN_WORD;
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

                else if (c == '='){

                    tokens.push_back(Token(TokenType::Equals, i));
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

                else if (std::isspace(static_cast<unsigned char>(c)) ||
                         c == '*' ||
                         c == '+' ||
                         c == '-' ||
                         c == '/' ||
                         c == '(' ||
                         c == ')' ||
                         c == '^' ||
                         c == '=' ){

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

                else if (std::isspace(static_cast<unsigned char>(c)) ||
                         c == '*' ||
                         c == '+' ||
                         c == '-' ||
                         c == '/' ||
                         c == '(' ||
                         c == ')' ||
                         c == '^' ||
                         c == '=' ){

                    status = StatusLexAnalysis::START;
                    tokens.push_back(Token(std::stod(tmp), start_pos));
                    tmp.clear();
                }

                else{

                    status = StatusLexAnalysis::ERROR;
                }

                break;

            case StatusLexAnalysis::IN_WORD:

                if ( (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || (c >= '0' && c <= '9')){

                    tmp += c;
                    i++;
                }

                else if (std::isspace(static_cast<unsigned char>(c)) ||
                         c == '*' ||
                         c == '+' ||
                         c == '-' ||
                         c == '/' ||
                         c == '(' ||
                         c == ')' ||
                         c == '^' ||
                         c == '=' ){

                    status = StatusLexAnalysis::START;
                    
                    auto it = Constants.find(tmp);
                    
                    auto it1 = Functions.find(tmp);
                    
                    if (it != Constants.end()) {

                        tokens.push_back(Token(TokenType::Const, it->second, tmp, start_pos));
                        
                    }

                    else if (it1 != Functions.end()) {

                        tokens.push_back(Token(TokenType::Function, tmp, start_pos));
    
                    }

                    else {

                        tokens.push_back(Token(TokenType::Variable, tmp, start_pos)); 
                    }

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