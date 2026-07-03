#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

map<char, vector<string>> G;
map<char, set<char>> Fst, Fol;
map<pair<char,char>, string> Tab;

vector<char> O;

bool NT(char c)
{
    return c >= 'A' && c <= 'Z';
}

void Follow()
{
    Fol['E'].insert('$');

    bool ch = true;

    while(ch)
    {
        ch = false;

        for(char A : O)
        {
            for(string p : G[A])
            {
                for(int i=0; i<p.size(); i++)
                {
                    char B = p[i];

                    if(!NT(B))
                        continue;

                    bool eps = true;

                    for(int j=i+1; j<p.size(); j++)
                    {
                        char c = p[j];

                        if(!NT(c))
                        {
                            ch |= Fol[B].insert(c).second;
                            eps = false;
                            break;
                        }

                        for(char x : Fst[c])
                        {
                            if(x!='@')
                                ch |= Fol[B].insert(x).second;
                        }

                        if(!Fst[c].count('@'))
                        {
                            eps = false;
                            break;
                        }
                    }

                    if(eps)
                    {
                        for(char x : Fol[A])
                            ch |= Fol[B].insert(x).second;
                    }
                }
            }
        }
    }
}

int main()
{
    ifstream fin("input.txt");

    string line;

    // Grammar
    getline(fin,line);

    while(getline(fin,line))
    {
        if(line=="FIRST")
            break;

        if(line=="")
            continue;

        char lhs = line[0];
        string rhs = line.substr(3);

        G[lhs].push_back(rhs);

        if(find(O.begin(),O.end(),lhs)==O.end())
            O.push_back(lhs);
    }

    // FIRST
    while(getline(fin,line))
    {
        if(line=="INPUT")
            break;

        if(line=="")
            continue;

        char nt = line[0];

        for(int i=2;i<line.size();i++)
        {
            if(line[i]!=' ')
                Fst[nt].insert(line[i]);
        }
    }

    // INPUT STRING
    string input;
    getline(fin,input);

    fin.close();

    Follow();

    vector<char> C = {'i','+','*','(',')','$'};

    // Parse Table
    for(char A : O)
    {
        for(char t : Fst[A])
        {
            if(t!='@')
            {
                for(string p : G[A])
                {
                    if(!NT(p[0]))
                    {
                        if(p[0]==t)
                            Tab[{A,t}] = string(1,A)+"->"+p;
                    }
                    else
                    {
                        if(Fst[p[0]].count(t))
                            Tab[{A,t}] = string(1,A)+"->"+p;
                    }
                }
            }
        }

        if(Fst[A].count('@'))
        {
            for(char f : Fol[A])
                Tab[{A,f}] = string(1,A)+"->@";
        }
    }

    // Output

    cout<<"Input String : "<<input<<endl;

    cout<<"\nFOLLOW:\n";

    for(char a : O)
    {
        cout<<a<<" = ";

        for(char x : Fol[a])
            cout<<x<<" ";

        cout<<endl;
    }

    cout<<"\nPARSE TABLE:\n   ";

    for(char c : C)
        cout<<c<<"\t";

    cout<<endl;

    for(char r : O)
    {
        cout<<r<<"  ";

        for(char c : C)
        {
            if(Tab.count({r,c}))
                cout<<Tab[{r,c}]<<"\t";
            else
                cout<<"-\t";
        }

        cout<<endl;
    }

    return 0;
}