/*
Write a program to implement a shift reducing parsing.
*/
#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <unordered_set>
#include <sstream>
#include <map>
#include <iomanip>
using namespace std;

map<string, string> rules;
string stk = "", input;

void reduce()
{
    for (auto rule : rules)
    {
        if (stk.find(rule.first) != std::string::npos)
        {
            int position = stk.find(rule.first);
            stk.erase(position);
            //stk.erase(position, rule.first.size());
            stk += rule.second;
            cout << left << setw(13) << "$" + stk << right << setw(13) << input + "$" << right << "         Reduce " << rule.second << "-->" << rule.first << "\n";
            reduce();
            return;
        }
    }
}

int main()
{
    freopen("10.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);  
    string production;
    int n;
    cin >> n;
    cin.ignore();
    for (int k = 0; k < n; k++)
    {
        getline(cin, production);
        rules[production.substr(3)] = production[0];
    }
    cin >> input;
    cout << "Stack              " << "Input            " << "Action\n";
    cout << left << setw(13) << "$" + stk << right << setw(13) << input + "$" << endl;
    for (int i = 0; !input.empty(); i++)
    {
        stk += input[0];
        input.erase(0, 1);
        cout << left << setw(13) << "$" + stk << right << setw(13) << input + "$" << right << "         Shift " << stk.back() << "\n";
        reduce();
    }
    if (stk == "E")
        cout << "Accepted";
    else
        cout << "Rejected";
}