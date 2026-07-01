#include <iostream>
#include <string>
#include <cstdio>

#include <bits/stdc++.h>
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
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    if (c == '^') return 3;
    return 0;
}

// Infix → Postfix (simplified)
string infixToPostfix(string s) {
    stack<char> st;
    string post;

    for (char c : s) {
        if (isalpha(c)) {
            post += c;
        }
        else if (c == '(') {
            st.push(c);
        }
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                post += st.top();
                st.pop();
            }
            st.pop();
        }
        else if (isOperator(c)) {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                post += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        post += st.top();
        st.pop();
    }

    return post;
}

// Build Expression Tree from Postfix
Node* buildTree(string post) {
    stack<Node*> st;

    for (char c : post) {
        if (isalpha(c)) {
            st.push(new Node(c));
        }
        else {
            Node* node = new Node(c);
            node->right = st.top(); st.pop();
            node->left = st.top(); st.pop();
            st.push(node);
        }
    }

    return st.top();
}

// Pretty print tree
void print(Node* root, int space = 0, int gap = 4) {
    if (!root) return;

    space += gap;
    print(root->right, space);

    cout << endl;
    cout << string(space - gap, ' ') << root->data << endl;

    print(root->left, space);
}

int main() {
    string expr = "a*b+c";

    string postfix = infixToPostfix(expr);
    Node* root = buildTree(postfix);

    print(root);
    return 0;
}