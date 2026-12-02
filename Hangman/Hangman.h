#ifndef HANGMAN_H
#define HANGMAN_H

#include <string>
#include <vector>

struct WordEntry {
    std::string word;
    std::string category;
};

int chooseGameMode();
WordEntry pickRandomWord();
WordEntry getCustomSecretWord();
void drawHangman(int wrongGuesses);
void displayGameState(const WordEntry& entry, const std::vector<char>& guessedLetters, int wrongGuesses, int maxWrong);

char getValidGuess(const std::vector<char>& guessedLetters);
bool isWordGuessed(const std::string& secretWord, const std::vector<char>& guessedLetters);
bool playAgain();

#endif
