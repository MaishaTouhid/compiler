
#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
#include <iomanip>
#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> G;
map<char, set<char>> Fst, Fol;
map<pair<char,char>, string> Tab;

vector<char> O = {'E','P','T','Q','F'};

bool NT(char c){ return c>='A'&&c<='Z'; }

void Follow(){
    Fol['E'].insert('$');

    bool ch = true;
    while(ch){
        ch = false;

        for(char A : O){
            for(string p : G[A]){
                for(int i = 0; i < p.size(); i++){

                    char B = p[i];
                    if(!NT(B)) continue;

                    bool eps = true;

                    for(int j = i+1; j < p.size(); j++){
                        char c = p[j];

                        if(!NT(c)){
                            ch |= Fol[B].insert(c).second;
                            eps = false;
                            break;
                        }

                        for(char x : Fst[c])
                            if(x != '@')
                                ch |= Fol[B].insert(x).second;

                        if(!Fst[c].count('@')){
                            eps = false;
                            break;
                        }
                    }

                    if(eps){
                        for(char x : Fol[A])
                            ch |= Fol[B].insert(x).second;
                    }
                }
            }
        }
    }
}

int main(){

    // Grammar
    G['E'] = {"TP"};
    G['P'] = {"+TP","@"};
    G['T'] = {"FQ"};
    G['Q'] = {"*FQ","@"};
    G['F'] = {"(E)","i"};

    // FIRST
    Fst['E'] = {'(','i'};
    Fst['P'] = {'+','@'};
    Fst['T'] = {'(','i'};
    Fst['Q'] = {'*','@'};
    Fst['F'] = {'(','i'};

    Follow();

    vector<char> C = {'i','+','*','(',')','$'};

    // PARSE TABLE
    for(char A : O){

        for(char t : Fst[A]){
            if(t != '@'){
                for(string p : G[A]){
                    if(p[0] == t){
                        Tab[make_pair(A,t)] = string(1,A) + "->" + p;
                    }
                }
            }
        }

        if(Fst[A].count('@')){
            for(char f : Fol[A]){
                Tab[make_pair(A,f)] = string(1,A) + "->@";
            }
        }
    }

    // FOLLOW PRINT
    cout << "FOLLOW:\n";
    for(char a : O){
        cout << a << " = ";
        for(char x : Fol[a]) cout << x << " ";
        cout << "\n";
    }

    // PARSE TABLE PRINT
    cout << "\nPARSE TABLE:\n   ";
    for(char c : C) cout << c << " ";
    cout << "\n";

    for(char r : O){
        cout << r << "  ";
        for(char c : C){
            if(Tab.count(make_pair(r,c)))
                cout << Tab[{r,c}] << " ";
            else
                cout << "    ";
        }
        cout << "\n";
    }
}