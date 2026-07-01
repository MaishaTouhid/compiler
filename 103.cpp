#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdio>
using namespace std;

vector<pair<string, string>> rules; // {RHS, LHS}
string stk = "", input_str;

// Print function
void print(string action)
{
    cout << left << setw(25) << "$" + stk
         << left << setw(25) << input_str + "$"
         << action << "\n";
}

// Reduce function
void reduce()
{
    for (int i = 0; i < rules.size(); i++)
    {
        string rhs = rules[i].first;
        string lhs = rules[i].second;

        // check if stack ends with RHS
        if (stk.size() >= rhs.size() &&
            stk.substr(stk.size() - rhs.size()) == rhs)
        {

            // remove RHS and add LHS
            stk = stk.substr(0, stk.size() - rhs.size()) + lhs;

            print("Reduce " + lhs + " --> " + rhs);

            reduce();
            return;
        }
    }
}

int main()
{
    freopen("10.txt", "r", stdin);

    int n;
    cin >> n;
    cin.ignore();

    // Read rules
    for (int i = 0; i < n; i++)
    {
        string p;
        getline(cin, p);

        string lhs = p.substr(0, 1);
        string rhs = p.substr(3);

        rules.push_back({rhs, lhs});
    }

    cin >> input_str;

    cout << left << setw(25) << "Stack"
         << setw(25) << "Input"
         << "Action\n";

    print("Initial");

    // Shift-Reduce process
    while (!input_str.empty())
    {
        char ch = input_str[0];
        input_str.erase(0, 1);

        stk += ch;

        print("Shift " + string(1, ch));

        reduce();
    }

    if (stk == "E")
        cout << "Accepted\n";
    else
        cout << "Rejected\n";
}