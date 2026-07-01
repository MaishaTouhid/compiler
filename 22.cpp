#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>

using namespace std;

bool checkVowel(char ch)
{
    ch = tolower(ch);
    return (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u');
}

int main()
{
    freopen("input2.txt", "r", stdin);
    string line;
    getline(cin, line);

    int vCount = 0, cCount = 0;
    string allVowels = "", allConsonants = "";
    string currentWord = "";
    string vowelStartWords = "", consonantStartWords = "";

    for (int i = 0; i < line.length(); i++)
    {
        char ch = line[i];

        if (isalpha(ch))
        {
            currentWord += ch;

            if (checkVowel(ch))
            {
                vCount++;
                allVowels += ch;
            }
            else
            {
                cCount++;
                allConsonants += ch;
            }
        }
        else if (ch == ' ')
        {
            if (!currentWord.empty())
            {
                if (checkVowel(currentWord[0]))
                    vowelStartWords += " " + currentWord;
                else
                    consonantStartWords += " " + currentWord;

                currentWord.clear();
            }
        }
    }

    if (!currentWord.empty())
    {
        if (checkVowel(currentWord[0]))
            vowelStartWords += " " + currentWord;
        else
            consonantStartWords += " " + currentWord;
    }

    cout << "\nNumber of vowels: " << vCount << endl;
    cout << "The vowels are: " << allVowels << endl;
    cout << "Number of consonants: " << cCount << endl;
    cout << "The consonants are: " << allConsonants << endl;
    cout << "Words started with vowel:" << vowelStartWords << endl;
    cout << "Words started with consonant:" << consonantStartWords << endl;

    return 0;
}
