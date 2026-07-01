#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    freopen("input3.txt", "r", stdin);

    string line;
    getline(cin, line);

    int pos = line.find('-');
    string dep = line.substr(0, pos);
    string num = line.substr(pos + 1);

    map<string,string> depMap = {
        {"CSE", "Computer Science & Engineering"},
        {"ICE", "Information & Communication Engineering"}
    };

    map<char,string> yr = {
        {'1',"1st"}, {'2',"2nd"},
        {'3',"3rd"}, {'4',"4th"}
    };

    map<char,string> sub = {
        {'1',"Software Engineering"},
        {'2',"Database Management Systems"},
        {'3',"Web Engineering"},
        {'4',"Compiler Design"}
    };

    map<char,string> typ = {
        {'1',"Theory"},
        {'2',"Lab"}
    };

    cout<< depMap[dep] << ", " << yr[num[0]] << " year, " << yr[num[1]] << " semester, " << sub[num[2]] << ", " << typ[num[3]] << endl;

    return 0;
}
