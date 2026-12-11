#include <iostream>
#include <string>
using namespace std;

bool playAgain() {
    string input;

    while (true) {
        cout << "Do you want to play again? (y/n): ";
        getline(cin, input);

        if (input == "y" || input == "Y") {
            return true;
        }
        if (input == "n" || input == "N") {
            return false;
        }

        cout << "Please enter y or n.\n";
    }
}
