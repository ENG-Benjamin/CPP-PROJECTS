#include <bits/stdc++.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
#include "Hangman.h"
using namespace std;

string readHiddenWord() {
    string word;

#ifdef _WIN32
    while (true) {
        int ch = _getch();

        if (ch == '\r' || ch == '\n') {
            cout << '\n';
            break;
        }
        if (ch == '\b') {
            if (!word.empty()) {
                word.pop_back();
            }
            continue;
        }
        if (ch == 0 || ch == 224) {
            _getch();
            continue;
        }

        word.push_back(ch);
    }
#else
    termios oldSettings;
    tcgetattr(STDIN_FILENO, &oldSettings);

    termios newSettings = oldSettings;
    newSettings.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);

    getline(cin, word);
    cout << '\n';

    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
#endif

    return word;
}

WordEntry getCustomSecretWord() {
    WordEntry entry;

    while (true) {
        cout << "Player 1, enter the secret word (hidden): ";
        entry.word = readHiddenWord();

        bool valid = !entry.word.empty();
        for (char& c : entry.word) {
            if (!isalpha(c)) {
                valid = false;
                break;
            }
            c = toupper(c);
        }

        if (valid) {
            break;
        }

        cout << "Please enter a single word using letters only.\n";
    }

    while (true) {
        cout << "Enter a category hint (e.g. Animal, Food): ";
        getline(cin, entry.category);

        if (!entry.category.empty()) {
            break;
        }

        cout << "Category cannot be empty.\n";
    }

    cout << "Word saved! Player 2, it's your turn to guess.\n";
    return entry;
}
