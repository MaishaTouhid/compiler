#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
using namespace std;

static bool inSet(const unordered_set<string>& st, const string& s) {
    return st.find(s) != st.end();
    
}

static bool isId(const string& s) {
    if (s.empty()) return false;
    unsigned char f = (unsigned char)s[0];
    if (!(s[0] == '_' || isalpha(f))) return false;

    for (int i = 1; i < (int)s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (!(isalnum(c) || s[i] == '_')) return false;
    }
    return true;
}

static int numType(const string& s) {
    // return: 0 invalid, 1 integer, 2 float
    if (s.empty()) return 0;

    int dot = 0;
    for (char ch : s) {
        if (ch == '.') dot++;
        else if (!isdigit((unsigned char)ch)) return 0;
        if (dot > 1) return 0;
    }
    if (dot == 0) return 1;
    return 2; // dot == 1
}

static bool isStrLit(const string& s) {
    return s.size() >= 2 && s.front() == '"' && s.back() == '"';
}

int main() {
    freopen("input8.txt", "r", stdin);

    static const unordered_set<string> kw = {
        "true","false","or","and","xor","for","if","else","do","while","break","continue",
        "int","float","double","bool","long","unsigned","char","string","void","auto","new","switch",
        "namespace","class","const","sizeof","typedef","delete","nullptr"
    };

    static const unordered_set<string> ar = { "+","-","*","/","%" };  //arithmetic_operators 
    static const unordered_set<string> re = { "==","!=","<",">","<=",">=" };  //relational_operators
    static const unordered_set<string> lo = { "&&","||","!" };                 //logical_operators
    static const unordered_set<string> as = { "=","+=","-=","*=","/=","%=","&=","|=","^=","<<=",">>=" };   //assignment_operators
    static const unordered_set<string> id = { "++","--" };                //increment_decrement_operators

    string t;
    while (getline(cin, t)) {
        if (inSet(kw, t)) {
            cout << t << " : Keyword\n";
        } else if (inSet(ar, t)) {
            cout << t << " : Arithmetic Operator\n";
        } else if (inSet(re, t)) {
            cout << t << " : Relational Operator\n";
        } else if (inSet(lo, t)) {
            cout << t << " : Logical Operator\n";
        } else if (inSet(as, t)) {
            cout << t << " : Assignment Operator\n";
        } else if (inSet(id, t)) {
            cout << t << " : Increment or Decrement Operator\n";
        } else if (isId(t)) {
            cout << t << " : Identifier\n";
        } else if (isStrLit(t)) {
            cout << t << " : String Literal\n";
        } else {
            int tp = numType(t);
            if (tp == 1) cout << t << " : Integer\n";
            else if (tp == 2) cout << t << " : Float\n";
            else cout << t << " : Invalid Lexeme\n";
        }
    }
    return 0;
}