#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

struct Node {
    char data;
    Node *left, *right;

    Node(char c) {
        data = c;
        left = right = NULL;
    }
};

bool isOperator(char c) {
    return c=='+' || c=='-' || c=='*' || c=='/';
}

int precedence(char c) {
    if (c=='+' || c=='-') return 1;
    if (c=='*' || c=='/') return 2;
    return 0;
}

// INFIX → POSTFIX
string infixToPostfix(string s) {
    stack<char> st;
    string res;

    for (char c : s) {
        if (isalpha(c)) res += c;

        else if (c == '(') st.push(c);

        else if (c == ')') {
            while (st.top() != '(') {
                res += st.top();
                st.pop();
            }
            st.pop();
        }

        else if (isOperator(c)) {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                res += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        res += st.top();
        st.pop();
    }

    return res;
}

// POSTFIX → TREE
Node* buildTree(string post) {
    stack<Node*> st;

    for (char c : post) {
        if (isalpha(c)) {
            st.push(new Node(c));
        } else {
            Node* node = new Node(c);
            node->right = st.top(); st.pop();
            node->left = st.top(); st.pop();
            st.push(node);
        }
    }
    return st.top();
}

// PRINT TREE (rotated view)
void print(Node* root, int space = 0, int gap = 4) {
    if (!root) return;

    space += gap;
    print(root->right, space);

    cout << "\n" << string(space - gap, ' ') << root->data;

    print(root->left, space);
}

int main() {
    freopen("11.txt", "r", stdin);

    string s;
    getline(cin, s);

    string postfix = infixToPostfix(s);
    Node* root = buildTree(postfix);

    print(root);
    cout << endl;

    return 0;
}