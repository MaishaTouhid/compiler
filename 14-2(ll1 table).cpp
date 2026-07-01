
#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
#include <iomanip>
using namespace std;

map<char, vector<string>> G;
map<char, set<char>> FIRST, FOLLOW;
map<pair<char,char>, string> TABLE;

vector<char> order = {'E','P','T','Q','F'};

bool isNT(char c){
    return c >= 'A' && c <= 'Z';
}

// FOLLOW calculation (simple iterative)
void buildFollow(){
    FOLLOW['E'].insert('$');

    bool changed = true;
    while(changed){
        changed = false;

        for(char A : order){
            for(string p : G[A]){

                for(int i=0;i<p.size();i++){
                    char B = p[i];
                    if(!isNT(B)) continue;

                    bool eps = true;

                    for(int j=i+1;j<p.size();j++){
                        char c = p[j];

                        if(!isNT(c)){
                            changed |= FOLLOW[B].insert(c).second;
                            eps = false;
                            break;
                        }

                        for(char x : FIRST[c])
                            if(x!='@')
                                changed |= FOLLOW[B].insert(x).second;

                        if(!FIRST[c].count('@')){
                            eps = false;
                            break;
                        }
                    }

                    if(eps){
                        for(char x : FOLLOW[A])
                            changed |= FOLLOW[B].insert(x).second;
                    }
                }
            }
        }
    }
}

// Parse table
void buildTable(){

    vector<char> cols = {'i','+','*','(',')','$'};

    for(char A : order){

        // terminals from FIRST
        for(char t : FIRST[A]){
            if(t!='@'){
                for(string p : G[A]){
                    if(p[0]==t){
                        TABLE[{A,t}] = string(1,A) + "->" + p;
                    }
                }
            }
        }

        // epsilon case
        if(FIRST[A].count('@')){
            for(char f : FOLLOW[A]){
                TABLE[{A,f}] = string(1,A) + "->@";
            }
        }
    }
}

int main(){

    // Grammar (LL(1) standard form)
    G['E'] = {"TP"};
    G['P'] = {"+TP","@"};
    G['T'] = {"FQ"};
    G['Q'] = {"*FQ","@"};
    G['F'] = {"(E)","i"};

    // FIRST (given)
    FIRST['E'] = {'(', 'i'};
    FIRST['P'] = {'+', '@'};
    FIRST['T'] = {'(', 'i'};
    FIRST['Q'] = {'*', '@'};
    FIRST['F'] = {'(', 'i'};

    cout<<"_____Grammar_____\n";
    for(char c:order){
        cout<<c<<" -> ";
        for(auto &x:G[c]) cout<<x<<" | ";
        cout<<"\n";
    }

    cout<<"_____First_____\n";
    for(char c:order){
        cout<<c<<" = { ";
        for(char x:FIRST[c]) cout<<x<<" ";
        cout<<"}\n";
    }

    buildFollow();

    cout<<"_____Follow_____\n";
    for(char c:order){
        cout<<c<<" = { ";
        for(char x:FOLLOW[c]) cout<<x<<" ";
        cout<<"}\n";
    }

    buildTable();

    cout<<"_____Parse Table_____\n";

    vector<char> cols = {'i','+','*','(',')','$'};

    cout<<setw(6)<<" ";
    for(char c:cols) cout<<setw(8)<<c;
    cout<<"\n";

    for(char r:order){
        cout<<r<<setw(6)<<" ";

        for(char c:cols){
            if(TABLE.count({r,c}))
                cout<<setw(8)<<TABLE[{r,c}];
            else
                cout<<setw(8)<<" ";
        }
        cout<<"\n";
    }
}