#include "colors.h"
#include "game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

using std::cin;
using std::cout;
using std::max;
using std::min;
using std::numeric_limits;
using std::streamsize;
using std::string;

// Lets each player pick a unique color before the game starts
int pickColor(const string& label, int taken = -1) {
    int choice = 1;
    cout << "\nChoose color for " << label << ":\n";
    for (int i = 0; i < NUM_COLORS; i++) {
        if (i == taken) continue;
        cout << "  " << (i + 1) << ". " << FG[i] << CNAME[i] << RST << "\n";
    }
    cout << "> ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 1;
    }
    choice = max(1, min(NUM_COLORS, choice)) - 1;
    if (choice == taken) choice = (taken + 1) % NUM_COLORS;
    return choice;
}

int main() {
    cout << BOLD << "=== 2-PLAYER TIC-TAC-TOE ===\n" << RST;
    int cX = pickColor("Player X");
    int cO = pickColor("Player O", cX);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Game g(cX, cO);
    g.run();
    return 0;
}
