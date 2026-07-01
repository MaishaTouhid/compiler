#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
using namespace std;

int main() {
    freopen("input4.txt", "r", stdin);

    string s;

    while (getline(cin, s)) {

        if (s.empty()) {
            cout << s << " : Invalid Input or Undefined\n";
            continue;
        }

        bool ok = true;
 // if (!(c >= 'i' && c <= 'n') )
        if (tolower(s[0]) >= 'i' && tolower(s[0]) <= 'n') {

            for (int i = 1; i < s.size(); i++) {
                if (!isalnum(s[i])) {
                    ok = false;
                    break;
                }
            }

            if (ok)
                cout << s << " : Integer variable\n";
            else
                cout << s << " : Invalid Input\n";
        }
        else if (isdigit(s[0]) && s[0] != '0') {

            for (int i = 1; i < s.size(); i++) {
                if (!isdigit(s[i])) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                if (s.size() < 5)
                    cout << s << " : ShortInt Number\n";
                else
                    cout << s << " : LongInt Number\n";
            } else {
                cout << s << " :Int Undefined\n";
            }
        }
        else {
            cout << s << " : Invalid Input or Undefined\n";
        }
    }

    return 0;
}
