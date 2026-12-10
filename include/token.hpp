#pragma once
#include <cstddef>
#include <string>

enum class TokenType{

    Number,
    Plus,
    Minus,
    Mult,
    Div,
    LParen,
    RParen,
    Pow,
    UnarPlus,
    UnarMinus,
    Variable,
    Equals,
    Const,
    Function
};

struct Token{

    TokenType type = TokenType::Number;
    double value = 0.0;
    std::string name = "";
    size_t position = 0;
    

    Token() = default;

    // 4 вида конструктов для удобства
    Token(double value, size_t position): value(value), position(position) {}
    Token(TokenType type, size_t position): type(type), position(position) {}
    Token(TokenType type, std::string name, size_t position): type(type), name(name), position(position) {}
    Token(TokenType type, double value, std::string name, size_t position): type(type), value(value), name(name), position(position) {}

    bool operator==(const Token& tok) const{
        return type == tok.type && value == tok.value && name == tok.name;
    }
};
 

