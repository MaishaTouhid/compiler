#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
using namespace std;

bool isKey(const string& s) {
    static const unordered_set<string> key = {
        "true","false","or","and","xor","for","if","else","do","while","break","continue",
        "int","float","double","bool","long","unsigned","char","string","void","auto","new",
        "switch","namespace","class","const","sizeof","typedef","delete","nullptr"
    };
    return key.count(s);
}

bool isOp(const string& s) {
    static const unordered_set<string> op = {
        "+","-","*","/","%","==","!=","<",">","<=",">=","&&","||","!","&","|","^","~","<<",">>",
        "=","+=","-=","*=","/=","%=","&=","|=","^=","<<=",">>=","++","--","?",":",",",".","->","::"
    };
    return op.count(s);
}

bool isId(const string& s) {
    if (s.empty() || isdigit((unsigned char)s[0])) return false;
    for (char c : s) {
        if (c != '_' && !isalnum((unsigned char)c)) return false;
    }
    return true;
}

bool isStr(const string& s) {
    return s.size() >= 2 && s.front() == '"' && s.back() == '"';
}

bool isNum(const string& s) {
    if (s.empty()) return false;
    int dot = 0;
    for (char c : s) {
        if (c == '.') dot++;
        else if (!isdigit((unsigned char)c)) return false;
        if (dot > 1) return false;
    }
    return true;
}

int main() {
    freopen("input7.txt", "r", stdin);

    string w;
    while (getline(cin, w)) {
        if (isKey(w)) cout << w << " is a Reserved Keyword\n";
        else if (isId(w)) cout << w << " is an Identifier" << endl;
        else if (isOp(w)) cout << w << " is an Operator" << endl;
        else if (isStr(w)) cout << w << " is a String Constant" << endl;
        else if (isNum(w)) cout << w << " is a Constant" << endl;
        else cout << w << " is Invalid" << endl;
    }
    return 0;
}