#include <iostream>
using namespace std;

// Asks the players if they want another round.
bool askRestart() {
    char answer;
    while (true) {
        cout << "Play again? (y/n): ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y') return true;
        if (answer == 'n' || answer == 'N') return false;
        cout << "Please type y or n.\n";
    }
}
