// interpreter.cpp
#include "interpreter.h"
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <sstream> 
#include <vector>
using namespace std;

// 构造函数：独立符号表
Interpreter::Interpreter(const string& source) 
    : lexer(source), symbols(*(new SymbolTable())), ownsSymbols(true), returnValue(0), hasReturned(false) {
    nextToken();
}

// 构造函数：共享符号表
Interpreter::Interpreter(const string& source, SymbolTable& syms) 
    : lexer(source), symbols(syms), ownsSymbols(false), returnValue(0), hasReturned(false) {
    nextToken();
}

// 析构函数
Interpreter::~Interpreter() {
    if (ownsSymbols) {
        delete &symbols;
    }
}

void Interpreter::error(const string& msg) {
    cerr << "错误: " << msg << endl;
    exit(1);
}

void Interpreter::nextToken() {
    currentToken = lexer.getNextToken();
}

void Interpreter::expect(TokenType type) {
    if (currentToken.type == type) {
        nextToken();
    } else {
        error("语法错误");
    }
}

// ==================== 参数解析 ====================

vector<int> Interpreter::parseArguments() {
    vector<int> args;
    
    nextToken();  // 消耗 (
    
    if (currentToken.type == TOKEN_RPAREN) {
        nextToken();
        return args;
    }
    
    int val = parseExpression();
    args.push_back(val);
    
    while (currentToken.type == TOKEN_COMMA) {
        nextToken();
        val = parseExpression();
        args.push_back(val);
    }
    
    if (currentToken.type != TOKEN_RPAREN) {
        error("函数调用缺少)");
    }
    nextToken();
    
    return args;
}

// ==================== Return 语句 ====================

void Interpreter::parseReturnStatement() {
    expect(TOKEN_RETURN);
    
    returnValue = parseExpression();
    hasReturned = true;
    
    while (currentToken.type != TOKEN_END && currentToken.type != TOKEN_EOF) {
        nextToken();
    }
}

// ==================== 函数调用 ====================

int Interpreter::parseFunctionCall(const string& funcName) {
    GFunction* func = symbols.getFunction(funcName);
    if (func == NULL) {
        error("函数未定义: " + funcName);
    }
    
    if (currentToken.type != TOKEN_IDENT || currentToken.value != funcName) {
        error("函数调用格式错误");
    }
    
    nextToken();  // 消耗函数名
    
    if (currentToken.type != TOKEN_LPAREN) {
        error("函数调用需要(");
    }
    
    vector<int> args = parseArguments();
    
    if ((int)args.size() != func->getParamCount()) {
        char buffer[100];
        sprintf(buffer, "函数 %s 需要 %d 个参数，但提供了 %d 个", 
                funcName.c_str(), func->getParamCount(), (int)args.size());
        error(buffer);
    }
    
    SymbolTable localSymbols;
    
    for (int i = 0; i < (int)args.size(); i++) {
        string paramName = func->getParamName(i);
        localSymbols.addNumber(paramName, args[i]);
    }
    
    string funcBody = func->getBody();
    
    Interpreter funcInterpreter(funcBody, localSymbols);
    funcInterpreter.interpret();
    
    int result = 0;
    if (funcInterpreter.hasReturnedValue()) {
        result = funcInterpreter.getReturnValue();
    }
    
    return result;
}

// ==================== 函数定义 ====================

