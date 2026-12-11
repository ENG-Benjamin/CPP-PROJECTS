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

static const int NAV_BACK = -1;
static const int NAV_QUIT = -2;

static void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

static void drawBackQuit(int activeBtn) {
    cout << "  ";
    if (activeBtn == 0) cout << BG[2] << BOLD << " [ BACK ] " << RST;
    else                cout << DIM << " [ BACK ] " << RST;
    cout << "   ";
    if (activeBtn == 1) cout << BG[1] << BOLD << " [ QUIT ] " << RST;
    else                cout << DIM << " [ QUIT ] " << RST;
    cout << "\n";
}

// Arrow-navigated menu helper; if showBackQuit is true, bottom row has [ BACK ] [ QUIT ]
static int showMenu(const string& title, const vector<string>& items, bool showBackQuit = false) {
    int idx = 0;
    int n = (int)items.size();
    int totalRows = showBackQuit ? (n + 1) : n;
    int bottomBtn = 0;

    while (true) {
        clearScreen();
        cout << BOLD << FG[0] << "=== " << title << " ===\n\n" << RST;
        for (int i = 0; i < n; i++) {
            if (i == idx) cout << BG[0] << BOLD << " > " << items[i] << " " << RST << "\n";
            else          cout << "   " << items[i] << "\n";
        }
        if (showBackQuit) {
            cout << "\n";
            drawBackQuit(idx == n ? bottomBtn : -1);
            cout << DIM << "\n Up/Down/Left/Right: Switch | Enter/Space: Confirm | Q: Quit\n" << RST << flush;
        } else {
            cout << DIM << "\n Up/Down: Move | Enter/Space: Select | Q: Quit\n" << RST << flush;
        }

        Key k = getInstantKey();
        if (k == K_QUIT) return NAV_QUIT;
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (showBackQuit && idx == n && (k == K_LEFT || k == K_RIGHT)) {
            bottomBtn = 1 - bottomBtn;
        } else if (k == K_SELECT) {
            if (showBackQuit && idx == n) return (bottomBtn == 0) ? NAV_BACK : NAV_QUIT;
            return idx;
        }
    }
}

static bool showHelp() {
    int btn = 0;
    while (true) {
        clearScreen();
        cout << BOLD << FG[0] << "=== TIC-TAC-TOE HELP ===\n\n" << RST
             << BOLD << "Modes:\n" << RST
             << "  - " << FG[2] << "Start"      << RST << "      : Classic 2-player match with replay.\n"
             << "  - " << FG[3] << "Tournament" << RST << " : Choose how many rounds to play; the overall\n"
             << "               winner is crowned after all rounds finish.\n\n"
             << BOLD << "Controls:\n" << RST
             << "  - Arrow Keys  : Move cursor / switch buttons\n"
             << "  - Enter/Space : Place X or O / confirm selection\n"
             << "  - Q           : Quit round / exit\n\n";
        drawBackQuit(btn);
        cout << DIM << "\n Left/Right: Switch | Enter/Space: Confirm\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_LEFT || k == K_RIGHT || k == K_UP || k == K_DOWN) btn = 1 - btn;
        else if (k == K_SELECT) return (btn == 0);
        else if (k == K_QUIT)   return false;
    }
}

// Lets each player pick a unique color using arrows (each option shown in its own color), with [ BACK ] and [ QUIT ]
static int pickColor(const string& label, int taken = -1) {
    vector<int> indices;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (i != taken) indices.push_back(i);
    }

    int idx = 0;
    int n = (int)indices.size();
    int totalRows = n + 1; // colors + [ BACK ] [ QUIT ] row
    int bottomBtn = 0;

    while (true) {
        clearScreen();
        cout << BOLD << FG[0] << "=== CHOOSE COLOR FOR " << label << " ===\n\n" << RST;
        for (int i = 0; i < n; i++) {
            int c = indices[i];
            if (i == idx) {
                cout << "  " << BG[c] << BOLD << " > " << CNAME[c] << " " << RST << "\n";
            } else {
                cout << "    " << FG[c] << CNAME[c] << RST << "\n";
            }
        }
        cout << "\n";
        drawBackQuit(idx == n ? bottomBtn : -1);
        cout << DIM << "\n Up/Down/Left/Right: Switch | Enter/Space: Confirm | Q: Quit\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_QUIT) return NAV_QUIT;
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (idx == n && (k == K_LEFT || k == K_RIGHT)) {
            bottomBtn = 1 - bottomBtn;
        } else if (k == K_SELECT) {
            if (idx == n) return (bottomBtn == 0) ? NAV_BACK : NAV_QUIT;
            return indices[idx];
        }
    }
}

// Returns number of rounds (>0), NAV_BACK, or NAV_QUIT
static int pickTournamentRounds() {
    int opt = showMenu("TOURNAMENT ROUNDS", {
        "3 Rounds",
        "5 Rounds",
        "7 Rounds",
        "Custom Number of Rounds"
    }, true);
    if (opt < 0) return opt;
    if (opt == 0) return 3;
    if (opt == 1) return 5;
    if (opt == 2) return 7;

    clearScreen();
    cout << BOLD << FG[0] << "=== CUSTOM TOURNAMENT ===\n\n" << RST;
    int rounds = 3;
    cout << "Enter number of rounds (1 - 99, or 0 for Back): ";
    if (!(cin >> rounds)) {
        cin.clear();
        rounds = 3;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (rounds == 0) return NAV_BACK;
    return max(1, min(99, rounds));
}

int main() {
    while (true) {
        int choice = showMenu("2-PLAYER TIC-TAC-TOE", {
            "Start",
            "Tournament",
            "Help",
            "Quit"
        }, false);

        if (choice == NAV_QUIT || choice == 3) break;
        if (choice == 2) { if (!showHelp()) break; continue; }

        int rounds = 0;
        if (choice == 1) {
            rounds = pickTournamentRounds();
            if (rounds == NAV_QUIT) break;
            if (rounds == NAV_BACK) continue;
        }

        int cX = pickColor("PLAYER X");
        if (cX == NAV_QUIT) break;
        if (cX == NAV_BACK) continue;

        int cO = pickColor("PLAYER O", cX);
        if (cO == NAV_QUIT) break;
        if (cO == NAV_BACK) continue;

        Game g(cX, cO);
        if (choice == 0) g.run();
        else             g.runTournament(rounds);
    }

    clearScreen();
    cout << "Thanks for playing Tic-Tac-Toe!\n";
    return 0;
}
