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

bool NT(char c) { return c >= 'A' && c <= 'Z'; }

void Follow() {
    Fol[O[0]].insert('$');
    bool ch = true;

    while (ch) {
        ch = false;
        for (char A : O)
            for (string p : G[A])
                for (int i = 0; i < (int)p.size(); i++) {
                    char B = p[i];
                    if (!NT(B)) continue;

                    bool eps = true;
                    for (int j = i + 1; j < (int)p.size(); j++) {
                        char c = p[j];
                        if (!NT(c)) { ch |= Fol[B].insert(c).second; eps = false; break; }
                        for (char x : Fst[c]) if (x != '@') ch |= Fol[B].insert(x).second;
                        if (!Fst[c].count('@')) { eps = false; break; }
                    }
                    if (eps) for (char x : Fol[A]) ch |= Fol[B].insert(x).second;
                }
    }
}

int main() {
    freopen("14ex.txt", "r", stdin);
    freopen("14ex.out", "w", stdout);
    string line;
    getline(cin, line);

    while (getline(cin, line)) {
        if (line == "FIRST") break;
        if (line.empty()) continue;
        char lhs = line[0];
        G[lhs].push_back(line.substr(3));
        if (find(O.begin(), O.end(), lhs) == O.end()) O.push_back(lhs);
    }

    while (getline(cin, line)) {
        if (line.empty()) continue;
        char nt = line[0];
        for (int i = 2; i < (int)line.size(); i++)
            if (line[i] != ' ') Fst[nt].insert(line[i]);
    }


    Follow();

    cout << "FOLLOW Sets\n\n";
    for (char nt : O) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (char x : Fol[nt]) cout << x << " ";
        cout << "}\n";
    }
}