void Interpreter::parseFunctionDefinition() {
    expect(TOKEN_FUNC);
    
    if (currentToken.type != TOKEN_IDENT) {
        error("函数定义需要函数名");
    }
    string funcName = currentToken.value;
    nextToken();
    
    vector<string> params;
    
    if (currentToken.type != TOKEN_LPAREN) {
        error("函数名后面需要(");
    }
    nextToken();
    
    if (currentToken.type == TOKEN_RPAREN) {
        nextToken();
    } else {
        if (currentToken.type != TOKEN_IDENT) {
            error("参数需要是标识符");
        }
        params.push_back(currentToken.value);
        nextToken();
        
        while (currentToken.type == TOKEN_COMMA) {
            nextToken();
            if (currentToken.type != TOKEN_IDENT) {
                error("参数需要是标识符");
            }
            params.push_back(currentToken.value);
            nextToken();
        }
        
        if (currentToken.type != TOKEN_RPAREN) {
            error("参数列表缺少)");
        }
        nextToken();
    }
    
    if (currentToken.type != TOKEN_COLON) {
        error("函数参数后面需要:");
    }
    nextToken();
    
    string funcBody;
    int nestedLevel = 1;
    
    while (currentToken.type != TOKEN_EOF) {
        if (currentToken.type == TOKEN_FUNC || currentToken.type == TOKEN_IF || 
            currentToken.type == TOKEN_FOR) {
            nestedLevel++;
        }
        else if (currentToken.type == TOKEN_END) {
            nestedLevel--;
            if (nestedLevel == 0) {
                nextToken();
                break;
            }
        }
        
        if (currentToken.type == TOKEN_STRING) {
            funcBody += "\"" + currentToken.value + "\" ";
        }
        else if (currentToken.type == TOKEN_OUT) {
            funcBody += "out ";
        }
        else if (currentToken.type == TOKEN_COLON) {
            funcBody += ": ";
        }
        else if (currentToken.type == TOKEN_IDENT) {
            funcBody += currentToken.value + " ";
        }
        else if (currentToken.type == TOKEN_NUMBER) {
            funcBody += currentToken.value + " ";
        }
        else if (currentToken.type == TOKEN_RETURN) {
            funcBody += "return ";
        }
        else if (currentToken.type == TOKEN_LPAREN) {
            funcBody += "( ";
        }
        else if (currentToken.type == TOKEN_RPAREN) {
            funcBody += ") ";
        }
        else if (currentToken.type == TOKEN_COMMA) {
            funcBody += ", ";
        }
        else if (currentToken.type == TOKEN_PLUS) {
            funcBody += "+ ";
        }
        else if (currentToken.type == TOKEN_MINUS) {
            funcBody += "- ";
        }
        else if (currentToken.type == TOKEN_MUL) {
            funcBody += "* ";
        }
        else if (currentToken.type == TOKEN_DIV) {
            funcBody += "/ ";
        }
        else if (currentToken.type == TOKEN_IF) {
            funcBody += "if ";
        }
        else if (currentToken.type == TOKEN_BEGIN) {
            funcBody += "begin ";
        }
        else if (currentToken.type == TOKEN_ELSE) {
            funcBody += "else ";
        }
        else if (currentToken.type == TOKEN_ELIF) {
            funcBody += "elif ";
        }
        else if (currentToken.type == TOKEN_FOR) {
            funcBody += "for ";
        }
        else if (currentToken.type == TOKEN_RANGE) {
            funcBody += "range ";
        }
        else {
            funcBody += currentToken.value + " ";
        }
        
        nextToken();
    }
    
    GFunction* func = new GFunction(funcName, params, funcBody);
    symbols.addFunction(funcName, func);
}

// ==================== 列表相关 ====================

GList* Interpreter::parseListLiteral() {
    GList* list = new GList();
    
    expect(TOKEN_LBRACKET);
    
    if (currentToken.type == TOKEN_RBRACKET) {
        nextToken();
        return list;
    }
    
    if (currentToken.type != TOKEN_NUMBER) {
        error("列表元素必须是数字");
    }
    int val = atoi(currentToken.value.c_str());
    list->append(val);
    nextToken();
    
    while (currentToken.type == TOKEN_COMMA) {
        nextToken();
        
        if (currentToken.type != TOKEN_NUMBER) {
            error("列表元素必须是数字");
        }
        val = atoi(currentToken.value.c_str());
        list->append(val);
        nextToken();
    }
    
    if (currentToken.type != TOKEN_RBRACKET) {
        error("列表缺少]");
    }
    nextToken();
    
    return list;
}

