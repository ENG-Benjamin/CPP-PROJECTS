#include "colors.h"
#include "game.h"
#include "input.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::flush;
using std::max;
using std::min;
using std::numeric_limits;
using std::streamsize;
using std::string;
using std::vector;

static void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

// Arrow-navigated menu helper; returns selected index or -1 on Q
static int showMenu(const string& title, const vector<string>& items) {
    int idx = 0;
    int n = (int)items.size();
    while (true) {
        clearScreen();
        cout << BOLD << FG[0] << "=== " << title << " ===\n\n" << RST;
        for (int i = 0; i < n; i++) {
            if (i == idx) cout << BG[0] << BOLD << " > " << items[i] << " " << RST << "\n";
            else          cout << "   " << items[i] << "\n";
        }
        cout << DIM << "\n Up/Down: Move | Enter/Space: Select | Q: Quit\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_QUIT) return -1;
        if (k == K_UP || k == K_LEFT)        idx = (idx - 1 + n) % n;
        else if (k == K_DOWN || k == K_RIGHT) idx = (idx + 1) % n;
        else if (k == K_SELECT) return idx;
    }
}

static void showHelp() {
    clearScreen();
    cout << BOLD << FG[0] << "=== TIC-TAC-TOE HELP ===\n\n" << RST
         << BOLD << "Modes:\n" << RST
         << "  - " << FG[2] << "Start"      << RST << "      : Classic 2-player match with replay.\n"
         << "  - " << FG[3] << "Tournament" << RST << " : Choose how many rounds to play; the overall\n"
         << "               winner is crowned after all rounds finish.\n\n"
         << BOLD << "Controls:\n" << RST
         << "  - Arrow Keys  : Move cursor / switch buttons\n"
         << "  - Enter/Space : Place X or O / confirm selection\n"
         << "  - Q           : Quit round / exit\n\n"
         << BG[2] << BOLD << " [ BACK ] " << RST << "\n" << flush;

    while (true) {
        Key k = getInstantKey();
        if (k == K_SELECT || k == K_QUIT) return;
    }
}

// Lets each player pick a unique color before the game starts
static int pickColor(const string& label, int taken = -1) {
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

static int pickTournamentRounds() {
    int opt = showMenu("TOURNAMENT ROUNDS", {
        "3 Rounds",
        "5 Rounds",
        "7 Rounds",
        "Custom Number of Rounds",
        "Back"
    });
    if (opt == -1 || opt == 4) return 0;
    if (opt == 0) return 3;
    if (opt == 1) return 5;
    if (opt == 2) return 7;

    clearScreen();
    cout << BOLD << FG[0] << "=== CUSTOM TOURNAMENT ===\n\n" << RST;
    int rounds = 3;
    cout << "Enter number of rounds (1 - 99): ";
    if (!(cin >> rounds)) {
        cin.clear();
        rounds = 3;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return max(1, min(99, rounds));
}

int main() {
    while (true) {
        int choice = showMenu("2-PLAYER TIC-TAC-TOE", {
            "Start",
            "Tournament",
            "Help",
            "Quit"
        });

        if (choice == -1 || choice == 3) break;
        if (choice == 2) { showHelp(); continue; }

        int rounds = 0;
        if (choice == 1) {
            rounds = pickTournamentRounds();
            if (rounds <= 0) continue;
        }

        clearScreen();
        cout << BOLD << "=== 2-PLAYER TIC-TAC-TOE ===\n" << RST;
        int cX = pickColor("Player X");
        int cO = pickColor("Player O", cX);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        Game g(cX, cO);
        if (choice == 0) g.run();
        else             g.runTournament(rounds);
    }

    clearScreen();
    cout << "Thanks for playing Tic-Tac-Toe!\n";
    return 0;
}
