// lexer.cpp
#include "lexer.h"
#include <cctype>
#include <iostream>
using namespace std;

Lexer::Lexer(const string& src) : source(src), position(-1) {
    nextChar();
}

void Lexer::nextChar() {
    position++;
    if (position < (int)source.length()) {
        currentChar = source[position];
    } else {
        currentChar = '\0';
    }
}

void Lexer::skipWhitespace() {
    while (currentChar == ' ' || currentChar == '\t' || 
           currentChar == '\n' || currentChar == '\r') {
        nextChar();
    }
}

Token Lexer::skipComment() {
    while (currentChar != '\n' && currentChar != '\0') {
        nextChar();
    }
    return Token(TOKEN_COMMENT, "");
}

Token Lexer::readString() {
    string result;
    nextChar();  // 跳过开头的"
    
    while (currentChar != '"' && currentChar != '\0') {
        result += currentChar;
        nextChar();
    }
    
    if (currentChar == '"') {
        nextChar();
        return Token(TOKEN_STRING, result);
    }
    return Token(TOKEN_ERROR, "Unterminated string");
}

Token Lexer::readNumber() {
    string result;
    while (isdigit(currentChar)) {
        result += currentChar;
        nextChar();
    }
    return Token(TOKEN_NUMBER, result);
}

Token Lexer::readKeyword() {
    string result;
    while (isalpha(currentChar)) {
        result += currentChar;
        nextChar();
    }
    
    if (result == "out") {
        return Token(TOKEN_OUT, result);
    }
    else if (result == "in") {
        return Token(TOKEN_IN, result);
    }
    else if (result == "add") {
        return Token(TOKEN_ADD, result);
    }
    else if (result == "set") {
        return Token(TOKEN_SET, result);
    }
    else if (result == "if") {
        return Token(TOKEN_IF, result);
    }
    else if (result == "begin") {
        return Token(TOKEN_BEGIN, result);
    }
    else if (result == "end") {
        return Token(TOKEN_END, result);
    }
    else if (result == "else") {
        return Token(TOKEN_ELSE, result);
    }
    else if (result == "elif") {
        return Token(TOKEN_ELIF, result);
    }
    else if (result == "for") {
        return Token(TOKEN_FOR, result);
    }
    else if (result == "range") {
        return Token(TOKEN_RANGE, result);
    }
    else if (result == "func") {
        return Token(TOKEN_FUNC, result);
    }
    else if (result == "return") {
        return Token(TOKEN_RETURN, result);
    }
    else if (result == "list") {
        return Token(TOKEN_LIST, result);
    }
    else if (result == "insert") {
        return Token(TOKEN_INSERT, result);
    }
    else if (result == "remove") {
        return Token(TOKEN_REMOVE, result);
    }
    else if (result == "append") {
        return Token(TOKEN_APPEND, result);
    }
    else if (result == "replace") {
        return Token(TOKEN_REPLACE, result);
    }
    else if (result == "sort") {
        return Token(TOKEN_SORT, result);
    }
    else if (result == "clear") {
        return Token(TOKEN_CLEAR, result);
    }
    else if (result == "length") {
        return Token(TOKEN_LENGTH, result);
    }
    else if (result == "true") {
        return Token(TOKEN_TRUE, result);
    }
    else if (result == "false") {
        return Token(TOKEN_FALSE, result);
    }
    else if (result == "and") {
        return Token(TOKEN_AND, result);
    }
    else if (result == "or") {
        return Token(TOKEN_OR, result);
    }
    else if (result == "not") {
        return Token(TOKEN_NOT, result);
    }
    else {
        return Token(TOKEN_IDENT, result);
    }
}

Token Lexer::getNextToken() {
    skipWhitespace();
    
    if (currentChar == '\0') {
        return Token(TOKEN_EOF, "");
    }
    
    if (currentChar == '#') {
        skipComment();
        return getNextToken();
    }
    
    if (currentChar == '"') {
        return readString();
    }
    
    if (currentChar == ':') {
        nextChar();
        return Token(TOKEN_COLON, ":");
    }
    
    if (currentChar == ',') {
        nextChar();
        return Token(TOKEN_COMMA, ",");
    }
    
    if (currentChar == '[') {
        nextChar();
        return Token(TOKEN_LBRACKET, "[");
    }
    
    if (currentChar == ']') {
        nextChar();
        return Token(TOKEN_RBRACKET, "]");
    }
    
    if (currentChar == '=') {
        nextChar();
        if (currentChar == '=') {
            nextChar();
            return Token(TOKEN_EQ, "==");
        }
        return Token(TOKEN_EQ, "=");
    }
    
    if (currentChar == '!') {
        nextChar();
        if (currentChar == '=') {
            nextChar();
            return Token(TOKEN_NE, "!=");
        }
        return Token(TOKEN_ERROR, "!");
    }
    
    if (currentChar == '>') {
        nextChar();
        if (currentChar == '=') {
            nextChar();
            return Token(TOKEN_GE, ">=");
        }
        return Token(TOKEN_GT, ">");
    }
    
    if (currentChar == '<') {
        nextChar();
        if (currentChar == '=') {
            nextChar();
            return Token(TOKEN_LE, "<=");
        }
        return Token(TOKEN_LT, "<");
    }
    
    if (currentChar == '+') {
        nextChar();
        return Token(TOKEN_PLUS, "+");
    }
    
    if (currentChar == '-') {
        nextChar();
        return Token(TOKEN_MINUS, "-");
    }
    
    if (currentChar == '*') {
        nextChar();
        return Token(TOKEN_MUL, "*");
    }
    
    if (currentChar == '/') {
        nextChar();
        return Token(TOKEN_DIV, "/");
    }
    
    if (currentChar == '(') {
        nextChar();
        return Token(TOKEN_LPAREN, "(");
    }
    
    if (currentChar == ')') {
        nextChar();
        return Token(TOKEN_RPAREN, ")");
    }
    
    if (isdigit(currentChar)) {
        return readNumber();
    }
    
    if (isalpha(currentChar)) {
        return readKeyword();
    }
    
    string error(1, currentChar);
    nextChar();
    return Token(TOKEN_ERROR, "Unexpected character: " + error);
}
