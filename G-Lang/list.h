// list.h
#ifndef LIST_H
#define LIST_H

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

class GList {
private:
    vector<int> elements;
    
public:
    GList() {}
    
    void fromInitializer(const string& init) {
        size_t pos = init.find('[');
        if (pos == string::npos) return;
        
        pos = init.find_first_of("0123456789", pos);
        while (pos != string::npos) {
            int val = 0;
            while (pos < init.length() && isdigit(init[pos])) {
                val = val * 10 + (init[pos] - '0');
                pos++;
            }
            elements.push_back(val);
            pos = init.find_first_of("0123456789", pos);
        }
    }
    
    void append(int val) {
        elements.push_back(val);
    }
    
    void insert(int pos, int val) {
        if (pos < 0 || pos > (int)elements.size()) {
            cerr << "´íÎó: ²åÈëÎ»ÖÃ³¬³ö·¶Î§" << endl;
            return;
        }
        elements.insert(elements.begin() + pos, val);
    }
    
    void remove(int val) {
        for (size_t i = 0; i < elements.size(); i++) {
            if (elements[i] == val) {
                elements.erase(elements.begin() + i);
                return;
            }
        }
        cerr << "´íÎó: Î´ÕÒµ½ÒªÉ¾³ýµÄÖµ " << val << endl;
    }
    
    void replace(int pos, int val) {
        if (pos < 0 || pos >= (int)elements.size()) {
            cerr << "´íÎó: Ìæ»»Î»ÖÃ³¬³ö·¶Î§" << endl;
            return;
        }
        elements[pos] = val;
    }
    
    int get(int pos) {
        if (pos < 0 || pos >= (int)elements.size()) {
            cerr << "´íÎó: Ë÷Òý³¬³ö·¶Î§" << endl;
            return 0;
        }
        return elements[pos];
    }
    
    void set(int pos, int val) {
        if (pos < 0 || pos >= (int)elements.size()) {
            cerr << "´íÎó: Ë÷Òý³¬³ö·¶Î§" << endl;
            return;
        }
        elements[pos] = val;
    }
    
    void sort(bool ascending = true) {
        if (ascending) {
            std::sort(elements.begin(), elements.end());
        } else {
            std::sort(elements.begin(), elements.end(), greater<int>());
        }
    }
    
    void clear() {
        elements.clear();
    }
    
    int length() {
        return elements.size();
    }
    
    void print() {
        cout << "[";
        for (size_t i = 0; i < elements.size(); i++) {
            cout << elements[i];
            if (i < elements.size() - 1) cout << ", ";
        }
        cout << "]";
    }
};

#endif
