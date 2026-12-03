#include <exception>
#include <iostream>
#include <string>
#include "translator.hpp"

int main(){

    std::string input;


    while (std::getline(std::cin, input)){

        if (input.empty()) {
            
            continue;
        }

        try {

            std::cout << "Result: " << Translator::evaluate(input) << '\n';
        }

        catch (const std::exception& exc){ 

            std::cerr << "Errror: " << exc.what() << '\n'; //пользуstd::cerr емся полиморфизмом, чтобы выдал нужное исключение, в зависимости от ошибки
        }
    }

    return 0;
}