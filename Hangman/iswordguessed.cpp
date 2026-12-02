#include <string>
#include <vector>
#include <cctype>
using namespace std;

bool isWordGuessed(const string& secretWord, const vector<char>& guessedLetters) {
    for (char letter : secretWord) {
        if (!isalpha(letter)) {
            continue;
        }

        char target = toupper(letter);
        bool found = false;

        for (char c : guessedLetters) {
            if (toupper(c) == target) {
                found = true;
                break;
            }
        }

        if (!found) {
            return false;
        }
    }

    return true;
}
