#include "translator.hpp"
#include "postfix_converter.hpp"
#include "token.hpp"
#include "evaluator.hpp"
#include "lexical_analysis.hpp"
#include "syntactic_analysis.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>



Translator::Translator(const std::string& expr, std::unordered_map<std::string, double> variables) : expression(expr), variables(variables) {

    execute(expression);
}

double Translator::getResult() const{

    return result;
}

void Translator::execute(const std::string &expr) {

    std::vector<Token> tokens = LexAnalysis(expr).getTokens();

    size_t equals_count = 0;

    for (const auto& token: tokens) { // ищем =

        if (token.type == TokenType::Equals){

            equals_count++;
        }
    }

    if (equals_count == 0){

        SynAnalysis Syntax(tokens);
        std::vector<Token> postfix = Postfix_converter(tokens).getPostfix();

        result = Evaluator(postfix, variables).getResult();
        
    }

    else if (equals_count == 1) {

        if (tokens.size() >= 3 && tokens[0].type == TokenType::Variable && tokens[1].type == TokenType::Equals) {

            std::vector<Token> tokens1(tokens.begin() + 2, tokens.end());

            SynAnalysis Syntax(tokens1);
            std::vector<Token> postfix = Postfix_converter(tokens1).getPostfix();

            double tmp = Evaluator(postfix, variables).getResult();

            variables.insert_or_assign(tokens[0].name, tmp);

            result = tmp;
        }

        else {

            throw std::runtime_error("Invalid characters for this operation");
        }
    }

    else {

        throw std::runtime_error("To many equals marks");
    }

    
}