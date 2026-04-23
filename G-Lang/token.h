// token.h
#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum TokenType {
    // 列表相关
    TOKEN_LBRACKET,     // [
    TOKEN_RBRACKET,     // ]
    TOKEN_LIST,         // list
    TOKEN_INSERT,       // insert
    TOKEN_REMOVE,       // remove
    TOKEN_APPEND,       // append
    TOKEN_REPLACE,      // replace
    TOKEN_SORT,         // sort
    TOKEN_CLEAR,        // clear
    TOKEN_LENGTH,       // length
    TOKEN_TRUE,         // true
    TOKEN_FALSE,        // false
    
    // 函数相关
    TOKEN_FUNC,         // func
    TOKEN_RETURN,       // return
    
    // 基本关键字
    TOKEN_OUT,
    TOKEN_IN,
    TOKEN_ADD,
    TOKEN_SET,
    
    // 控制流
    TOKEN_IF,
    TOKEN_BEGIN,
    TOKEN_END,
    TOKEN_ELSE,
    TOKEN_ELIF,
    
    // 循环
    TOKEN_FOR,
    TOKEN_RANGE,
    TOKEN_COMMA,
    
    // 逻辑运算符
    TOKEN_AND,
    TOKEN_OR,
    TOKEN_NOT,
    
    // 比较运算符
    TOKEN_EQ,
    TOKEN_NE,
    TOKEN_GT,
    TOKEN_LT,
    TOKEN_GE,
    TOKEN_LE,
    
    // 基本符号
    TOKEN_COLON,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_IDENT,
    
    // 算术运算符
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MUL,
    TOKEN_DIV,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    
    // 其他
    TOKEN_COMMENT,
    TOKEN_EOF,
    TOKEN_ERROR
};

struct Token {
    TokenType type;
    std::string value;
    
    Token(TokenType t = TOKEN_ERROR, const std::string& v = "") 
        : type(t), value(v) {}
};

#endif
