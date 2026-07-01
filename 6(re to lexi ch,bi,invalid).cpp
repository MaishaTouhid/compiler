#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
using namespace std;

int main() {
    freopen("input6.txt", "r", stdin);

    string s;
    while (getline(cin, s)) {
        bool ok = false;
        if (s.size() >= 4 && (s.substr(0,3) == "ch_" || s.substr(0,3) == "bn_") && isalnum(s[3])) {
            ok = true;
            for (int i = 4; i < s.size(); i++) {
                if (!isalnum(s[i])) { ok = false; break; }
            }
            if (ok) {
                if (s.substr(0,3) == "ch_") cout << s << " : Character variable\n";
                else   cout << s << " : Binary variable\n";
            }
        }

        if (!ok && s.size() >= 2 && s[0] == '0' && (s[1] == '0' || s[1] == '1')) {
            ok = true;
            for (int i = 2; i < s.size(); i++) {
                if (s[i] != '0' && s[i] != '1') { ok = false; break; }
            }
            if (ok) cout << s << " : Binary Number\n";
        }

        if (!ok) cout << s << " : Invalid Input or Undefined\n";
    }
    return 0;
}