void Interpreter::parseListOperation() {
    if (currentToken.type != TOKEN_IDENT) {
        error("需要列表名");
    }
    string listName = currentToken.value;
    nextToken();
    
    GList* list = symbols.getList(listName);
    if (list == NULL) {
        error("列表不存在: " + listName);
    }
    
    if (currentToken.type == TOKEN_APPEND) {
        nextToken();
        if (currentToken.type != TOKEN_LPAREN) {
            error("append后面需要(");
        }
        nextToken();
        
        int val = parseExpression();
        list->append(val);
        
        if (currentToken.type != TOKEN_RPAREN) {
            error("缺少)");
        }
        nextToken();
    }
    else if (currentToken.type == TOKEN_INSERT) {
        nextToken();
        if (currentToken.type != TOKEN_LPAREN) {
            error("insert后面需要(");
        }
        nextToken();
        
        int pos = parseExpression();
        
        if (currentToken.type != TOKEN_COMMA) {
            error("insert中需要逗号");
        }
        nextToken();
        
        int val = parseExpression();
        list->insert(pos, val);
        
        if (currentToken.type != TOKEN_RPAREN) {
            error("缺少)");
        }
        nextToken();
    }
    else if (currentToken.type == TOKEN_REMOVE) {
        nextToken();
        if (currentToken.type != TOKEN_LPAREN) {
            error("remove后面需要(");
        }
        nextToken();
        
        int val = parseExpression();
        list->remove(val);
        
        if (currentToken.type != TOKEN_RPAREN) {
            error("缺少)");
        }
        nextToken();
    }
    else if (currentToken.type == TOKEN_REPLACE) {
        nextToken();
        if (currentToken.type != TOKEN_LPAREN) {
            error("replace后面需要(");
        }
        nextToken();
        
        int pos = parseExpression();
        
        if (currentToken.type != TOKEN_COMMA) {
            error("replace中需要逗号");
        }
        nextToken();
        
        int val = parseExpression();
        list->replace(pos, val);
        
        if (currentToken.type != TOKEN_RPAREN) {
            error("缺少)");
        }
        nextToken();
    }
    else if (currentToken.type == TOKEN_SORT) {
        nextToken();
        bool ascending = true;
        
        if (currentToken.type == TOKEN_LPAREN) {
            nextToken();
            if (currentToken.type == TOKEN_TRUE) {
                ascending = true;
                nextToken();
            }
            else if (currentToken.type == TOKEN_FALSE) {
                ascending = false;
                nextToken();
            }
            if (currentToken.type != TOKEN_RPAREN) {
                error("缺少)");
            }
            nextToken();
        }
        list->sort(ascending);
    }
    else if (currentToken.type == TOKEN_CLEAR) {
        nextToken();
        if (currentToken.type == TOKEN_LPAREN) {
            nextToken();
            if (currentToken.type != TOKEN_RPAREN) {
                error("clear后面需要()");
            }
            nextToken();
        }
        list->clear();
    }
    else if (currentToken.type == TOKEN_LENGTH) {
        nextToken();
        if (currentToken.type == TOKEN_LPAREN) {
            nextToken();
            if (currentToken.type != TOKEN_RPAREN) {
                error("length后面需要()");
            }
            nextToken();
        }
        cout << list->length() << endl;
    }
    else {
        error("未知的列表操作");
    }
}

// ==================== 表达式解析 ====================

int Interpreter::parseExpression() {
    if (currentToken.type == TOKEN_NUMBER) {
        int val = atoi(currentToken.value.c_str());
        nextToken();
        return val;
    }
    else if (currentToken.type == TOKEN_IDENT) {
        string name = currentToken.value;
        
        Token next = lexer.getNextToken();
        if (next.type == TOKEN_LPAREN) {
            return parseFunctionCall(name);
        }
        
        Token saveToken = currentToken;
        nextToken();
        
        if (currentToken.type == TOKEN_LBRACKET) {
            nextToken();
            int index = parseExpression();
            
            if (currentToken.type != TOKEN_RBRACKET) {
                error("缺少]");
            }
            nextToken();
            
            GList* list = symbols.getList(name);
            if (list == NULL) {
                error("列表不存在: " + name);
            }
            
            if (index < 0 || index >= list->length()) {
                error("索引超出范围");
            }
            return list->get(index);
        }
        else {
            currentToken = saveToken;
            if (!symbols.exists(name)) error("变量未定义: " + name);
            if (symbols.getType(name) != TYPE_NUMBER) {
                error("变量不是数字类型: " + name);
            }
            int val = symbols.getNumber(name);
            nextToken();
            return val;
        }
    }
    error("表达式错误");
    return 0;
}

