#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

vector<string> keywords = {
    "int","float","double","char","bool","if","else","for","while","return"
};

bool isKeyword(string s){
    for(auto k: keywords)
        if(s == k) return true;
    return false;
}

bool isIdentifier(string s){
    if(s.empty()) return false;
    if(!isalpha(s[0]) && s[0] != '_') return false;

    for(char c: s)
        if(!isalnum(c) && c!='_') return false;

    return !isKeyword(s);
}

bool isNumber(string s){
    for(char c: s)
        if(!isdigit(c)) return false;
    return !s.empty();
}

bool isOp(char c){
    return c=='+'||c=='-'||c=='*'||c=='/';
}

bool check(string s){
    stack<char> st;
    string token = "";
    bool needOperand = true;

    for(char c: s){
        if(c==' ') continue;

        if(isalnum(c) || c=='_'){
            token += c;
            continue;
        }

        // flush token
        if(!token.empty()){
            if(!isIdentifier(token) && !isNumber(token))
                return false;
            needOperand = false;
            token = "";
        }

        if(c=='('){
            if(!needOperand) return false;
            st.push(c);
            needOperand = true;
        }

        else if(c==')'){
            if(needOperand || st.empty()) return false;
            st.pop();
            needOperand = false;
        }

        else if(isOp(c)){
            if(needOperand) return false;
            needOperand = true;
        }

        else return false;
    }

    if(!token.empty()){
        if(!isIdentifier(token) && !isNumber(token)) return false;
        needOperand = false;
    }

    return st.empty() && !needOperand;
}

int main(){
    freopen("12.txt","r",stdin);

    string s;
    while(getline(cin,s)){
        cout<<s<<": "<<(check(s)?"Valid":"Invalid")<<"\n";
    }
}