#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

map<char, vector<string>> G;
map<char, set<char>> Fst, Fol;
vector<char> O;

bool NT(char c)
{
    return c >= 'A' && c <= 'Z';
}

void Follow()
{
    Fol[O[0]].insert('$');

    bool change = true;

    while(change)
    {
        change = false;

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
                            change |= Fol[B].insert(c).second;
                            eps = false;
                            break;
                        }

                        for(char x : Fst[c])
                        {
                            if(x!='@')
                                change |= Fol[B].insert(x).second;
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
                            change |= Fol[B].insert(x).second;
                    }
                }
            }
        }
    }
}

int main()
{
    ifstream fin("14ex.txt");

    string line;

    // Read Grammar
    getline(fin, line);

    while(getline(fin, line))
    {
        if(line == "FIRST")
            break;

        if(line.empty())
            continue;

        char lhs = line[0];
        string rhs = line.substr(3);

        G[lhs].push_back(rhs);

        if(find(O.begin(), O.end(), lhs) == O.end())
            O.push_back(lhs);
    }

    // Read FIRST
    while(getline(fin, line))
    {
        if(line.empty())
            continue;

        char nt = line[0];

        for(int i=2; i<line.size(); i++)
        {
            if(line[i] != ' ')
                Fst[nt].insert(line[i]);
        }
    }

    fin.close();

    Follow();

    cout << "FOLLOW Sets\n\n";

    for(char nt : O)
    {
        cout << "FOLLOW(" << nt << ") = { ";

        for(char x : Fol[nt])
            cout << x << " ";

        cout << "}" << endl;
    }

    return 0;
}