// ==================== 基本语句 ====================

void Interpreter::parsePrintStatement() {
    expect(TOKEN_OUT);
    expect(TOKEN_COLON);
    
    if (currentToken.type == TOKEN_STRING) {
        cout << currentToken.value << endl;
        nextToken();
    } else {
        int val = parseExpression();
        cout << val << endl;
    }
}

void Interpreter::parseInputStatement() {
    expect(TOKEN_IN);
    expect(TOKEN_COLON);
    
    if (currentToken.type != TOKEN_IDENT) {
        error("in后面需要变量名");
    }
    
    string varName = currentToken.value;
    nextToken();
    
    if (!symbols.exists(varName)) {
        symbols.addNumber(varName, 0);
    }
    
    cout << "请输入 " << varName << " 的值: ";
    int inputValue;
    cin >> inputValue;
    
    symbols.setNumber(varName, inputValue);
}

void Interpreter::parseAddStatement() {
    // 消耗 add
    if (currentToken.type != TOKEN_ADD) {
        error("需要add");
    }
    nextToken();  // 消耗 add
    
    // 获取变量名
    if (currentToken.type != TOKEN_IDENT) {
        error("add后面需要变量名");
    }
    string varName = currentToken.value;
    nextToken();  // 消耗变量名
    
    // 检查是否有 set
    if (currentToken.type == TOKEN_SET) {
        nextToken();  // 消耗 set
        
        // 解析值（数字、变量、或表达式）
        int val = parseExpression();
        symbols.addNumber(varName, val);
    }
    else {
        // 没有 set，默认数字0
        symbols.addNumber(varName, 0);
    }
}

void Interpreter::parseSetStatement() {
    expect(TOKEN_SET);
    
    if (currentToken.type != TOKEN_IDENT) {
        error("set后面需要变量名");
    }
    string varName = currentToken.value;
    nextToken();
    
    if (currentToken.type == TOKEN_LBRACKET) {
        GList* list = symbols.getList(varName);
        if (list == NULL) {
            error("列表不存在: " + varName);
        }
        
        nextToken();
        int index = parseExpression();
        
        if (currentToken.type != TOKEN_RBRACKET) {
            error("缺少]");
        }
        nextToken();
        
        if (currentToken.type != TOKEN_EQ) {
            error("列表赋值需要=");
        }
        nextToken();
        
        int val = parseExpression();
        list->set(index, val);
    } else {
        int val = parseExpression();
        symbols.setNumber(varName, val);
    }
}

// ==================== 逻辑表达式 ====================

bool Interpreter::parseComparison() {
    int left = parseExpression();
    
    if (currentToken.type == TOKEN_GT) {
        nextToken();
        int right = parseExpression();
        return left > right;
    }
    else if (currentToken.type == TOKEN_LT) {
        nextToken();
        int right = parseExpression();
        return left < right;
    }
    else if (currentToken.type == TOKEN_EQ) {
        nextToken();
        int right = parseExpression();
        return left == right;
    }
    else if (currentToken.type == TOKEN_NE) {
        nextToken();
        int right = parseExpression();
        return left != right;
    }
    else if (currentToken.type == TOKEN_GE) {
        nextToken();
        int right = parseExpression();
        return left >= right;
    }
    else if (currentToken.type == TOKEN_LE) {
        nextToken();
        int right = parseExpression();
        return left <= right;
    }
    
    return left != 0;
}

bool Interpreter::parseLogicalNot() {
    if (currentToken.type == TOKEN_NOT) {
        nextToken();
        return !parseLogicalNot();
    }
    return parseComparison();
}

