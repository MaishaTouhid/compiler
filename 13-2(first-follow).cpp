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

bool isTerminal(char c) {
    return !(c >= 'A' && c <= 'Z');
}

void computeFirst(char nt) {
    for (auto &prod : g[nt]) {
        for (int i = 0; i < prod.size(); i++) {
            char c = prod[i];

            if (isTerminal(c)) {
                First[nt].insert(c);
                break;
            }

            computeFirst(c);
            First[nt].insert(First[c].begin(), First[c].end());

            if (First[c].count('@') == 0) break;
        }
    }
}

void computeFollow() {
    Follow[order[0]].insert('$');

    for (char A : order) {
        for (char B : order) {
            for (auto &prod : g[B]) {

                for (int i = 0; i < prod.size(); i++) {
                    if (prod[i] != A) continue;

                    bool eps = true;

                    for (int j = i + 1; j < prod.size(); j++) {
                        char c = prod[j];

                        if (isTerminal(c)) {
                            Follow[A].insert(c);
                            eps = false;
                            break;
                        }

                        for (char f : First[c])
                            if (f != '@') Follow[A].insert(f);

                        if (First[c].count('@') == 0) {
                            eps = false;
                            break;
                        }
                    }

                    if (eps) {
                        Follow[A].insert(Follow[B].begin(), Follow[B].end());
                    }
                }
            }
        }
    }
}

int main() {
    freopen("13.txt", "r", stdin);

    string p;
    while (getline(cin, p)) {
        g[p[0]].push_back(p.substr(3));
        if (find(order.begin(), order.end(), p[0]) == order.end())
            order.push_back(p[0]);
    }

    cout << "_____Grammar_____\n";
    for (char c : order) {
        cout << c << " -> ";
        for (auto &x : g[c]) cout << x << " | ";
        cout << "\n";
    }

    for (char c : order)
        computeFirst(c);

    cout << "_____First_____\n";
    for (char c : order) {
        cout << c << " = { ";
        for (char x : First[c]) cout << x << " ";
        cout << "}\n";
    }

    computeFollow();

    cout << "_____Follow_____\n";
    for (char c : order) {
        cout << c << " = { ";
        for (char x : Follow[c]) cout << x << " ";
        cout << "}\n";
    }
}