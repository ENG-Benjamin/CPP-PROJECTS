#include <bits/stdc++.h>
#include "Hangman.h"
using namespace std;

int chooseGameMode() {
    string input;

    while (true) {
        cout << "\n=== HANGMAN ===\n";
        cout << "1. Play vs Computer\n";
        cout << "2. Two Players\n";
        cout << "Choose a mode (1 or 2): ";
        getline(cin, input);

        if (input == "1") {
            return 1;
        }
        if (input == "2") {
            return 2;
        }

        cout << "Please enter 1 or 2.\n";
    }
}