bool Interpreter::parseLogicalAnd() {
    bool left = parseLogicalNot();
    
    while (currentToken.type == TOKEN_AND) {
        nextToken();
        bool right = parseLogicalNot();
        left = left && right;
    }
    
    return left;
}

bool Interpreter::parseLogicalOr() {
    bool left = parseLogicalAnd();
    
    while (currentToken.type == TOKEN_OR) {
        nextToken();
        bool right = parseLogicalAnd();
        left = left || right;
    }
    
    return left;
}

bool Interpreter::parseCondition() {
    return parseLogicalOr();
}

// ==================== if 语句 ====================

void Interpreter::parseIfStatement() {
    expect(TOKEN_IF);
    
    bool condition = parseCondition();
    
    if (currentToken.type != TOKEN_BEGIN) {
        error("if后面需要begin");
    }
    nextToken();
    
    if (condition) {
        while (currentToken.type != TOKEN_END && 
               currentToken.type != TOKEN_ELSE && 
               currentToken.type != TOKEN_ELIF && 
               currentToken.type != TOKEN_EOF) {
            
            switch (currentToken.type) {
                case TOKEN_OUT:
                    parsePrintStatement();
                    break;
                case TOKEN_IN:
                    parseInputStatement();
                    break;
                case TOKEN_ADD:
                    parseAddStatement();
                    break;
                case TOKEN_SET:
                    parseSetStatement();
                    break;
                case TOKEN_IF:
                    parseIfStatement();
                    break;
                case TOKEN_FOR:
                    parseForStatement();
                    break;
                default:
                    if (currentToken.type == TOKEN_IDENT) {
                        parseListOperation();
                    } else {
                        nextToken();
                    }
                    break;
            }
        }
        
        while (currentToken.type != TOKEN_END && currentToken.type != TOKEN_EOF) {
            nextToken();
        }
        if (currentToken.type == TOKEN_END) {
            nextToken();
        }
    } else {
        while (currentToken.type != TOKEN_END && 
               currentToken.type != TOKEN_ELSE && 
               currentToken.type != TOKEN_ELIF && 
               currentToken.type != TOKEN_EOF) {
            nextToken();
        }
        
        if (currentToken.type == TOKEN_ELIF) {
            nextToken();
            parseIfStatement();
        }
        else if (currentToken.type == TOKEN_ELSE) {
            nextToken();
            if (currentToken.type != TOKEN_BEGIN) {
                error("else后面需要begin");
            }
            nextToken();
            
            while (currentToken.type != TOKEN_END && currentToken.type != TOKEN_EOF) {
                switch (currentToken.type) {
                    case TOKEN_OUT:
                        parsePrintStatement();
                        break;
                    case TOKEN_IN:
                        parseInputStatement();
                        break;
                    case TOKEN_ADD:
                        parseAddStatement();
                        break;
                    case TOKEN_SET:
                        parseSetStatement();
                        break;
                    case TOKEN_IF:
                        parseIfStatement();
                        break;
                    case TOKEN_FOR:
                        parseForStatement();
                        break;
                    default:
                        if (currentToken.type == TOKEN_IDENT) {
                            parseListOperation();
                        } else {
                            nextToken();
                        }
                        break;
                }
            }
            if (currentToken.type == TOKEN_END) {
                nextToken();
            }
        }
        else if (currentToken.type == TOKEN_END) {
            nextToken();
        }
    }
}

// ==================== for 循环 ====================

