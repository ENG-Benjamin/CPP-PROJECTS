#include <iostream>
#include "game.h"
#ifdef _WIN32
#include <windows.h>
#endif
// UI functions (displayBoard, showIntro) are now declared in game.h
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    char board[3][3];
    bool again = true;

    showIntro();                  // title/heading, shown once at the start

    while (again) {
        resetBoard(board);        // board back to 1-9
        int moves = 0;            // new game, so the count starts at 0
        char currentPlayer = 'X';
        bool gameOver = false;

        displayBoard(board);

        while (!gameOver) {
            gameOver = play(board, currentPlayer, moves);

            if (!gameOver) {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        again = askRestart();
    }

    cout << "Thanks for playing!\n";
    return 0;
}
