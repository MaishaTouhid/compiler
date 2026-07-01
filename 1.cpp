#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

int main(){
   freopen("input.txt","r",stdin);
   string input;
   getline(cin, input);
   int word=1,letter=0,digit=0,other_char=0;
   string letters,digits,other_chars;
    for(char c:input){
        if((c>='a' && c<='z') || (c>='A' && c<='Z')){
            letter++;
            letters+=c;
        }
        else if(c>='0' && c<='9'){
            digit++;
            digits+=c;
        }
        else if(c==' '){
            word++;
        }
        else{
            other_char++;
            other_chars+=c;
        }
    }
    cout<<"word: "<<word<<endl;
    cout<<"letter: "<<letter<<" "<<letters<<endl;
    cout<<"digit: "<<digit<<" "<<digits<<endl;
    cout<<"other_char: "<<other_char<<" "<<other_chars<<endl;

    return 0;
}