// function.h
#ifndef FUNCTION_H
#define FUNCTION_H

#include <string>
#include <vector>
#include <iostream>
using namespace std;

class GFunction {
private:
    string name;
    vector<string> parameters;
    string body;
    
public:
    GFunction() {}
    
    GFunction(const string& funcName, const vector<string>& params, const string& funcBody) 
        : name(funcName), parameters(params), body(funcBody) {}
    
    string getName() { return name; }
    vector<string> getParameters() { return parameters; }
    int getParamCount() { return parameters.size(); }
    string getParamName(int index) {
        if (index >= 0 && index < (int)parameters.size()) {
            return parameters[index];
        }
        return "";
    }
    string getBody() { return body; }
    void setBody(const string& funcBody) { body = funcBody; }
    
    void print() {
        cout << "函数名: " << name << endl;
        cout << "参数: ";
        for (size_t i = 0; i < parameters.size(); i++) {
            cout << parameters[i];
            if (i < parameters.size() - 1) cout << ", ";
        }
        cout << endl;
        cout << "函数体: " << body << endl;
    }
};

#endif
