
#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
#include <iomanip>
#include <bits/stdc++.h>
using namespace std;

int precedence(char op) {
    if(op == '^') return 3;
    if(op == '*' || op == '/') return 2;
    if(op == '+' || op == '-') return 1;
    return 0;
}

string infixToPostfix(string s) {
    stack<char> st;
    string res = "";

    for(char c : s) {

        // operand
        if(isalnum(c)) {
            res += c;
        }

        // '('
        else if(c == '(') {
            st.push(c);
        }

        // ')'
        else if(c == ')') {
            while(!st.empty() && st.top() != '(') {
                res += st.top();
                st.pop();
            }
            st.pop(); // remove '('
        }

        // operator
        else {
            while(!st.empty() && precedence(st.top()) >= precedence(c)) {
                res += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    // remaining stack
    while(!st.empty()) {
        res += st.top();
        st.pop();
    }

    return res;
}

int main() {
    freopen("16.txt", "r", stdin);

    string infix;
    getline(cin, infix);

    cout << infixToPostfix(infix);

    return 0;
}