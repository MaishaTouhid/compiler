#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
#include <sstream>
using namespace std;

static bool inList(const vector<string>& a, const string& x) {
    return find(a.begin(), a.end(), x) != a.end();
    /*
    for (auto &t : a) if (t == x) return true;
    return false;
    */
}

int main() {
    freopen("input9.txt", "r", stdin);

    vector<string> sub = {"Sagor","Selim","Salma","Nipu","he","she","I","we","you","they"};
    vector<string> v   = {"read","eat","take","run","write"};
    vector<string> n   = {"book","cow","dog","home","grass","rice","mango"};

    string line;
    while (getline(cin, line)) {
        vector<string> tok;
        stringstream ss(line);
        string w;
        while (ss >> w) tok.push_back(w);

        bool ok = true;

        // CNF implies: sentence must be "SUB V" or "SUB V N"
        if (!(tok.size() == 2 || tok.size() == 3)) ok = false;
        else {
            if (!inList(sub, tok[0])) ok = false;
            if (!inList(v, tok[1])) ok = false;
            if (tok.size() == 3 && !inList(n, tok[2])) ok = false;
        }

        cout << line << " : " << (ok ? "Valid\n" : "Invalid\n");
    }
    return 0;
}