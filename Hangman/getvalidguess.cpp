#include<bits/stdc++.h>
using namespace std;

char getValidGuess(const vector<char>& guessedLetters) {
    string input;
    char guess;

    while (true) {
        cout << "Enter a letter: ";
        getline(cin, input);

        if (input.length() != 1 || !isalpha(input[0])) {
            cout << "Please enter a single letter.\n";
            continue;
        }

        guess = toupper(input[0]);

        bool alreadyGuessed = false;
        for (char c : guessedLetters) {
            if (c == guess) {
                alreadyGuessed = true;
                break;
            }
        }

        if (alreadyGuessed) {
            cout << "You already guessed '" << guess << "'. Try another one.\n";
            continue;
        }

        break;
    }

    return guess;
}
