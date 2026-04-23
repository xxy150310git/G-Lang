// symbol_table.h
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <map>
#include <iostream>
#include "list.h"
#include "function.h"

enum ValueType {
    TYPE_NUMBER,
    TYPE_LIST,
    TYPE_FUNCTION
};

struct Value {
    ValueType type;
    int numValue;
    GList* listValue;
    GFunction* funcValue;
    
    Value() : type(TYPE_NUMBER), numValue(0), listValue(NULL), funcValue(NULL) {}
    Value(int n) : type(TYPE_NUMBER), numValue(n), listValue(NULL), funcValue(NULL) {}
    Value(GList* l) : type(TYPE_LIST), numValue(0), listValue(l), funcValue(NULL) {}
    Value(GFunction* f) : type(TYPE_FUNCTION), numValue(0), listValue(NULL), funcValue(f) {}
};

class SymbolTable {
private:
    std::map<std::string, Value> variables;
    
public:
    ~SymbolTable() {
        for (std::map<std::string, Value>::iterator it = variables.begin();
             it != variables.end(); ++it) {
            if (it->second.type == TYPE_LIST && it->second.listValue != NULL) {
                delete it->second.listValue;
            }
            else if (it->second.type == TYPE_FUNCTION && it->second.funcValue != NULL) {
                delete it->second.funcValue;
            }
        }
    }
    
    void addNumber(const std::string& name, int defaultValue = 0) {
        if (variables.find(name) != variables.end()) {
            std::cerr << "错误: 变量 '" << name << "' 已存在" << std::endl;
            return;
        }
        variables[name] = Value(defaultValue);
    }
    
    void addList(const std::string& name, GList* list) {
        if (variables.find(name) != variables.end()) {
            std::cerr << "错误: 变量 '" << name << "' 已存在" << std::endl;
            delete list;
            return;
        }
        variables[name] = Value(list);
    }
    
    void addFunction(const std::string& name, GFunction* func) {
        if (variables.find(name) != variables.end()) {
            std::cerr << "错误: 函数 '" << name << "' 已存在" << std::endl;
            delete func;
            return;
        }
        variables[name] = Value(func);
    }
    
    void setNumber(const std::string& name, int value) {
        if (variables.find(name) == variables.end()) {
            std::cerr << "错误: 变量 '" << name << "' 不存在" << std::endl;
            return;
        }
        if (variables[name].type != TYPE_NUMBER) {
            std::cerr << "错误: '" << name << "' 不是数字变量" << std::endl;
            return;
        }
        variables[name].numValue = value;
    }
    
    int getNumber(const std::string& name) {
        if (variables.find(name) == variables.end()) {
            std::cerr << "错误: 变量 '" << name << "' 不存在" << std::endl;
            return 0;
        }
        if (variables[name].type != TYPE_NUMBER) {
            std::cerr << "错误: '" << name << "' 不是数字变量" << std::endl;
            return 0;
        }
        return variables[name].numValue;
    }
    
    GList* getList(const std::string& name) {
        if (variables.find(name) == variables.end()) {
            std::cerr << "错误: 变量 '" << name << "' 不存在" << std::endl;
            return NULL;
        }
        if (variables[name].type != TYPE_LIST) {
            std::cerr << "错误: '" << name << "' 不是列表变量" << std::endl;
            return NULL;
        }
        return variables[name].listValue;
    }
    
    GFunction* getFunction(const std::string& name) {
        if (variables.find(name) == variables.end()) {
            return NULL;
        }
        if (variables[name].type != TYPE_FUNCTION) {
            return NULL;
        }
        return variables[name].funcValue;
    }
    
    bool exists(const std::string& name) {
        return variables.find(name) != variables.end();
    }
    
    ValueType getType(const std::string& name) {
        if (variables.find(name) == variables.end()) {
            return TYPE_NUMBER;
        }
        return variables[name].type;
    }
};

#endif
