// interpreter.h
#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "token.h"
#include "lexer.h"
#include "symbol_table.h"
#include "list.h"
#include "function.h"
#include <string>
#include <vector>

class Interpreter {
private:
    Lexer lexer;
    Token currentToken;
    SymbolTable& symbols;
    bool ownsSymbols;
    int returnValue;
    bool hasReturned;
    
    void error(const std::string& msg);
    void nextToken();
    void expect(TokenType type);
    
    // 表达式解析
    int parseExpression();
    
    // 逻辑表达式解析
    bool parseComparison();
    bool parseLogicalNot();
    bool parseLogicalAnd();
    bool parseLogicalOr();
    bool parseCondition();
    
    // 列表相关
    GList* parseListLiteral();
    void parseListOperation();
    
    // 函数相关
    void parseFunctionDefinition();
    int parseFunctionCall(const std::string& funcName);
    std::vector<int> parseArguments();
    void parseReturnStatement();
    
    // 语句解析
    void parsePrintStatement();
    void parseInputStatement();
    void parseAddStatement();
    void parseSetStatement();
    void parseIfStatement();
    void parseForStatement();
    
public:
    Interpreter(const std::string& source);
    Interpreter(const std::string& source, SymbolTable& syms);
    ~Interpreter();
    void interpret();
    
    int getReturnValue() { return returnValue; }
    bool hasReturnedValue() { return hasReturned; }
};

#endif
