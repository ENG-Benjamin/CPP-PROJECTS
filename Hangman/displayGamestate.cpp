#include <iostream>
using namespace std;

void DisplayGameState(const string& word,
                      const set<char>& correctLetters,
                      const set<char>& wrongLetters) {
    int wrong = (int)wrongLetters.size();

    drawHangman(wrong);

    cout << "Word:  ";
    for (char c : word) {
        if (correctLetters.count(c))
            cout << c << ' ';
        else
            cout << "_ ";
    }
    cout << "\n";

    cout << "Wrong: ";
    for (char c : wrongLetters) {
        cout << c << ' ';
    }
    cout << "\n";

    cout << "Guesses left: " << (MAX_WRONG - wrong) << "\n";
}