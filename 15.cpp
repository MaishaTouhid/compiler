
#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
#include <iomanip>
#include <bits/stdc++.h>
using namespace std;

map<pair<char,char>, string> table;

int main() {
    freopen("15.txt", "r", stdin);

    string input;
    getline(cin, input);
    input += "$";

    // Parsing Table
    table[{'E','i'}] = "TP";
    table[{'E','('}] = "TP";

    table[{'P','+'}] = "+TP";
    table[{'P',')'}] = "@";
    table[{'P','$'}] = "@";

    table[{'T','i'}] = "FQ";
    table[{'T','('}] = "FQ";

    table[{'Q','+'}] = "@";
    table[{'Q',')'}] = "@";
    table[{'Q','$'}] = "@";
    table[{'Q','*'}] = "*FQ";

    table[{'F','i'}] = "i";
    table[{'F','('}] = "(E)";

    stack<char> st;
    st.push('$');
    st.push('E');

    int i = 0;
    bool ok = true;

    cout << "Input string : " << input << "\n";

    while(!st.empty()) {
        char top = st.top();
        char cur = input[i];

        if(top == cur) {
            st.pop();
            i++;
        }
        else if(top == '@') {
            st.pop();
        }
        else {
            string prod = table[{top, cur}];

            if(prod == "") {
                ok = false;
                break;
            }

            st.pop();

            // print production
            cout << top << "--->" << prod << "\n";

            if(prod != "@") {
                for(int j = prod.size() - 1; j >= 0; j--) {
                    st.push(prod[j]);
                }
            }
        }
    }

    if(ok && i == input.size())
        cout << "Accepted\n";
    else
        cout << "Rejected\n";

    return 0;
}