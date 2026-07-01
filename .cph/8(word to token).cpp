#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
using namespace std;

bool inSet(const unordered_set<string>& st, const string& s) {
    return st.find(s) != st.end();
}

bool isId(const string& s) {
    if (s.empty())
        return false;

    if (!(s[0] == '_' || isalpha(s[0])))
        return false;

    for (int i = 1; i < s.size(); i++) {
        if (!(isalnum(s[i]) || s[i] == '_'))
            return false;
    }

    return true;
}

int numType(const string& s) {
    // 0 = Invalid, 1 = Integer, 2 = Float

    if (s.empty())
        return 0;

    int dot = 0;

    for (char ch : s) {
        if (ch == '.')
            dot++;
        else if (!isdigit(ch))
            return 0;

        if (dot > 1)
            return 0;
    }

    if (dot == 0)
        return 1;

    return 2;
}

bool isStrLit(const string& s) {
    return s.size() >= 2 && s.front() == '"' && s.back() == '"';
}

int main() {
    freopen("input8.txt", "r", stdin);

    unordered_set<string> keyword = {
        "true","false","or","and","xor","for","if","else","do","while",
        "break","continue","int","float","double","bool","long",
        "unsigned","char","string","void","auto","new","switch",
        "namespace","class","const","sizeof","typedef","delete","nullptr"
    };

    unordered_set<string> arithmetic = {
        "+","-","*","/","%"
    };

    unordered_set<string> relational = {
        "==","!=","<",">","<=",">="
    };

    unordered_set<string> logical = {
        "&&","||","!"
    };

    unordered_set<string> assignment = {
        "=","+=","-=","*=","/=","%=",
        "&=","|=","^=","<<=",">>="
    };

    unordered_set<string> increment = {
        "++","--"
    };

    string t;

    while (getline(cin, t)) {

        if (inSet(keyword, t))
            cout << t << " : Keyword\n";

        else if (inSet(arithmetic, t))
            cout << t << " : Arithmetic Operator\n";

        else if (inSet(relational, t))
            cout << t << " : Relational Operator\n";

        else if (inSet(logical, t))
            cout << t << " : Logical Operator\n";

        else if (inSet(assignment, t))
            cout << t << " : Assignment Operator\n";

        else if (inSet(increment, t))
            cout << t << " : Increment or Decrement Operator\n";

        else if (isId(t))
            cout << t << " : Identifier\n";

        else if (isStrLit(t))
            cout << t << " : String Literal\n";

        else {
            int type = numType(t);

            if (type == 1)
                cout << t << " : Integer\n";
            else if (type == 2)
                cout << t << " : Float\n";
            else
                cout << t << " : Invalid Lexeme\n";
        }
    }

    return 0;
}