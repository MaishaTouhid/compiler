#include <iostream>
#include <string>
#include <cstdio>
using namespace std;


bool is_vowel(char c) {
    return tolower(c)=='a'||tolower(c)=='e'||tolower(c)=='i'||tolower(c)=='o'||tolower(c)=='u';
}
int main() {
    freopen("input2.txt", "r", stdin);
    string input;
    getline(cin, input);

    int vowel = 0, consonant = 0;
    string vowels, consonants, word;
    string vowel_words, consonant_words;

    for(char c : input) {
        if(is_vowel(c)) {
            vowel++; vowels += c;
        }
        else if(tolower(c) >= 'a' && tolower(c) <= 'z') {
            consonant++; consonants += c;
        }
        if(tolower(c) >= 'a' && tolower(c) <= 'z') {
            word += c;
        }
        else if(c == ' ') {
            if(is_vowel(word[0])) vowel_words += " " + word;
            else consonant_words += " " + word;
            word = "";
        }
    }
    if(is_vowel(word[0])) vowel_words += " " + word;
    else consonant_words += " " + word;
    word = "";


    cout<<"\nNumber of vowels: "<<vowel<<endl;
    cout<<"The vowels are: "<<vowels<<endl;
    cout<<"Number of consonants: "<<consonant<<endl;
    cout<<"The consonants are: "<<consonants<<endl;
    cout<<"Words started with vowel: "<<vowel_words<<endl;
    cout<<"Words started with consonant: "<<consonant_words;
    return 0;
}