#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include "lexical_analysis.hpp"
#include "token.hpp"
#include "translator.hpp"

bool is_assign(const std::vector<Token>& tokens){

    for (const auto& token: tokens){

        if (token.type == TokenType::Equals) {

            return true;
        }
    }

    return false;
}

int main(){
    
    std::string input;
    Translator translator;

    std::cout << "Write the expression" << '\n';

    while (std::getline(std::cin, input)){

        if (input.empty()) {
            
            continue;
        }

        try {

            translator.execute(input);

            std::vector<Token> tokens = LexAnalysis(input).getTokens();

            if (is_assign(tokens)) {

                std::cout << "The value " << translator.getResult() <<
                " was successfully written to var " << tokens[0].name << '\n';
            }

            else {

                std::cout << "Result: " << translator.getResult() << '\n';
            }
        }

        catch (const std::exception& exc){ 

            std::cerr << "Errror: " << exc.what() << '\n';
        }

        std::cout << "Write the expression" << '\n';
    }

    return 0;
}
