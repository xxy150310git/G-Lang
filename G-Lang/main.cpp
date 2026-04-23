// main.cpp
#include "interpreter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

string readFile(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return "";
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    string filename;
    
    if (argc < 2) {
        cout << "请输入文件名: ";
        getline(cin, filename);
        if (filename.empty()) {
            return 0;
        }
    } else {
        filename = argv[1];
    }
    
    string source = readFile(filename.c_str());
    if (source.empty()) {
        cout << "文件为空或不存在" << endl;
        return 1;
    }
    
    Interpreter interpreter(source);
    interpreter.interpret();
    
    system("pause"); 
    return 0;
}
