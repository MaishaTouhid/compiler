#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
using namespace std;

bool isCharacterVar(string s) {
    if (s.size() < 4)
        return false;

    if (s.substr(0, 3) != "ch_")
        return false;

    if (!isalnum(s[3]))
        return false;

    for (int i = 4; i < s.size(); i++) {
        if (!isalnum(s[i]))
            return false;
    }

    return true;
}

bool isBinaryVar(string s) {
    if (s.size() < 4)
        return false;

    if (s.substr(0, 3) != "bn_")
        return false;

    if (!isalnum(s[3]))
        return false;

    for (int i = 4; i < s.size(); i++) {
        if (!isalnum(s[i]))
            return false;
    }

    return true;
}

bool isBinaryNumber(string s) {
    if (s.size() < 2)
        return false;

    if (s[0] != '0')
        return false;

    if (s[1] != '0' && s[1] != '1')
        return false;

    for (int i = 2; i < s.size(); i++) {
        if (s[i] != '0' && s[i] != '1')
            return false;
    }

    return true;
}

int main() {
    freopen("input6.txt", "r", stdin);

    string s;

    while (getline(cin, s)) {

        if (isCharacterVar(s))
            cout << s << " : Character variable\n";

        else if (isBinaryVar(s))
            cout << s << " : Binary variable\n";

        else if (isBinaryNumber(s))
            cout << s << " : Binary Number\n";

        else
            cout << s << " : Invalid Input or Undefined\n";
    }

    return 0;
}