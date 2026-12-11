#include "game.h"
#include "colors.h"
#include "input.h"

#include <iostream>

using std::cout;
using std::flush;
using std::string;

Game::Game(int cX, int cO) : colX(cX), colO(cO) {
    resetBoard();
}

void Game::cls() {
    cout << "\033[2J\033[1;1H";
}

void Game::resetBoard() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            b[r][c] = ' ';
    curR = 1;
    curC = 1;
    turn = 'X';
    hasWinner = false;
}

bool Game::win(char p) {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] == p && b[i][1] == p && b[i][2] == p) {
            winCells[0] = {i, 0}; winCells[1] = {i, 1}; winCells[2] = {i, 2};
            return hasWinner = true;
        }
        if (b[0][i] == p && b[1][i] == p && b[2][i] == p) {
            winCells[0] = {0, i}; winCells[1] = {1, i}; winCells[2] = {2, i};
            return hasWinner = true;
        }
    }
    if (b[0][0] == p && b[1][1] == p && b[2][2] == p) {
        winCells[0] = {0, 0}; winCells[1] = {1, 1}; winCells[2] = {2, 2};
        return hasWinner = true;
    }
    if (b[0][2] == p && b[1][1] == p && b[2][0] == p) {
        winCells[0] = {0, 2}; winCells[1] = {1, 1}; winCells[2] = {2, 0};
        return hasWinner = true;
    }
    return false;
}

bool Game::isWinCell(int r, int c) const {
    if (!hasWinner) return false;
    for (int i = 0; i < 3; i++)
        if (winCells[i].first == r && winCells[i].second == c)
            return true;
    return false;
}

bool Game::full() const {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (b[r][c] == ' ')
                return false;
    return true;
}

void Game::draw(const string& msg, bool gameOver, int menuBtn) {
    cls();
    int activeCol = (turn == 'X') ? colX : colO;
    cout << BOLD << "=== 2-PLAYER TIC-TAC-TOE ===\n" << RST
         << FG[colX] << "Player X: " << scoreX << RST << "  |  "
         << FG[colO] << "Player O: " << scoreO << RST << "\n";

    for (int r = 0; r < 3; r++) {
        cout << (r == 0 ? "\n ┌─────┬─────┬─────┐\n │" : " ├─────┼─────┼─────┤\n │");
        for (int c = 0; c < 3; c++) {
            bool sel = (!gameOver && r == curR && c == curC);
            bool winBox = isWinCell(r, c);
            char o = b[r][c];
            string cellStr = (o == ' ') ? " · " : string(" ") + o + " ";
            string col = (o == ' ') ? DIM : FG[o == 'X' ? colX : colO];

            if (sel || winBox)
                cout << BG[activeCol] << BOLD << "[" << cellStr << "]" << RST << "│";
            else
                cout << col << " " << cellStr << " " << RST << "│";
        }
        cout << "\n";
    }
    cout << " └─────┴─────┴─────┘\n";

    if (!gameOver) {
        cout << DIM << " Arrows: Move | Enter/Space: Place | Q: Quit\n\n" << RST
             << FG[activeCol] << "Player " << turn << " (" << CNAME[activeCol] << ") Turn" << RST << "\n";
        if (!msg.empty()) cout << msg << "\n";
    } else {
        cout << "\n " << msg << "\n\n ";
        if (menuBtn == 0)
            cout << BG[2] << BOLD << " [ REPLAY ] " << RST << "   " << DIM << "[ QUIT ]" << RST << "\n";
        else
            cout << DIM << " [ REPLAY ] " << RST << "   " << BG[1] << BOLD << "[ QUIT ]" << RST << "\n";
        cout << DIM << "\n Arrows: Switch Button | Enter/Space: Confirm\n" << RST;
    }
    cout << flush;
}

bool Game::endMenu(const string& resultMsg) {
    int btn = 0;
    while (true) {
        draw(resultMsg, true, btn);
        Key k = getInstantKey();
        if (k == K_LEFT || k == K_RIGHT || k == K_UP || k == K_DOWN)
            btn = 1 - btn;
        else if (k == K_SELECT)
            return (btn == 0);
        else if (k == K_QUIT)
            return false;
    }
}

void Game::run() {
    while (true) {
        resetBoard();
        string status = "";
        bool replay = false;

        while (true) {
            draw(status);
            status = "";

            Key k = getInstantKey();
            if (k == K_QUIT) return;
            if (k == K_UP)    { curR = (curR + 2) % 3; continue; }
            if (k == K_DOWN)  { curR = (curR + 1) % 3; continue; }
            if (k == K_LEFT)  { curC = (curC + 2) % 3; continue; }
            if (k == K_RIGHT) { curC = (curC + 1) % 3; continue; }
            if (k != K_SELECT) continue;

            if (b[curR][curC] != ' ') {
                status = FG[1] + "Box already occupied!" + RST;
                continue;
            }

            b[curR][curC] = turn;

            int activeCol = (turn == 'X') ? colX : colO;
            if (win(turn)) {
                if (turn == 'X') scoreX++; else scoreO++;
                replay = endMenu(FG[activeCol] + BOLD + "🏆 PLAYER " + string(1, turn) + " WINS! 🏆" + RST);
                break;
            }
            if (full()) {
                replay = endMenu(FG[3] + BOLD + "🤝 IT'S A DRAW! 🤝" + RST);
                break;
            }
            turn = (turn == 'X') ? 'O' : 'X';
        }
        if (!replay) break;
    }
}