void Interpreter::parseForStatement() {
    expect(TOKEN_FOR);
    
    if (currentToken.type != TOKEN_IDENT) {
        error("for后面需要变量名");
    }
    string varName = currentToken.value;
    nextToken();
    
    if (currentToken.type != TOKEN_IN) {
        error("for变量后面需要in");
    }
    nextToken();
    
    if (currentToken.type != TOKEN_RANGE) {
        error("需要range");
    }
    nextToken();
    
    if (currentToken.type != TOKEN_LPAREN) {
        error("range后面需要(");
    }
    nextToken();
    
    int start = parseExpression();
    
    if (currentToken.type != TOKEN_COMMA) {
        error("range中需要逗号");
    }
    nextToken();
    
    int end = parseExpression();
    
    if (currentToken.type != TOKEN_RPAREN) {
        error("缺少)");
    }
    nextToken();
    
    if (currentToken.type != TOKEN_BEGIN) {
        error("for后面需要begin");
    }
    nextToken();
    
    if (!symbols.exists(varName)) {
        symbols.addNumber(varName, 0);
    }
    
    string loopBody;
    int nestedLevel = 1;
    
    while (currentToken.type != TOKEN_EOF) {
        if (currentToken.type == TOKEN_FOR || currentToken.type == TOKEN_IF) {
            nestedLevel++;
        }
        else if (currentToken.type == TOKEN_END) {
            nestedLevel--;
            if (nestedLevel == 0) {
                nextToken();
                break;
            }
        }
        
        if (currentToken.type == TOKEN_OUT) {
            loopBody += "out ";
        }
        else if (currentToken.type == TOKEN_COLON) {
            loopBody += ": ";
        }
        else if (currentToken.type == TOKEN_IDENT) {
            loopBody += currentToken.value + " ";
        }
        else if (currentToken.type == TOKEN_LBRACKET) {
            loopBody += "[ ";
        }
        else if (currentToken.type == TOKEN_RBRACKET) {
            loopBody += "] ";
        }
        else if (currentToken.type == TOKEN_NUMBER) {
            loopBody += currentToken.value + " ";
        }
        else if (currentToken.type == TOKEN_FOR || currentToken.type == TOKEN_IF) {
            loopBody += currentToken.value + " ";
            nestedLevel++;
        }
        else if (currentToken.type == TOKEN_END) {
            nestedLevel--;
            if (nestedLevel == 0) {
                nextToken();
                break;
            }
            loopBody += "end ";
        }
        else {
            loopBody += currentToken.value + " ";
        }
        
        nextToken();
    }
    
    for (int i = start; i < end; i++) {
        symbols.setNumber(varName, i);
        
        if (!loopBody.empty()) {
            Lexer tempLexer(loopBody);
            Token tempToken = tempLexer.getNextToken();
            
            while (tempToken.type != TOKEN_EOF) {
                if (tempToken.type == TOKEN_OUT) {
                    tempToken = tempLexer.getNextToken();
                    if (tempToken.type == TOKEN_COLON) {
                        tempToken = tempLexer.getNextToken();
                        if (tempToken.type == TOKEN_IDENT) {
                            string name = tempToken.value;
                            if (name == varName) {
                                cout << symbols.getNumber(varName) << endl;
                            } else if (symbols.exists(name)) {
                                cout << symbols.getNumber(name) << endl;
                            }
                        }
                    }
                }
                tempToken = tempLexer.getNextToken();
            }
        }
    }
}

// ==================== 主解释函数 ====================

void Interpreter::interpret() {
    while (currentToken.type != TOKEN_EOF) {
        if (currentToken.type == TOKEN_ADD) {
            Token next = lexer.getNextToken();
            if (next.type == TOKEN_FUNC) {
                nextToken();
                parseFunctionDefinition();
            } else {
                parseAddStatement();
            }
            continue;
        }
        
        switch (currentToken.type) {
            case TOKEN_OUT:
                parsePrintStatement();
                break;
            case TOKEN_IN:
                parseInputStatement();
                break;
            case TOKEN_SET:
                parseSetStatement();
                break;
            case TOKEN_IF:
                parseIfStatement();
                break;
            case TOKEN_FOR:
                parseForStatement();
                break;
            case TOKEN_RETURN:
                parseReturnStatement();
                break;
            default:
                if (currentToken.type == TOKEN_IDENT) {
                    string name = currentToken.value;
                    Token next = lexer.getNextToken();
                    if (next.type == TOKEN_LPAREN) {
                        int result = parseFunctionCall(name);
                    } else {
                        parseListOperation();
                    }
                } else {
                    nextToken();
                }
                break;
        }
    }
}
