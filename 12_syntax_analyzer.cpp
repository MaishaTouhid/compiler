
#include <iostream>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

bool isOp(char c){
    return c=='+'||c=='-'||c=='*'||c=='/';
}

bool isValid(string s){
    stack<char> st;
    char prev = 0;

    for(int i=0;i<s.size();i++){
        char c = s[i];

        if(c==' ') continue;

        // operand
        if(isalnum(c)){
            prev = 'a';
        }

        // (
        else if(c=='('){
            st.push(c);
            prev = '(';
        }

        // )
        else if(c==')'){
            if(st.empty() || prev=='(') return false;
            st.pop();
            prev = ')';
        }

        // operator
        else if(isOp(c)){
            if(i==0 || i==s.size()-1) return false;
            if(prev!='a' && prev!=')') return false;
            prev = c;
        }
    }

    return st.empty() && prev!= '(';
}

int main(){
    freopen("12.txt","r",stdin);

    string s;
    while(getline(cin,s)){
        cout<<s<<": "<<(isValid(s)?"Valid":"Invalid")<<"\n";
    }
}