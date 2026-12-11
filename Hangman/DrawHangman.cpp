#include <iostream>
#include "Hangman.h"
using namespace std;

void drawHangman(int wrong) {
    char head = wrong >= 1 ? 'O'  : ' ';
    char body = wrong >= 2 ? '|'  : ' ';
    char lArm = wrong >= 3 ? '/'  : ' ';
    char rArm = wrong >= 4 ? '\\' : ' ';
    char lLeg = wrong >= 5 ? '/'  : ' ';
    char rLeg = wrong >= 6 ? '\\' : ' ';

    cout << "\n";
    cout << "   +---+\n";
    cout << "   |   |\n";
    cout << "   " << head << "   |\n";
    cout << "  " << lArm << body << rArm << "  |\n";
    cout << "  " << lLeg << " " << rLeg << "  |\n";
    cout << "       |\n";
    cout << " =========\n\n";
}
