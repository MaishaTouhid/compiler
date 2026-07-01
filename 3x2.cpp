#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;

int main() {

    map<string,string> dept;
    map<char,string> yr;
    map<char,string> sem;
    map<char,string> sub;
    map<char,string> typ;

    ifstream file("data.txt");
    string key, value;

    while(file >> key) {

        if(key == "YEAR") {
            char c;
            file >> c;
            getline(file, value);
            yr[c] = value.substr(1);
        }
        else if(key == "SEM") {
            char c;
            file >> c;
            getline(file, value);
            sem[c] = value.substr(1);
        }
        else if(key == "COURSE") {
            char c;
            file >> c;
            getline(file, value);
            sub[c] = value.substr(1);
        }
        else if(key == "TYPE") {
            char c;
            file >> c;
            getline(file, value);
            typ[c] = value.substr(1);
        }
        else {
            getline(file, value);
            dept[key] = value.substr(1);
        }
    }

    file.close();

    cout << "Enter Course Code: ";
    string code;
    cin >> code;

    if(code.size() < 8) {
        cout << "Invalid Code\n";
        return 0;
    }

    string d = code.substr(0,3);

    cout << dept[d] << ", "
         << yr[code[4]] << ", "
         << sem[code[5]] << ", "
         << sub[code[6]] << ", "
         << typ[code[7]] << endl;

    return 0;
}
