#include <iostream>
using namespace std;

// Asks the players if they want another round.
bool askRestart() {
    char answer;
    while (true) {
        std::cout << "Play again? (y/n): ";
        std::cin >> answer;
        if (answer == 'y' || answer == 'Y') return true;
        if (answer == 'n' || answer == 'N') return false;
        std::cout << "Please type y or n.\n";
    }
}
