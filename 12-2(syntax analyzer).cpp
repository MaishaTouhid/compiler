#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

bool isOp(char c){
    return c=='+'||c=='-'||c=='*'||c=='/';
}

bool isValidExpr(string s){
    stack<char> st;
    bool expectOperand = true; // শুরুতে operand লাগবে

    string token = "";

    for(int i=0;i<s.size();i++){
        char c = s[i];

        if(c==' ') continue;

        // operand part (id / number)
        if(isalnum(c) || c=='_'){
            token += c;
            continue;
        }

        // যখন operator বা bracket আসবে তখন token process
        if(!token.empty()){
            expectOperand = false;
            token = "";
        }

        // (
        if(c=='('){
            if(!expectOperand) return false;
            st.push(c);
            expectOperand = true;
        }

        // )
        else if(c==')'){
            if(st.empty() || expectOperand) return false;
            st.pop();
            expectOperand = false;
        }

        // operator
        else if(isOp(c)){
            if(expectOperand) return false;
            expectOperand = true;
        }

        else {
            return false; // invalid character
        }
    }

    // last token check
    if(!token.empty()) expectOperand = false;

    return st.empty() && !expectOperand;
}

int main(){
    freopen("12.txt","r",stdin);

    string s;
    while(getline(cin,s)){
        cout<<s<<": "<<(isValidExpr(s)?"Valid":"Invalid")<<"\n";
    }
}