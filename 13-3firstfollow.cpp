#include <iostream>
#include <string>
#include <cstdio>
#include <map>
#include <vector>
#include <set>
using namespace std;

map<char, vector<string>> g;
map<char, set<char>> First, Follow;
vector<char> order;

bool isNT(char c) {
    return (c >= 'A' && c <= 'Z');
}

// FIRST (simple repeated update)
void buildFirst() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (char A : order) {
            for (string p : g[A]) {

                for (int i = 0; i < p.size(); i++) {
                    char c = p[i];

                    if (!isNT(c)) {
                        if (First[A].insert(c).second) changed = true;
                        break;
                    }

                    for (char x : First[c]) {
                        if (x != '@')
                            if (First[A].insert(x).second) changed = true;
                    }

                    if (!First[c].count('@')) break;
                }
            }
        }
    }
}

// FOLLOW (simple repeated update)
void buildFollow() {
    Follow[order[0]].insert('$');

    bool changed = true;

    while (changed) {
        changed = false;

        for (char B : order) {
            for (auto &p : g[B]) {

                for (int i = 0; i < p.size(); i++) {
                    char A = p[i];

                    if (!isNT(A)) continue;

                    bool eps = true;

                    for (int j = i + 1; j < p.size(); j++) {
                        char c = p[j];

                        if (!isNT(c)) {
                            if (Follow[A].insert(c).second) changed = true;
                            eps = false;
                            break;
                        }

                        for (char x : First[c]) {
                            if (x != '@')
                                if (Follow[A].insert(x).second) changed = true;
                        }

                        if (!First[c].count('@')) {
                            eps = false;
                            break;
                        }
                    }

                    if (eps) {
                        for (char x : Follow[B])
                            if (Follow[A].insert(x).second) changed = true;
                    }
                }
            }
        }
    }
}

int main() {
    freopen("13.txt", "r", stdin);

    string s;
    while (getline(cin, s)) {
        g[s[0]].push_back(s.substr(3));

        if (find(order.begin(), order.end(), s[0]) == order.end())
            order.push_back(s[0]);
    }

    cout << "_____Grammar_____\n";
    for (char c : order) {
        cout << c << " -> ";
        for (auto &x : g[c]) cout << x << " | ";
        cout << "\n";
    }

    buildFirst();

    cout << "_____First_____\n";
    for (char c : order) {
        cout << c << " = { ";
        for (char x : First[c]) cout << x << " ";
        cout << "}\n";
    }

    buildFollow();

    cout << "_____Follow_____\n";
    for (char c : order) {
        cout << c << " = { ";
        for (char x : Follow[c]) cout << x << " ";
        cout << "}\n";
    }
}