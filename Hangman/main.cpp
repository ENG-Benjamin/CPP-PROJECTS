#include <bits/stdc++.h>
#include "Hangman.h"
using namespace std;

int main() {
    srand(time(0));
    const int maxWrong = 6;

    do {
        int mode = chooseGameMode();
        WordEntry entry = (mode == 1) ? pickRandomWord() : getCustomSecretWord();

        vector<char> guessedLetters;
        int wrongGuesses = 0;

        while (wrongGuesses < maxWrong && !isWordGuessed(entry.word, guessedLetters)) {
            displayGameState(entry, guessedLetters, wrongGuesses, maxWrong);

            char guess = getValidGuess(guessedLetters);
            guessedLetters.push_back(guess);

            bool found = false;
            for (char c : entry.word) {
                if (toupper(c) == guess) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                wrongGuesses++;
            }
        }

        displayGameState(entry, guessedLetters, wrongGuesses, maxWrong);

        if (isWordGuessed(entry.word, guessedLetters)) {
            cout << "You won!\n";
        } else {
            cout << "Game over! The word was: " << entry.word << "\n";
        }

    } while (playAgain());

    return 0;
}
