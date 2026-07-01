#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
#include <iomanip>
using namespace std;

int precedence(char c){
    if(c=='^') return 3;
    if(c=='*' || c=='/') return 2;
    if(c=='+' || c=='-') return 1;
    return 0;
}

string postfixExpr(string s){
    stack<char> st;
    string res;

    for(char c:s){

        if(isalnum(c)){
            res += c;
        }

        else if(c=='('){
            st.push(c);
        }

        else if(c==')'){
            while(st.top()!='('){
                res += st.top();
                st.pop();
            }
            st.pop();
        }

        else{
            while(!st.empty() && precedence(st.top())>=precedence(c)){
                res += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while(!st.empty()){
        res += st.top();
        st.pop();
    }

    return res;
}

string solve(string s){
    string word = "", ans = "";
    stack<string> st;

    for(char c : s){

        if(c!=' ') word += c;

        else{
            if(word=="then") word="";

            else if(word=="if"){
                st.push(word);
                word="";
            }

            else if(word=="else"){
                st.push(word);
                word="";
            }

            else{
                if(word!=""){
                    ans += postfixExpr(word);
                    word="";
                }

                while(!st.empty() && st.top()=="else"){
                    ans += "?";
                    st.pop();
                    if(!st.empty()) st.pop();
                }
            }
        }
    }

    return ans;
}

int main(){
    freopen("17.txt","r",stdin);

    string s;
    getline(cin,s);

    cout << solve(s);
}