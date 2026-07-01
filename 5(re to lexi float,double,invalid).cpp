#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
using namespace std;

bool validVar(string s) {
    if (s.empty()) return false;

    char c = tolower(s[0]);
    if (!((c >= 'a' && c <= 'h') || (c >= 'o' && c <= 'z')))
        return false;

    for (int i = 1; i < s.size(); i++) {
        if (!isalnum(s[i]))
            return false;
    }
    return true;
}

int checkFloatDouble(string s) {
    if (s.empty() || !isdigit(s[0])) return 0;

    int dot = 0;
    for (char c : s) {
        if (c == '.') dot++;
        else if (!isdigit(c)) return 0;
    }

    if (dot != 1) return 0;

    if (s[0] == '0' && s[1] != '.') return 0;

    int afterDot = 0;
    for (int i = s.size() - 1; i >= 0; i--) {
        if (s[i] == '.') break;
        afterDot++;
    }

    return afterDot;
}

int main() {
    freopen("input5.txt", "r", stdin);

    string s;
    while (getline(cin, s)) {

        int frac = checkFloatDouble(s);

        if (validVar(s)) {
            cout << s << ": is variable" << endl;
        }
        else if (frac == 2) {
            cout << s << ": is float" << endl;
        }
        else if (frac > 2) {
            cout << s << ": is double" << endl;
        }
        else {
            cout << s << ": is Undefined!" << endl;
        }
    }

    return 0;
}
