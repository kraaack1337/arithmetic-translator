#include <exception>
#include <iostream>
#include <string>
#include "translator.hpp"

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
            std::cout << "Result: " << translator.getResult() << '\n';
        }

        catch (const std::exception& exc){ 

            std::cerr << "Errror: " << exc.what() << '\n';
        }

        std::cout << "Write the expression" << '\n';
    }

    return 0;
}