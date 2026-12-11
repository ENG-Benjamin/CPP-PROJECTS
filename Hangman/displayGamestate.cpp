#include <iostream>
#include <vector>
#include <cctype>
#include "Hangman.h"
using namespace std;

void displayGameState(const WordEntry& entry,
                      const vector<char>& guessedLetters,
                      int wrongGuesses,
                      int maxWrong) {
    drawHangman(wrongGuesses);

    cout << "Category: " << entry.category << "\n";
    cout << "Word:  ";

    for (char c : entry.word) {
        if (!isalpha(c)) {
            cout << c << ' ';
            continue;
        }

        bool guessed = false;
        for (char g : guessedLetters) {
            if (toupper(g) == toupper(c)) {
                guessed = true;
                break;
            }
        }

        if (guessed) {
            cout << (char)toupper(c) << ' ';
        } else {
            cout << "_ ";
        }
    }
    cout << "\n";

    cout << "Wrong: ";
    for (char g : guessedLetters) {
        bool inWord = false;
        for (char c : entry.word) {
            if (toupper(g) == toupper(c)) {
                inWord = true;
                break;
            }
        }

        if (!inWord) {
            cout << g << ' ';
        }
    }
    cout << "\n";

    cout << "Guesses left: " << (maxWrong - wrongGuesses) << "\n";
}
