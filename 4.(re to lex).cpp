#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
using namespace std;

bool validVar(string s) {
    if (s.empty())
        return false;

    if (!(tolower(s[0]) >= 'i' && tolower(s[0]) <= 'n'))
        return false;

    for (int i = 1; i < s.size(); i++) {
        if (!isalnum(s[i]))
            return false;
    }

    return true;
}

bool isShortInt(string s) {
    if (s.empty() || !isdigit(s[0]) || s[0] == '0')
        return false;

    for (int i = 1; i < s.size(); i++) {
        if (!isdigit(s[i]))
            return false;
    }

    return s.size() < 5;
}

bool isLongInt(string s) {
    if (s.empty() || !isdigit(s[0]) || s[0] == '0')
        return false;

    for (int i = 1; i < s.size(); i++) {
        if (!isdigit(s[i]))
            return false;
    }

    return s.size() >= 5;
}

int main() {
    freopen("input4.txt", "r", stdin);

    string s;

    while (getline(cin, s)) {

        if (s.empty()) {
            cout << s << " : Invalid Input or Undefined\n";
        }
        else if (validVar(s)) {
            cout << s << " : Integer variable\n";
        }
        else if (isShortInt(s)) {
            cout << s << " : ShortInt Number\n";
        }
        else if (isLongInt(s)) {
            cout << s << " : LongInt Number\n";
        }
        else {
            cout << s << " : Invalid Input or Undefined\n";
        }
    }

    return 0;
}