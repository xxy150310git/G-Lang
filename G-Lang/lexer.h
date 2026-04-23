// lexer.h
#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>

class Lexer {
private:
    std::string source;
    int position;
    char currentChar;
    
    void nextChar();
    void skipWhitespace();
    Token readString();
    Token readNumber();
    Token readKeyword();
    Token skipComment();
    
public:
    Lexer(const std::string& src);
    Token getNextToken();
};

#endif
