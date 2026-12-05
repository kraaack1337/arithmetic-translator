#pragma once
#include <cstddef>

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
    UnarMinus

};

struct Token{

    TokenType type = TokenType::Number;
    double value = 0.0;
    size_t position = 0;

    Token() = default;

    // два вида конструктов для удобства
    Token(double value, size_t position): value(value), position(position) {}
    Token(TokenType type, size_t position): type(type), position(position) {}
    
    bool operator==(const Token& tok) const{
        return type == tok.type && value == tok.value;
    }
};