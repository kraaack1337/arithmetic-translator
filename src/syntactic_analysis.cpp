#include "syntactic_analysis.hpp"
#include "token.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>

void SynAnalysis::analyze(){

    size_t i = 0; //объявляем тут, а не в for для области видимости
    size_t error_ind = 0;

    for (; i < tokens.size() && status != StatusSynAnalysis::ERROR; i++){

        Token token = tokens[i];
        error_ind = token.position; 

        switch (status) {


            case StatusSynAnalysis::START:

                if (token.type == TokenType::LParen){
                    
                    paren_count++;
                }

                else if (token.type == TokenType::Number   ||
                         token.type == TokenType::Variable ||
                         token.type == TokenType::Const      ){

                    status = StatusSynAnalysis::AFTER_OPERAND;
                }

                else if (token.type == TokenType::Plus){ // "+?" or "...+(" , то это унарный плюс

                    tokens[i].type = TokenType::UnarPlus; // меняем токен в массиве токенов
                    status = StatusSynAnalysis::AFTER_UNARY_OPERATOR;
                }

                else if (token.type == TokenType::Function){

                    status = StatusSynAnalysis::AFTER_FUNC;
                }

                else if (token.type == TokenType::Minus){   // "-?" or "...-(" , то это унарный минус

                    tokens[i].type = TokenType::UnarMinus;
                    status = StatusSynAnalysis::AFTER_UNARY_OPERATOR;
                }

                else{

                    status = StatusSynAnalysis::ERROR;
                }

                break;

            case StatusSynAnalysis::AFTER_OPERAND:

                if (token.type == TokenType::Div   ||
                    token.type == TokenType::Minus ||
                    token.type == TokenType::Mult  ||
                    token.type == TokenType::Plus  ||
                    token.type == TokenType::Pow) {

                        status = StatusSynAnalysis::AFTER_OPERATOR;
                    }

                else if (token.type == TokenType::RParen){

                    status = StatusSynAnalysis::AFTER_RPAREN;
                    paren_count--;

                    if (paren_count < 0) { status = StatusSynAnalysis::ERROR; }
                }

                else{
                    
                    status = StatusSynAnalysis::ERROR;
                }

                break;

            case StatusSynAnalysis::AFTER_OPERATOR:

                if (token.type == TokenType::Number   ||
                    token.type == TokenType::Variable ||
                    token.type == TokenType::Const      ){

                    status = StatusSynAnalysis::AFTER_OPERAND;
                }

                else if (token.type == TokenType::LParen){

                    status = StatusSynAnalysis::START;
                    paren_count++;
                }

                else if (token.type == TokenType::Plus){ // "op+" , то это унарный плюс

                    tokens[i].type = TokenType::UnarPlus; 
                    status = StatusSynAnalysis::AFTER_UNARY_OPERATOR;
                }

                else if (token.type == TokenType::Minus){   // "op-", то это унарный минус

                    tokens[i].type = TokenType::UnarMinus;
                    status = StatusSynAnalysis::AFTER_UNARY_OPERATOR;
                }

                else if (token.type == TokenType::Function){

                    status = StatusSynAnalysis::AFTER_FUNC;
                }

                else{

                    status = StatusSynAnalysis::ERROR;
                }

                break;
                
            case StatusSynAnalysis::AFTER_RPAREN:

                if (token.type == TokenType::RParen){

                    paren_count--;

                    if (paren_count < 0) { status = StatusSynAnalysis::ERROR; }
                }

                else if (token.type == TokenType::Div ||
                    token.type == TokenType::Minus ||
                    token.type == TokenType::Mult ||
                    token.type == TokenType::Plus ||
                    token.type == TokenType::Pow    ) {

                        status = StatusSynAnalysis::AFTER_OPERATOR;
                    }

                else {

                    status = StatusSynAnalysis::ERROR;
                }

                break;
            
            case StatusSynAnalysis::AFTER_UNARY_OPERATOR:
                
                if (token.type == TokenType::Number   ||
                    token.type == TokenType::Variable ||
                    token.type == TokenType::Const      ){

                    status = StatusSynAnalysis::AFTER_OPERAND;
                }

                else if (token.type == TokenType::Minus){

                    tokens[i].type = TokenType::UnarMinus;
                }

                else if (token.type == TokenType::Plus){
                    
                    tokens[i].type = TokenType::UnarPlus;
                }

                else if (token.type == TokenType::LParen){

                    status = StatusSynAnalysis::START;
                    paren_count++;
                }

                else if (token.type == TokenType::Function){

                    status = StatusSynAnalysis::AFTER_FUNC;
                }

                else {

                    status = StatusSynAnalysis::ERROR;
                }

                break;
            
            case StatusSynAnalysis::AFTER_FUNC:

                if (token.type == TokenType::LParen) {

                    paren_count++;
                    status = StatusSynAnalysis::START;
                }

                else {

                    status = StatusSynAnalysis::ERROR;
                }
            default: break;

        }

    }

    if (status != StatusSynAnalysis::AFTER_RPAREN &&
        status != StatusSynAnalysis::AFTER_OPERAND ){

        throw std::runtime_error("Syntax error in token " + std::to_string(error_ind));      
    }

    if (paren_count != 0){

        throw std::runtime_error("Syntax error: paren not balanced");
    }
}

SynAnalysis::SynAnalysis(std::vector<Token>& tok) : tokens(tok) {

    analyze();
}