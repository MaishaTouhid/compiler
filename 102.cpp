#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
#include <sstream>
#include <map>
#include <iomanip>
using namespace std;

vector<pair<string,string>> rules;
string stk, input_str;

void print(const string& action) {
    cout << left << setw(25) << "$"+stk
         << left << setw(25) << input_str+"$"
         << action << "\n";
}

void reduce() {
    for (auto& [rhs,lhs] : rules)
        if (stk.size() >= rhs.size() && stk.substr(stk.size()-rhs.size()) == rhs) {
            stk = stk.substr(0, stk.size()-rhs.size()) + lhs;
            print("Reduce " + lhs + " --> " + rhs);
            return reduce();
        }
}

int main() {
    freopen("10.txt","r",stdin);
    int n; cin >> n; cin.ignore();
    while (n--) {
        string p; getline(cin, p);
        rules.push_back({p.substr(3), p.substr(0,1)});
    }
    cin >> input_str;
    cout << left << setw(25) << "Stack" << setw(25) << "Input" << "Action\n";
    cout << string(65,'-') << "\n";
    print("Initial");
    while (!input_str.empty()) {
        char t = input_str[0]; input_str.erase(0,1);
        stk += t;
        print("Shift " + string(1,t));
        reduce();
    }
    cout << string(65,'-') << "\n";
    cout << (stk=="E" ? "Accepted" : "Rejected") << "\n";
}