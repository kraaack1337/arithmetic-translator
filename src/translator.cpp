#include "translator.hpp"
#include "postfix_converter.hpp"
#include "token.hpp"
#include "evaluator.hpp"
#include "lexical_analysis.hpp"
#include "syntactic_analysis.hpp"
#include <string>
#include <vector>

void Translator::Magic(){

    std::vector<Token> tokens = LexAnalysis(expression).getTokens();
    SynAnalysis syntax(tokens);
    std::vector<Token> postfix = Postfix_converter(tokens).getPostfix();
    result = Evaluator(postfix, variables).getResult();
}

Translator::Translator(const std::string& expr, std::unordered_map<std::string, double> variables) : expression(expr), variables(variables) {

    Magic();
}

double Translator::getResult() const{

    return result;
}

